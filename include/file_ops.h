#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <string>

void listFiles(const std::string &path);
void changeDirectory(std::string &currentPath, const std::string &folder);
void copyFile(const std::string &src, const std::string &dest);
void moveFile(const std::string &src, const std::string &dest);
void deleteFile(const std::string &file);
void searchFile(const std::string &path, const std::string &name);
void showPermissions(const std::string &file);
void renameFile(const std::string &oldName, const std::string &newName);   // ✅ NEW

#endif
