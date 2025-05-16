import streamlit as st
import requests

API_URL = "http://localhost:8000"

if "user_token" not in st.session_state or not st.session_state.user_token:
    st.switch_page("home.py")

if st.session_state.in_room == True:
    st.switch_page("pages/lobby.py")

if st.session_state.selected_room:
    st.switch_page("pages/lobby.py")

st.title("Assembly to COR Converter")

uploaded_file = st.file_uploader("Choose a .s file", type=["s"], accept_multiple_files=False)

if uploaded_file is not None:
    if st.button("Convert to COR"):
        with st.spinner("Converting..."):
            try:
                url = f"{API_URL}/user/conversion/s_to_cor"
                files = {'file': (uploaded_file.name, uploaded_file.getvalue())}
                
                response = requests.post(url, files=files)
                if response.status_code == 200:
                    st.success("Conversion successful!")
                    
                    st.download_button(
                        label="Download COR File",
                        data=response.content,
                        file_name=f"{uploaded_file.name.split('.')[0]}.cor",
                        mime="text/plain"
                    )
                    st.toast("Fichier téléchargé avec succès ✅", icon="📂")
                    st.balloons()
                else:
                    st.error(f"Conversion failed (Status {response.status_code}): {response.text}")
                    
            except Exception as e:
                st.error(f"An error occurred: {str(e)}")