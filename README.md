# 🗂️ File Explorer Application (C++ | Linux)

This is a console-based File Explorer application written in **C++** for the **Linux OS**, developed as part of the Wipro TalentNext Capstone Project.

It allows users to perform common file operations directly through a terminal interface such as listing files, navigating directories, copying, moving, deleting, searching files, and checking file permissions.

---

## ✅ Features

### 📁 File and Directory Operations
- List all files and folders in the current directory  
- Navigate between directories (supports `..` to go back)  
- Copy files  
- Move files  
- Delete files  

### 🔍 Search
- Recursively search for a file inside the directory tree  

### 🔒 Permissions
- View permissions (r, w, x) for user, group, and others  

---

## ✅ Technology Used
- **Language:** C++17  
- **Platform:** Linux (WSL2 / Ubuntu)  
- **Tools:** g++, make  
- **Libraries:**  
  - `<dirent.h>` for directory handling  
  - `<sys/stat.h>` for file metadata & permissions  
  - `<unistd.h>` for Linux system calls  
  - `<fstream>` for file manipulation  

---

## ✅ Project Structure

