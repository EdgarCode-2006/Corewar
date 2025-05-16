from fastapi import APIRouter, Depends, HTTPException, Header, Form, Query
from sqlalchemy.orm import Session
from app.database import get_db
from app.models.user import User, Room, RoomUser
from typing import Optional
from app.routes.auth.auth import pwd_context
import os
import shutil
from fastapi import UploadFile, File
from datetime import datetime, timezone
from app.routes.user.conversion.conversion import remove_ansi_codes 
import subprocess

router = APIRouter()

@router.post("/message")
def send_message(
    token: str = Header(...),
    room_id: int = Form(...),
    message: str = Form(...),
    db: Session = Depends(get_db),
):
    user = db.query(User).filter_by(token=token).first()
    if not user:
        raise HTTPException(401, "Invalid token")
    room = db.query(Room).get(room_id)
    if not room:
        raise HTTPException(404, "Room not found")
    room.chat = room.chat or []
    now = datetime.now(timezone.utc).isoformat()
    room.chat.append({
        "username": user.username,
        "profile_photo": user.profile_photo,
        "message": message,
        "timestamp": now,
    })
    db.commit()
    db.refresh(room)
    return {"detail": "Message added"}

@router.post("/create")
def create_room(
    name: str = Form(...),
    password: Optional[str] = Form(None),
    cor_file: UploadFile = File(...),
    token: str = Header(...),
    db: Session = Depends(get_db)
):
    existing = db.query(Room).filter_by(name=name).first()
    user = db.query(User).filter(User.token == token).first()

    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    if not cor_file.filename.endswith(".cor"):
        raise HTTPException(status_code=400, detail=f"Invalid file extension .cor only. {cor_file.filename}")
    if existing:
        raise HTTPException(status_code=400, detail="Room already exists")
    room_count = db.query(Room).filter_by(is_active=True).count()
    if room_count >= 100:
        raise HTTPException(status_code=400, detail="Too many rooms created. Please wait.")
    already_in = db.query(RoomUser).filter_by(user_id=user.id).first()
    if already_in:
        raise HTTPException(status_code=400, detail="Already in room")
    hashed_password = pwd_context.hash(password) if password else None
    room = Room(name=name, creator_id=user.id, password=hashed_password)
    db.add(room)
    db.commit()
    db.refresh(room)
    content = cor_file.file.read()
    link = RoomUser(room_id=room.id, user_id=user.id, file_content=content)
    db.add(link)
    try:
        db.commit()
    except:
        db.rollback()
        raise HTTPException(status_code=400, detail="User already in room")
    db.refresh(room)
    return {
        "id": room.id,
        "name": room.name,
        "creator_id": room.creator_id,
        "is_protected": bool(room.password),
        "status": room.status,
        "participants": [
            {
                "id": p.user.id,
                "username": p.user.username,
                "profile_photo": p.user.profile_photo
            }
            for p in room.participants
        ]
    }

@router.post("/join")
def join_room(
    room_id: int = Form(...),
    password: Optional[str] = Form(None),
    token: str = Header(...),
    cor_file: UploadFile = File(...),
    db: Session = Depends(get_db)
):
    room = db.query(Room).filter_by(id=room_id, is_active=True).first()
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    if not cor_file.filename.endswith(".cor"):
        raise HTTPException(status_code=400, detail=f"Invalid file extension .cor only. {cor_file.filename}")
    if room.password:
        if not password or not pwd_context.verify(password, room.password):
            raise HTTPException(status_code=403, detail="Incorrect password")
    already_in = db.query(RoomUser).filter_by(room_id=room_id, user_id=user.id).first()
    if already_in:
        raise HTTPException(status_code=400, detail="Already in room")
    if room.status != "":
        raise HTTPException(status_code=404, detail="Room finished.")
    participant_count = db.query(RoomUser).filter_by(room_id=room_id).count()
    if participant_count >= 6:
        raise HTTPException(status_code=400, detail="Room is full (6 players max)")
    link = RoomUser(room_id=room_id, user_id=user.id, file_content=cor_file.file.read())
    db.add(link)
    try:
        db.commit()
    except:
        db.rollback()
        raise HTTPException(status_code=400, detail="Already in room")
    room = db.query(Room).filter_by(id=room_id).first()
    return {
        "id": room.id,
        "name": room.name,
        "creator_id": room.creator_id,
        "is_protected": bool(room.password),
        "status": room.status,
        "participants": [
            {
                "id": p.user.id,
                "username": p.user.username,
                "profile_photo": p.user.profile_photo
            }
            for p in room.participants
        ]
    }

