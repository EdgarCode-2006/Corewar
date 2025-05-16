from fastapi import APIRouter,Depends, HTTPException, Header
from sqlalchemy.orm import Session
from app.models.user import User
from app.database import get_db
from app.routes.user.conversion import conversion
from app.routes.user.room import room

router = APIRouter()


@router.get("/me")
def me(token: str = Header(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token")
    return {
        "id": user.id,
        "username": user.username,
        "is_admin": user.is_admin,
        "score": user.score,
        "is_online": user.is_online,
        "profile_photo": user.profile_photo
    }







