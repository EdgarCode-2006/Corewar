import streamlit as st
import requests
from streamlit_autorefresh import st_autorefresh
import pandas as pd
from urllib.parse import urljoin

if "user_token" not in st.session_state or not st.session_state.user_token:
    st.switch_page("home.py")

API_URL = "http://localhost:8000"

not_found = "http://localhost:8000/profile_photos/notfound.jpg"

st.title("LeaderBoard")

def get_leaderboard_info():
    response = requests.get(f"{API_URL}/leaderboard")
    return response.json()

def path_to_image_html(path):
    image_url = urljoin(API_URL, path)
    
    try:
        response = requests.head(image_url, timeout=3)
        if response.status_code == 200 and 'image' in response.headers.get('Content-Type', ''):
            return f'<img src="{image_url}" width="60">'
    except (requests.RequestException, ConnectionError):
        pass
    
    fallback_url = "http://localhost:8000/profile_photos/notfound.jpg"
    return f'<img src="{fallback_url}" width="60">'

leaderboard = get_leaderboard_info()
df = pd.DataFrame(leaderboard['leaderboard'])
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
    df[['score', 'username', 'Image', 'is_online']].to_html(index=False, escape=False),
    unsafe_allow_html=True
)

count = st_autorefresh(interval=1000, limit=None, key="refresh")

if ("username" in st.session_state):
    if (st.session_state.username == leaderboard['leaderboard'][0]['username']):
        st.success("You are the current champion")
