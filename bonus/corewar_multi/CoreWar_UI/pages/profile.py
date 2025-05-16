import streamlit as st
import requests

API_URL = "http://localhost:8000"

if "user_token" not in st.session_state or not st.session_state.user_token:
    st.switch_page("home.py")
 
if st.session_state.in_room == True:
    st.switch_page("pages/lobby.py")
    
if "selected_room" in st.session_state and st.session_state.selected_room:
    st.switch_page("pages/lobby.py")

headers = {"token": st.session_state.user_token}
response = requests.get(f"{API_URL}/user/me", headers=headers)

if response and response.status_code == 200:
    user_data = response.json()
    
    st.session_state.user_id = user_data['id']
    st.title(f"👤 {user_data['username']}'s Profile")
    st.divider()
    
    col1, col2 = st.columns([1, 2])
    with col1:
        if user_data.get("profile_photo"):
            pp_path = f"{API_URL}/{user_data['profile_photo']}"
            st.image(pp_path, width=150)
    
    with col2:
        status = "🟢 Online" if user_data['is_online'] else "🔴 Offline"
        st.subheader(status)
        st.write(f"Score: {user_data.get('score', user_data['score'])}")
        
        if user_data.get('is_admin', False):
            st.success("Admin Privileges")
    
    if user_data.get('is_admin', False):
        st.divider()
        st.subheader("Admin Tools")
        
        admin_user_col, admin_room_col, admin_perm_col = st.columns(3)
        with admin_user_col:
            if st.button("Reset Users", help="Reset all user data"):
                reset_response = requests.delete(
                    f"{API_URL}/admin/reset",
                    headers=headers
                )
                if reset_response.status_code == 200:
                    st.success("All users successfully reset.")
                else:
                    st.error("Failed to reset users")

            with st.form("Delete A User Form"):
                user_name = st.text_input(
                    "User to delete",
                    help="Enter the name of the user to delete"
                )
                submit_delete = st.form_submit_button("Delete Specified user")
                
                if submit_delete:
                    if (user_name):
                        data = {"user" : user_name}
                        delete_response = requests.delete(
                            f"{API_URL}/admin/delete_user",
                            headers=headers,
                            data=data
                        )
                        if delete_response.status_code == 200:
                            st.success(f"User {user_name} successfully deleted!")
                        else:
                            st.error(f"Failed to delete user")
                    else:
                        st.error("Input a username.")

            if st.button("List Users", help="Show all registered users"):
                list_response = requests.get(
                    f"{API_URL}/admin/users",
                    headers=headers
                )
                if list_response.status_code == 200:
                    users = list_response.json()
                    st.dataframe(users, use_container_width=True)
                else:
                    st.error("Failed to fetch user list")
                            
        
        with admin_room_col:
            if st.button("Delete all Rooms", help="Delete all rooms in DB"):
                list_response = requests.delete(
                    f"{API_URL}/admin/rooms",
                    headers=headers
                )
                if list_response.status_code == 200:
                    st.success("All rooms Successfully deleted.")
                else:
                    st.error("Failed to fetch user list.")

            with st.form("Delete Room Form"):
                    room_id = st.number_input(
                        "Room ID to delete",
                        min_value=1,
                        step=1,
                        help="Enter the ID of the room to delete"
                    )
                    submit_delete = st.form_submit_button("Delete Specific Room")
                    
                    if submit_delete:
                        try:
                            delete_response = requests.delete(
                                f"{API_URL}/admin/rooms/{int(room_id)}",
                                headers=headers
                            )
                            
                            if delete_response.status_code == 200:
                                st.success(f"Room {room_id} successfully deleted!")
                            else:
                                error_detail = delete_response.json().get("detail", "Unknown error")
                                st.error(f"Failed to delete room: {error_detail}")
                                
                        except Exception as e:
                            st.error(f"Connection error: {str(e)}")

        with admin_perm_col:
            with st.form("Grant admin"):
                user_name = st.text_input(
                    "User to Promote",
                    help="Enter the name of the user to Promote to admin"
                )
                submit_promote = st.form_submit_button("Promote Specific User")
                
                if submit_promote:
                    try:
                        if (user_name):
                            data = {"user_name" : user_name}
                            promote_response = requests.patch(
                                f"{API_URL}/admin/users/grant_admin",
                                data=data,
                                headers=headers
                            )
                            
                            if promote_response.status_code == 200:
                                st.success(f"User {user_name} successfully promoted to admin!")
                            else:
                                st.error(f"Failed to update permissions")
                        else:
                            st.error("You must input a user to delete")
                            
                    except Exception as e:
                        st.error(f"Connection error: {str(e)}")


    st.divider()
    if st.button("🚪 Exit", key="logout", help="Logout from your account"):
        try:
            logout_response = requests.post(
                f"{API_URL}/auth/logout",
                headers=headers
            )
            if logout_response.status_code == 200:
                st.session_state.clear()
                st.switch_page("home.py")
            else:
                st.error("Failed to logout. Please try again.")
        except Exception as e:
            st.error(f"Connection error: {str(e)}")

    with st.form("Update Profile Form", clear_on_submit=True):
        st.subheader("Update Profile Information")
        
        current_password = st.text_input("Current Password*", type="password", 
                                    help="Required for verification")
        updated_name = st.text_input("New Username")
        updated_password = st.text_input("New Password", type="password")
        updated_pp = st.file_uploader("New Profile Picture", type=['jpeg', 'jpg', 'png'])
        
        submit_button = st.form_submit_button("↪️ Update Profile")
        
        if submit_button:
            if not (current_password and updated_name and updated_pp):
                st.error("Please fill in all fields")
            else:
                data = {"password": current_password}
                files = {}
                
                if updated_name:
                    data["new_username"] = updated_name
                if updated_password:
                    data["new_password"] = updated_password
                if updated_pp:
                    files["new_file"] = (updated_pp.name, updated_pp, updated_pp.type)
                
                try:
                    update_response = requests.put(
                        f"{API_URL}/auth/update",
                        headers=headers,
                        data=data,
                        files=files if files else None
                    )
                    
                    if update_response.status_code == 200:
                        st.success("Profile updated successfully! Please login again.")
                        st.session_state.clear()
                        st.switch_page("home.py")
                    else:
                        error_detail = update_response.json().get("detail", "Unknown error")
                        st.error(f"Update failed: {error_detail}")
                        
                except Exception as e:
                    st.error(f"Connection error: {str(e)}")

else:
    st.error("❌ Failed to fetch user information.")