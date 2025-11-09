#include "file_ops.h"
#include <iostream>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fstream>

using namespace std;

bool isDir(const string &path) {
    struct stat st{};
    if (stat(path.c_str(), &st) != 0) return false;
    return S_ISDIR(st.st_mode);
}

void listFiles(const string &path) {
    DIR *dir = opendir(path.c_str());
    if (!dir) {
        perror("Unable to open directory");
        return;
    }

    struct dirent *entry;
    cout << "\nFiles in " << path << ":\n";

    while ((entry = readdir(dir)) != nullptr) {
        cout << " - " << entry->d_name;
        if (entry->d_type == DT_DIR) cout << "/";
        cout << endl;
    }

    closedir(dir);
}

void changeDirectory(string &currentPath, const string &folder) {
    string newPath;

    if (folder == "..") {
        size_t pos = currentPath.find_last_of('/');
        newPath = (pos == string::npos) ? "." : currentPath.substr(0, pos);
    } else if (folder[0] == '/') {
        newPath = folder;
    } else {
        newPath = currentPath == "." ? folder : currentPath + "/" + folder;
    }

    if (chdir(newPath.c_str()) == 0) {
        char buffer[1024];
        getcwd(buffer, sizeof(buffer));
        currentPath = buffer;
    } else {
        perror("Cannot change directory");
    }
}

void copyFile(const string &src, const string &dest) {
    ifstream in(src, ios::binary);
    ofstream out(dest, ios::binary);

    if (!in || !out) {
        cerr << "Error opening files.\n";
        return;
    }

    out << in.rdbuf();
    cout << "File copied successfully.\n";
}

void moveFile(const string &src, const string &dest) {
    if (rename(src.c_str(), dest.c_str()) == 0)
        cout << "File moved successfully.\n";
    else
        perror("Error moving file");
}

void deleteFile(const string &file) {
    if (remove(file.c_str()) == 0)
        cout << "File deleted successfully.\n";
    else
        perror("Error deleting file");
}

void searchFile(const string &path, const string &name) {
    DIR *dir = opendir(path.c_str());
    if (!dir) return;

    struct dirent *entry;

    while ((entry = readdir(dir)) != nullptr) {
        string entryName = entry->d_name;

        if (entryName == "." || entryName == "..") continue;

        string fullPath = path + "/" + entryName;

        if (entryName == name)
            cout << "Found: " << fullPath << endl;

        if (entry->d_type == DT_DIR)
            searchFile(fullPath, name);
    }

    closedir(dir);
}

void showPermissions(const string &file) {
    struct stat st{};
    if (stat(file.c_str(), &st) != 0) {
        perror("Cannot access file");
        return;
    }

    cout << "Permissions for " << file << ": ";
    cout << ((st.st_mode & S_IRUSR) ? "r" : "-");
    cout << ((st.st_mode & S_IWUSR) ? "w" : "-");
    cout << ((st.st_mode & S_IXUSR) ? "x" : "-");
    cout << ((st.st_mode & S_IRGRP) ? "r" : "-");
    cout << ((st.st_mode & S_IWGRP) ? "w" : "-");
    cout << ((st.st_mode & S_IXGRP) ? "x" : "-");
    cout << ((st.st_mode & S_IROTH) ? "r" : "-");
    cout << ((st.st_mode & S_IWOTH) ? "w" : "-");
    cout << ((st.st_mode & S_IXOTH) ? "x" : "-");
    cout << endl;
}

void renameFile(const string &oldName, const string &newName) {
    if (rename(oldName.c_str(), newName.c_str()) == 0)
        cout << "File renamed successfully.\n";
    else
        perror("Error renaming file");
}
