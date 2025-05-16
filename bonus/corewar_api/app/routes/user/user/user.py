from fastapi import APIRouter,Depends, HTTPException, Header, Form
from sqlalchemy.orm import Session
from app.models.user import User
from app.database import get_db
from app.routes.user.conversion import conversion
from app.routes.user.room import room

router = APIRouter()


@router.get("/id")
def id(token: str = Header(...), user_id: int = Form(...), db: Session = Depends(get_db)):
    user = db.query(User).filter(User.token == token).first()
    if not user:
        raise HTTPException(status_code=401, detail="Invalid token")
    search = db.query(User).filter(User.id == user_id).first()
    if not search:
        raise HTTPException(status_code=401, detail="User not found.") 
    return {
        "id": search.id,
        "username": search.username,
        "score": search.score,
        "is_online": search.is_online,
        "profile_photo": search.profile_photo
    }