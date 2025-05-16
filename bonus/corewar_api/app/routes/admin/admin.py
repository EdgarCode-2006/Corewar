from fastapi import APIRouter, Depends, Header, HTTPException, Form, Path
from sqlalchemy.orm import Session
from app.models.user import User, Room, RoomUser
from app.database import get_db
import shutil, os

router = APIRouter()

def _get_admin(token: str, db: Session) -> User:
    user = db.query(User).filter(User.token == token).first()
    if not user or not user.is_admin:
        raise HTTPException(status_code=401, detail="Unauthorized")
    return user

@router.get("/users")
def list_users(token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    _get_admin(token, db)
    users = db.query(User).all()
    return [
        {
            "username": u.username,
            "score": u.score,
            "is_online": u.is_online,
            "is_admin": u.is_admin,
            "profile_photo": u.profile_photo
        }
        for u in users
    ]

@router.delete("/reset")
def reset_users(token: str = Header(...), db: Session = Depends(get_db)):
    _get_admin(token, db)
    users_to_delete = db.query(User).filter(User.is_admin == False).all()
    for u in users_to_delete:
        user_dir = f"profile_photos/{u.username}"
        if os.path.exists(user_dir):
            shutil.rmtree(user_dir)
    db.query(User).filter(User.is_admin == False).delete()
    db.commit()
    return {"message": "Non-admin users and their photos deleted"}

@router.delete("/delete_user")
def reset_users(token: str = Header(...), user: str = Form(...), db: Session = Depends(get_db)):
    _get_admin(token, db)
    users_to_delete = db.query(User).filter(User.username == user).first()
    if not users_to_delete:
        raise HTTPException(status_code=400, detail=f"{user} not found on the database.")
    if users_to_delete.is_admin:
        raise HTTPException(status_code=400, detail=f"You can't remove an admin.")
    user_dir = f"profile_photos/{users_to_delete.username}"
    if os.path.exists(user_dir):
        shutil.rmtree(user_dir)
    db.query(User).filter(User.is_admin == False).delete()
    db.commit()
    return {"message": f"{user} and their photos deleted"}

@router.delete("/rooms", summary="Delete ALL rooms (admin only)")
def delete_all_rooms(token: str = Header(...), db: Session = Depends(get_db)):
    _get_admin(token, db)
    rooms = db.query(Room).all()
    for room in rooms:
        base_path = os.path.join("rooms", room.name)
        if os.path.exists(base_path):
            try:
                shutil.rmtree(base_path)
            except Exception as e:
                raise HTTPException(status_code=500, detail=f"Error deleting files for room '{room.name}': {e}")
    db.query(RoomUser).delete()
    deleted = db.query(Room).delete()
    db.commit()
    return {"message": f"Deleted {deleted} rooms."}

@router.delete(
    "/rooms/{room_id}",
    summary="Delete one room by ID (admin only)"
)
def delete_room(
    room_id: int = Path(..., description="ID of the room to delete"),
    token: str = Header(...),
    db: Session = Depends(get_db)
):
    _get_admin(token, db)
    room = db.query(Room).filter(Room.id == room_id).first()
    if not room:
        raise HTTPException(status_code=404, detail="Room not found")

    db.delete(room)
    db.commit()
    return {"message": f"Room {room_id} deleted."}


@router.patch(
    "/users/grant_admin",
    summary="Grant admin rights to a user (admin only)"
)
def grant_admin(
    user_name: str = Form(..., description="ID of the user to promote"),
    token: str = Header(..., description="Admin's auth token"),
    db: Session = Depends(get_db),
):
    _get_admin(token, db)
    target = db.query(User).filter(User.username == user_name).first()
    if not target:
        raise HTTPException(status_code=404, detail="User not found")
    if target.is_admin:
        return {"message": f"User {target.username} is already an admin."}
    target.is_admin = True
    db.commit()
    return {"message": f"User {target.username} has been granted admin rights."}