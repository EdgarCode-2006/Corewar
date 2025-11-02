import streamlit as st
import requests
import pandas as pd

API_URL = "http://localhost:8000"

if "user_token" not in st.session_state or not st.session_state.user_token:
    st.switch_page("home.py")

if st.session_state.in_room == True:
    st.switch_page("pages/lobby.py")

st.session_state.selected_room = None
header = {"token" : st.session_state.user_token}

st.header("Search for a Room to join or create one!")

filter = st.text_input(
    "Search rooms",
    help="Enter a room name to filter"
)

def join_room(id):
    with st.form("Join_room_form"):
        uploaded_file = st.file_uploader(label="Input your champion program",
                                help="Input a .cor file",
                                type=["cor"])
        input_password = st.text_input("Enter a password (optional)",
                                       help="you can enter a password if required by the room",
                                       type="password")
        if st.form_submit_button("Join Room"):
            if uploaded_file:
                files = {
                    'cor_file': (uploaded_file.name, uploaded_file.getvalue())
                }
                data = {
                    'room_id': str(id),
                    'password': input_password if input_password else None
                }
                join_response = requests.post(f"{API_URL}/user/room/join",
                            data=data,
                            files=files,
                            headers=header)
                if join_response.status_code == 200:
                    st.session_state.selected_room = join_response.json()
                    st.session_state.in_room = True
                    st.switch_page("pages/lobby.py")
                else:
                    error_detail = join_response.json().get("detail", "Unknown error")
                    st.error(f"Failed to join room: {error_detail}")
            else:
                st.error("You must input a .cor file")


def check_user_in_room(room_data):
    for room in room_data:
        for participant in room['participants']:
            if (participant['id'] == st.session_state.user_id):
                st.session_state.selected_room = room
                st.session_state.in_room = True
                st.switch_page("pages/lobby.py")

def get_rooms():
    params = {
        "name": filter if filter else "",
        "is_protected": None,
        "creator_id": None,
        "limit": 100,
        "offset": 0
    }

    st.divider()
    st.subheader("Available Rooms")
    
    room_response = requests.get(
        f"{API_URL}/user/room/list",
        headers=header,
        params=params
    )
    if room_response.status_code == 200:
        rooms_data = room_response.json()
        
        check_user_in_room(rooms_data)
        if rooms_data:
            return pd.DataFrame(rooms_data)
        else:
            st.error("Error fetching room data.")
    else:
        st.info("No rooms found matching your search criteria.")
    return pd.DataFrame()

room_df = get_rooms()

if not room_df.empty:
    room_df.insert(0, "Select", False)
    
    edited_df = st.data_editor(
        room_df,
        hide_index=True,
        use_container_width=True,
        disabled=room_df.columns[1:],
        column_config={
            "Select": st.column_config.CheckboxColumn(
                "Select Room",
                help="Select a room to join",
                required=True
            ),
            "is_protected": st.column_config.CheckboxColumn("Password Protected")
        }
    )
    selected_rows = edited_df[edited_df.Select]
    
    if not selected_rows.empty:
        selected_room = selected_rows.iloc[0]
        info = selected_room.to_dict()
        join_room(info['id'])

container = st.container()

with container:
    st.write("")
    cols = st.columns([0.8, 0.2])
    with cols[1]:
        if st.button("🔄 Refresh", key="refresh_bottom"):
            st.rerun()

with st.form("Create a room"):
    created_room_name = st.text_input("Input a Room Name (required)")
    created_room_passwd = st.text_input("Input the room Password (optional)", 
                                        type="password",
                                        placeholder="Leave empty for no password")
    uploaded_file = st.file_uploader("Choose a file", type=["cor"])

    if st.form_submit_button("Submit Room"):
        if (created_room_name and uploaded_file):
            try:
                data = {
                    "name": created_room_name,
                    "password": created_room_passwd if created_room_passwd else ""
                }
                headers = {"token": st.session_state.user_token}
                files = {
                    "cor_file": (uploaded_file.name, uploaded_file, "application/octet-stream")
                }
                response = requests.post(
                    f"{API_URL}/user/room/create",
                    headers=headers,
                    data=data,
                    files=files
                )
                if response.status_code == 200:
                    st.session_state.selected_room = response.json()
                    st.switch_page("pages/lobby.py")
                else:
                    error_detail = response.json().get("detail", "Unknown error")
                    st.error(f"Error creating room: {error_detail}")
            except Exception as e:
                st.error(f"Connection error: {str(e)}")
        else:
            st.error("Input a room_name and upload a file")
