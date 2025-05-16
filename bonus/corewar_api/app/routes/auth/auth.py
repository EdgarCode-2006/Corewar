from fastapi import APIRouter, Form, UploadFile, File, Depends, HTTPException, Header
from sqlalchemy.orm import Session
from passlib.context import CryptContext
import secrets, os, shutil
from app.models.user import User
from typing import Optional
from app.database import get_db

ALLOWED_EXTENSIONS = {".png", ".jpeg", ".jpg"}

def valid_extension(filename: str):
    for allow in ALLOWED_EXTENSIONS:
        if filename.endswith(allow):
            return True
    return False

router = APIRouter()
pwd_context = CryptContext(schemes=["bcrypt"], deprecated="auto")

@router.post("/register")
async def register(
    username: str = Form(...), password: str = Form(...),
    file: UploadFile = File(...), db: Session = Depends(get_db)
):
    if db.query(User).filter(User.username == username).first():
        raise HTTPException(status_code=400, detail="Username already exists")
    if valid_extension(file.filename) == False:
        raise HTTPException(status_code=400, detail="Invalid file type. Only PNG, JPEG, and JPG are allowed.")
    hashed_password = pwd_context.hash(password)
    token = secrets.token_hex(16)
    file_location = f"profile_photos/{username}/{file.filename}"
    os.makedirs(f"profile_photos/{username}", exist_ok=True)
    with open(file_location, "wb") as f:
        shutil.copyfileobj(file.file, f)
    user = User(
        username=username,
        hashed_password=hashed_password,
        profile_photo=file_location,
        token=token,
        is_online=True,
        is_admin=False
    )
    db.add(user)
    db.commit()
    db.refresh(user)
    return {"message": "User registered", "token": token, "user_id": user.id}

@router.post("/login")
def login(username: str = Form(...), password: str = Form(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.username == username).first()
    if not user or not pwd_context.verify(password, user.hashed_password):
        raise HTTPException(status_code=401, detail="Invalid credentials")
    user.token = secrets.token_hex(16)
    user.is_online = True
    db.commit()
    return {"message": "Login successful", "token": user.token, "user_id": user.id}

@router.post("/logout")
def logout(token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token")
    user.is_online = False
    user.token = None
    db.commit()
    return {"message": "Logout successful"}

@router.put("/update")
async def update_profile(
    new_username: Optional[str] = Form(None),
    new_password: Optional[str] = Form(None),
    new_file: Optional[UploadFile] = File(None),
    password: str = Form(...),
    token: str = Header(...),
    db: Session = Depends(get_db)
):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token.")
    if not pwd_context.verify(password, user.hashed_password):
        raise HTTPException(status_code=401, detail="Invalid Password.")
    if new_username:
        if db.query(User).filter(User.username == new_username).first():
            raise HTTPException(status_code=400, detail="Username already exists.")
        old_path = f"profile_photos/{user.username}"
        new_path = f"profile_photos/{new_username}"
        if os.path.exists(old_path):
            os.rename(old_path, new_path)
        user.username = new_username
        user.profile_photo = user.profile_photo.replace(old_path, new_path)
    if new_password:
        user.hashed_password = pwd_context.hash(new_password)
    if new_file:
        if valid_extension(new_file.filename) == False:
            raise HTTPException(status_code=400, detail="Invalid file type. Only PNG, JPEG, and JPG are allowed.")
        if os.path.exists(user.profile_photo):
            os.remove(user.profile_photo)
        profile_folder = f"profile_photos/{user.username}"
        os.makedirs(profile_folder, exist_ok=True)
        new_photo_path = f"{profile_folder}/{new_file.filename}"
        with open(new_photo_path, "wb") as f:
            shutil.copyfileobj(new_file.file, f)
        user.profile_photo = new_photo_path
    db.commit()
    db.refresh(user)
    return {"message": "Profile updated successfully"}
