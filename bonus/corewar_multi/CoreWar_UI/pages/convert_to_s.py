import streamlit as st
import requests

API_URL = "http://localhost:8000"

if "user_token" not in st.session_state or not st.session_state.user_token:
    st.switch_page("home.py")

if st.session_state.in_room == True:
    st.switch_page("pages/lobby.py")

if st.session_state.selected_room:
    st.switch_page("pages/lobby.py")

st.title("COR to Assembly Converter")

uploaded_file = st.file_uploader("Choose a .cor file", type=["cor"])

if uploaded_file is not None:
    if st.button("Convert to Assembly"):
        with st.spinner("Converting..."):
            try:
                url = f"{API_URL}/user/conversion/cor_to_s"
                
                files = {'file': (uploaded_file.name, uploaded_file.getvalue())}
                
                response = requests.post(url, files=files)
                if response.status_code == 200:
                    st.success("Conversion successful!")
                    
                    st.code(response.text, language="asm")
                    
                    st.download_button(
                        label="Download Assembly File",
                        data=response.content,
                        file_name=f"{uploaded_file.name.split('.')[0]}.s",
                        mime="text/plain"
                    )
                    st.snow()
                else:
                    st.error(f"Conversion failed (Status {response.status_code}): {response.text}")
                    
            except requests.exceptions.RequestException as e:
                st.error(f"Connection error: {str(e)}")
            except Exception as e:
                st.error(f"An error occurred: {str(e)}")