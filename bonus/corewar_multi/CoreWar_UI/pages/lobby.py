import streamlit as st
import requests
import pandas as pd
from streamlit_autorefresh import st_autorefresh
from dateutil.parser import parse

if "selected_room" not in st.session_state or not st.session_state.selected_room:
    st.switch_page("pages/create_room.py")

API_URL = "http://localhost:8000"
header = {"token": st.session_state.user_token}
room_id = {"room_id": st.session_state.selected_room['id']}

if "finished" not in st.session_state:
    st.session_state.finished = False 

def path_to_image_html(path):
    return f'<img src="{API_URL + "/" + path}" width="60">'

def get_room_info():
    params = {
        "name": st.session_state.selected_room['name'] if st.session_state.selected_room['name'] else "",
        "is_protected": None,
        "creator_id": None,
        "limit": 100,
        "offset": 0
    }
    
    room_response = requests.get(
        f"{API_URL}/user/room/list",
        headers=header,
        params=params
    )
    i = 0
    if room_response.status_code == 200:
        rooms_data = room_response.json()
        for room in rooms_data:
            if (st.session_state.selected_room['id'] == room['id']):
                i += 1
                st.session_state.selected_room = room
                break
        if i == 0:
            st.session_state.in_room = False
            st.switch_page("pages/create_room.py")
    else:
        st.session_state.in_room = False
        st.switch_page("pages/create_room.py")
        return None

if "selected_room" in st.session_state and "user_id" in st.session_state:
    st.title(f"Bienvenue dans la salle {st.session_state.selected_room['name']} !")
    
    new_room = get_room_info()
    st.session_state.selected_room = new_room if new_room else st.session_state.selected_room
    df = pd.DataFrame(st.session_state.selected_room['participants'])
    df['Image'] = df['profile_photo'].apply(path_to_image_html)

    st.markdown(
        """
        <style>
            .stDataFrame {
                width: 90% !important;
                margin: 0 auto
            }
            table {
                width: 100%
            }
        </style>
        """,
        unsafe_allow_html=True
    )

    st.write(
        df[['id', 'username', 'Image']].to_html(index=False, escape=False),
        unsafe_allow_html=True
    )

    if (st.session_state.finished == False):
        count = st_autorefresh(interval=500, limit=None, key="refresh")

    col1, col2, col3 = st.columns(3)
    if st.session_state.selected_room['creator_id'] == st.session_state.user_id:
        with col3:
            if (st.session_state.finished == True):
                if st.button("⌛ End Room"):
                    response = requests.post(
                        f"{API_URL}/user/room/end",
                        params=room_id,
                        headers=header
                    )
                    if response.status_code == 200:
                        st.session_state.in_room = False
                        st.session_state.finished = False
                        st.switch_page('pages/create_room.py')
                    else:
                        st.error("Failed to end room")

        with col2:
            participants_count = len(st.session_state.selected_room['participants'])

            if (st.session_state.finished == False):
                if (participants_count >= 2):
                    if st.button("🎬 Start room"):
                        response = requests.post(
                            f"{API_URL}/user/room/start",
                            params=room_id,
                            headers=header
                        )
                        if response.status_code == 200:
                            st.session_state.finished = True
                            st.success("Room started")
                            st.rerun()
                        else:
                            st.error("Failed to start room")
                else:
                    st.error("Not enough participants")

    with col1:
        if (st.session_state.finished == False):
            if st.button("🚪 Leave room"):
                response = requests.post(
                    f"{API_URL}/user/room/leave",
                    params=room_id,
                    headers=header
                )
                st.write(response.status_code)
                if response.status_code == 200:
                    st.session_state.in_room = False
                    st.session_state.finished = False
                    st.switch_page('pages/create_room.py')
                else:
                    st.error("Failed to leave room")
        else:
            if st.session_state.selected_room['creator_id'] != st.session_state.user_id:
                if st.button("🚪 Leave room"):
                    response = requests.post(
                        f"{API_URL}/user/room/leave",
                        params=room_id,
                        headers=header
                    )
                    st.write(response.status_code)
                    if response.status_code == 200:
                        st.session_state.in_room = False
                        st.session_state.finished = False
                        st.switch_page('pages/create_room.py')
                    else:
                        st.error("Failed to leave room")

def send_messages(message):
    if (message):
        body = {"room_id" : room_id['room_id'], "message" : message}

        response = requests.post(
            f"{API_URL}/user/room/message",
            data=body,
            headers=header
        )
        if (response.status_code != 200):
            st.error("Couldn't send your message")

def get_image(img):
    style = "img {border-radius: 50%;}"
    return f'<style>{style}</style> <img src="{API_URL + "/" + img}" width="30">'

def display_messages():
    st.markdown("""
    <style>
        .scrollable-container {
            height: 300px;
            overflow-y: auto;
            border: 1px solid #ccc;
            border-radius: 5px;
            padding: 10px;
            margin-bottom: 10px;
        }
        .user-message {
            text-align: right;
            color: #1f77b4;
            margin: 5px 0;
        }
        .other-message {
            text-align: left;
            color: #ff7f0e;
            margin: 5px 0;
        }
    </style>
    """, unsafe_allow_html=True)

    chat_html = ""
    for message in st.session_state.selected_room['chat']:
        dt = parse(message['timestamp'])
        time = dt.strftime("%H:%M")
        if message['username'] == st.session_state.username:
            chat_html += f"<div class='user-message'></b> {message['message']} :<b>You - <font size='2'> {time}</font> {get_image(message['profile_photo'])}</div>"
        else:
            chat_html += f"<div class='other-message'> {get_image(message['profile_photo'])} <font size='2'> {time} - </font> <b>{message['username']}:</b> {message['message']}</div>"

    st.markdown(f"<div class='scrollable-container'>{chat_html}</div>", unsafe_allow_html=True)

display_messages()

message_input, send = st.columns([0.905, 0.095])

with message_input:
    current_message = st.text_input("type message")
with send:
    st.write("")
    st.write("")
    if (st.button("send")):
        if (len(current_message) < 80):
            send_messages(current_message)
        else:
            st.error("message too long")

if (st.session_state.selected_room['status'] != ""):
    st.success(st.session_state.selected_room['status'])
    st.session_state.finished = True
    winner_name = st.session_state.selected_room['status'].split(':')
    if (winner_name[0] != 'Tie'):
        if (winner_name[0] == st.session_state.username):
            st.success("You won!")
            st.balloons()
        else:
            st.error("You lost!")
