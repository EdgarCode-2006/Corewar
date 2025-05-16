import streamlit as st
import requests

API_URL = "http://localhost:8000"

if "show_login" not in st.session_state:
    st.session_state.show_login = True
if "show_register" not in st.session_state:
    st.session_state.show_register = False
if "username_submitted" not in st.session_state:
    st.session_state.username_submitted = False
if "username" not in st.session_state:
    st.session_state.username = ""

st.session_state.in_room = False
if st.session_state.username_submitted == False:
    st.markdown("""
        <style>
            section[data-testid="stSidebar"] {
                display: none;
            }
        </style>
        """, unsafe_allow_html=True
    )

st.title("Welcome to CoreWar Multi!")

def user_info(form_type):
    user_name = st.text_input(
        "Input a username",
        key=f"username_input_{form_type}"
    )
    user_password = st.text_input(
        "Input a password",
        type="password",
        key=f"password_input_{form_type}"
    )
    st.session_state.username = user_name
    return user_name, user_password

if st.session_state.username_submitted == False:
    if st.session_state.show_login:
        with st.form("Login Form"):
            st.header("Login")
            user_name, user_password = user_info("login")
            
            col1, col2 = st.columns([1, 2])
            with col1:
                login_btn = st.form_submit_button("Login")
            with col2:
                switch_to_register = st.form_submit_button("Create New Account")
            
            if login_btn:
                if user_name and user_password:
                    data = {"username" : user_name, "password" : user_password}
                    response = requests.post(f"{API_URL}/auth/login", data=data)
                    if response.status_code == 200:
                        st.session_state.username_submitted = True
                        st.session_state.user_token = response.json()["token"]
                        st.session_state.user_id = response.json()['user_id']
                        st.switch_page("pages/create_room.py")
                    else:
                        st.error("Wrong username or password.")
                else:
                    st.error("Fill in both fields.")
            
            if switch_to_register:
                st.session_state.show_login = False
                st.session_state.show_register = True
                st.rerun()

    if st.session_state.show_register:
        with st.form("Register Form"):
            st.header("Create Account")
            user_name, user_password = user_info("register")
            profile_picture = st.file_uploader("Choose a profile picture", 
                                            type=["png", "jpeg", "jpg"],
                                            key="profile_picture_uploader")
            col1, col2 = st.columns([1, 2])
            with col1:
                register_btn = st.form_submit_button("Create User")
            with col2:
                switch_to_login = st.form_submit_button("Back to Login")
            
            if register_btn:
                if user_name and user_password and profile_picture:
                    data = {"username": user_name, "password": user_password}
                    files = None
                    if profile_picture is not None:
                        files = {"file": (profile_picture.name, profile_picture, profile_picture.type)}
                    response = requests.post(
                        f"{API_URL}/auth/register",
                        data=data,
                        files=files
                    )
                    if response.status_code == 200:
                        st.session_state.username_submitted = True
                        st.session_state.user_token = response.json()["token"]
                        st.session_state.user_id = response.json()['user_id']
                        st.switch_page("pages/create_room.py")
                    else:
                        st.error("Error in user creation.")
                else:
                    st.error("Please fill in all fields.")
            
            if switch_to_login:
                st.session_state.show_login = True
                st.session_state.show_register = False
                st.rerun()