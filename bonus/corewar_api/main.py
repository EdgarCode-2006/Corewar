from fastapi import FastAPI, Depends
from fastapi.staticfiles import StaticFiles
from typing import Dict, List
from app.database import Base, engine
from app.routes.auth import auth
from app.database import get_db
from sqlalchemy.orm import Session
from app.models.user import User
from app.routes.admin import admin
from app.routes.user.user import user
from app.routes.user import me
from app.routes.user.conversion import conversion
from app.routes.user.room import room
from fastapi.middleware.cors import CORSMiddleware

Base.metadata.create_all(bind=engine)
app = FastAPI()

app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost",
        "http://127.0.0.1",
        "http://localhost:12345",
        "http://127.0.0.1:12345",
    ],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

app.mount("/profile_photos", StaticFiles(directory="profile_photos"), name="profile_photos")
app.include_router(auth.router, prefix="/auth", tags=["Authentification"])

@app.get("/leaderboard", tags=["Leaderboard"])
def leaderboard(db: Session = Depends(get_db)):
    users = db.query(User).order_by(User.score.desc()).all()
    leaderboard = [
        {
            "user_id": user.id,
            "username": user.username,
            "profile_photo": user.profile_photo,
            "is_online": user.is_online,
            "score": user.score
        }
        for user in users
    ]
    return {"leaderboard": leaderboard}

app.include_router(me.router, prefix="/user", tags=["User - Me"])
app.include_router(user.router, prefix="/user", tags=["User - ID"])
app.include_router(conversion.router, prefix="/user/conversion", tags=["User - Conversion"])
app.include_router(room.router, prefix="/user/room", tags=["User - Room"])
app.include_router(admin.router, prefix="/admin", tags=["Admin"])
