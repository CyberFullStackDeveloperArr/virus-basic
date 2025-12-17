#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
#include <dirent.h>
#include <vector>
#include <cstdlib>

void duplicateFiles(const std::string& folderPath) {
    DIR* dir;
    struct dirent* entry;

    dir = opendir(folderPath.c_str());
    if (dir == NULL) {
        std::cerr << "Gagal membuka direktori!" << std::endl;
        return;
    }

    std::vector<std::string> files;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {
            files.push_back(entry->d_name);
        }
    }

    closedir(dir);

    for (const auto& fileName : files) {
        std::string filePath = folderPath + "\\" + fileName;
        std::string duplicateFilePath = folderPath + "\\" + "copy_" + fileName;

        std::ifstream source(filePath, std::ios::binary);
        if (!source) {
            std::cerr << "Gagal membuka file " << filePath << std::endl;
            continue;
        }

        std::ofstream destination(duplicateFilePath, std::ios::binary);
        if (!destination) {
            std::cerr << "Gagal membuat salinan untuk " << filePath << std::endl;
            continue;
        }

        destination << source.rdbuf();

        std::cout << "File digandakan: " << duplicateFilePath << std::endl;
    }
}

int main() {
    std::string folderPath = "."; 
    duplicateFiles(folderPath);

    std::string correctPassword = "password123";
    std::string inputPassword;

    while (true) {
        std::cout << "Masukkan password untuk menghapus file ganda: ";
        std::getline(std::cin, inputPassword);

        if (inputPassword == correctPassword) {
            std::cout << "Password benar! File ganda akan dihapus." << std::endl;

            DIR* dir = opendir(folderPath.c_str());
            if (dir == NULL) {
                std::cerr << "Gagal membuka direktori!" << std::endl;
                return 1;
            }

            struct dirent* entry;
            while ((entry = readdir(dir)) != NULL) {
                if (entry->d_type == DT_REG && std::string(entry->d_name).substr(0, 5) == "copy_") {
                    std::string fileToDelete = folderPath + "\\" + entry->d_name;
                    if (remove(fileToDelete.c_str()) == 0) {
                        std::cout << "Menghapus file: " << fileToDelete << std::endl;
                    } else {
                        std::cerr << "Gagal menghapus file: " << fileToDelete << std::endl;
                    }
                }
            }

            closedir(dir);
            break;
        } else {
            std::cout << "Password salah! Coba lagi." << std::endl;
        }
    }

    return 0;
}