@router.post("/leave")
def leave_room(room_id: int, token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    link = db.query(RoomUser).filter_by(room_id=room_id, user_id=user.id).first()
    if not link:
        raise HTTPException(status_code=400, detail="Not in room")
    room = db.query(Room).filter_by(id=room_id).first()
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")
    db.delete(link)
    db.commit()
    if room.creator_id == user.id:
        remaining = db.query(RoomUser).filter_by(room_id=room_id).all()
        if not remaining:
            db.delete(room)
            db.commit()
            return {"message": "You left and room was deleted because it was empty."}
        else:
            new_creator_id = remaining[0].user_id
            room.creator_id = new_creator_id
            db.commit()
            return {"message": "You left the room. Ownership transferred to another user."}
    return {"message": "Left room"}


@router.get("/list")
def list_rooms(
    token: str = Header(..., description="Authentication token"),
    name: Optional[str] = Query(None, description="Filter by room name (exact or partial match)"),
    is_protected: Optional[bool] = Query(
        None,
        description="True for protected rooms (password ≠ null), False for public rooms"
    ),
    creator_id: Optional[int] = Query(None, description="Filter by creator’s user ID"),
    limit: int = Query(100, le=200, description="Max number of rooms to return"),
    offset: int = Query(0, description="Number of rooms to skip"),
    db: Session = Depends(get_db),
):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        print("Invalid token")
        raise HTTPException(status_code=401, detail="Invalid token")
    query = db.query(Room).filter(Room.is_active.is_(True))
    if name:
        query = query.filter(Room.name.ilike(f"%{name}%"))
    if is_protected is not None:
        if is_protected:
            query = query.filter(Room.password.isnot(None))
        else:
            query = query.filter(Room.password.is_(None))
    if creator_id is not None:
        query = query.filter(Room.creator_id == creator_id)
    rooms = query.offset(offset).limit(limit).all()
    return [
        {
            "id": room.id,
            "name": room.name,
            "creator_id": room.creator_id,
            "is_protected": bool(room.password),
            "status": room.status,
            "chat": room.chat,
            "participants": [
                {
                    "id": p.user_id,
                    "username": p.user.username if p.user else None,
                    "profile_photo": p.user.profile_photo if p.user else None
                }
                for p in room.participants
            ]
        }
        for room in rooms
    ]

@router.post("/start")
def start_game(room_id: int, token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    room = db.query(Room).filter_by(id=room_id).first()
    if not room or room.creator_id != user.id:
        raise HTTPException(status_code=403, detail="Not authorized")
    participant_count = db.query(RoomUser).filter_by(room_id=room_id).count()
    if (participant_count < 2):
        raise HTTPException(status_code=404, detail="Need 2 players or more to start the game.")
    if (room.status != ""):
        raise HTTPException(status_code=404, detail="Room finished.")
    cor_files = []
    try:
        base_path = os.path.join("rooms", room.name)
        os.makedirs(base_path, exist_ok=True)

        for participant in room.participants:
            username = participant.user.username
            user_dir = os.path.join(base_path, username)
            os.makedirs(user_dir, exist_ok=True)
            file_path = os.path.join(user_dir, "file.cor")
            
            with open(file_path, "wb") as f:
                f.write(participant.file_content)
            with open(file_path, "r+b") as f:
                f.seek(4)
                name_bytes = username.encode('utf-8')[:128]
                name_bytes += b'\x00' * (128 - len(name_bytes))
                f.write(name_bytes)

            cor_files.append(file_path)
        process = subprocess.Popen(
            ['./app/utils/corewar', *cor_files],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE
        )
        stdout, stderr = process.communicate()
        stdout = remove_ansi_codes(stdout.decode())
        stdout = stdout.split("\n")
        room.status = stdout[-2]
        winner_line = stdout[-2]
        if ": is the winner." in winner_line:
            winner_name = winner_line.split(":")[0].strip()
            winner_user = db.query(User).filter_by(username=winner_name).first()
            if winner_user:
                winner_user.score += 1
            print(winner_user.score)
        db.commit()
        return {"message": f"{stdout[-2]}"}
    except Exception as e:
        print(e)
        raise HTTPException(status_code=500, detail=f"Internal server error. {e}")

@router.post("/end")
def end_game(room_id: int, token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    room = db.query(Room).filter_by(id=room_id).first()
    if not room:
        raise HTTPException(status_code=404, detail="Room not found.")
    if room.creator_id != user.id:
        raise HTTPException(status_code=403, detail="Not authorized.")
    try:
        base_path = os.path.join("rooms", room.name)
        if os.path.exists(base_path):
            shutil.rmtree(base_path)
    except Exception as e:
        raise HTTPException(status_code=500, detail=f"Error deleting room files: {e}")
    db.query(RoomUser).filter_by(room_id=room_id).delete()
    db.commit()
    db.delete(room)
    db.commit()
    return {"message": "Room deleted"}


