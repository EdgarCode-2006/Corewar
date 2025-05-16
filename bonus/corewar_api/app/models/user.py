from sqlalchemy import Column, Integer, String, Boolean, ForeignKey, LargeBinary, UniqueConstraint, JSON
from sqlalchemy.ext.mutable import MutableList
from sqlalchemy.orm import relationship
from app.database import Base


class User(Base):
    __tablename__ = "users"
    id = Column(Integer, primary_key=True, index=True)
    username = Column(String, unique=True, index=True)
    hashed_password = Column(String)
    profile_photo = Column(String)
    token = Column(String, unique=True)
    score = Column(Integer, default=0)
    is_online = Column(Boolean, default=False)
    is_admin = Column(Boolean, default=False)
    created_rooms = relationship("Room", back_populates="creator", cascade="all, delete-orphan")
    room_files = relationship("RoomUser", back_populates="user", cascade="all, delete-orphan")

class Room(Base):
    __tablename__ = "rooms"
    id = Column(Integer, primary_key=True, index=True)
    name = Column(String, unique=True, index=True)
    creator_id = Column(Integer, ForeignKey("users.id"), nullable=False)
    is_active = Column(Boolean, default=True)
    has_started = Column(Boolean, default=False)
    status = Column(String, default="")
    chat = Column(
        MutableList.as_mutable(JSON),
        default=list,
        nullable=False
    )
    password = Column(String, nullable=True)
    creator = relationship("User", back_populates="created_rooms")
    participants = relationship(
        "RoomUser",
        back_populates="room",
        cascade="all, delete-orphan",
    )

class RoomUser(Base):
    __tablename__ = "room_user_files"
    id = Column(Integer, primary_key=True, index=True)
    room_id = Column(Integer, ForeignKey("rooms.id"), nullable=False)
    user_id = Column(Integer, ForeignKey("users.id"), nullable=False)
    file_content = Column(LargeBinary, nullable=True)
    room = relationship("Room", back_populates="participants")
    user = relationship("User", back_populates="room_files")
    __table_args__ = (
        UniqueConstraint('room_id', 'user_id', name='uix_room_user'),
    )
