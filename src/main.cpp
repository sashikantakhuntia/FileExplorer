#include <iostream>
#include <string>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fstream>
#include <cstring>
#include "file_ops.h"

using namespace std;

string currentPath = ".";

void showMenu() {
    cout << "\n===== Simple File Explorer =====" << endl;
    cout << "Current Directory: " << currentPath << endl;
    cout << "1. List Files" << endl;
    cout << "2. Change Directory" << endl;
    cout << "3. Copy File" << endl;
    cout << "4. Move File" << endl;
    cout << "5. Delete File" << endl;
    cout << "6. Search File" << endl;
    cout << "7. File Permissions" << endl;
    cout << "8. Rename File" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    int choice;

    while (true) {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            listFiles(currentPath);
            break;

        case 2: {
            string folder;
            cout << "Enter folder name (.. to go up or full path): ";
            cin >> folder;
            changeDirectory(currentPath, folder);
            break;
        }

        case 3: {
            string src, dest;
            cout << "Enter source file: ";
            cin >> src;
            cout << "Enter destination path/name: ";
            cin >> dest;
            copyFile(src, dest);
            break;
        }

        case 4: {
            string src, dest;
            cout << "Enter source file: ";
            cin >> src;
            cout << "Enter destination path/name: ";
            cin >> dest;
            moveFile(src, dest);
            break;
        }

        case 5: {
            string file;
            cout << "Enter file name to delete: ";
            cin >> file;
            deleteFile(file);
            break;
        }

        case 6: {
            string name;
            cout << "Enter file name to search: ";
            cin >> name;
            searchFile(currentPath, name);
            break;
        }

        case 7: {
            string file;
            cout << "Enter file name to view permissions: ";
            cin >> file;
            showPermissions(file);
            break;
        }

        case 8: {
            string oldName, newName;
            cout << "Enter current file name: ";
            cin >> oldName;
            cout << "Enter new file name: ";
            cin >> newName;
            renameFile(oldName, newName);
            break;
        }

        case 9:
            cout << "Exiting... Goodbye!" << endl;
            return 0;

        default:
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}
