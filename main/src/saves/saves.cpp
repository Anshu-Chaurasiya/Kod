#include <iostream>
#include <vector>
#include <fstream>
#include <string>

const static std::string main_save_file = "save.bin";

void saveData(const std::vector<std::string> &data) {
    std::ofstream file(main_save_file, std::ios::trunc);

    if (!file.is_open()) {
        std::cerr << "File could not be accessed!" << '\n';
        return;
    }

    for (const std::string &entry : data) {
        file << entry << '\n';
    }

    if (!file) {
        std::cerr << "Failed to write save file!\n";
        return;
    }
    std::cout << "Data Saved" << '\n';
}

std::vector<std::string> fetchData() {
    std::ifstream file(main_save_file);

    std::vector<std::string> data;
    data.reserve(3);
    if (!file.is_open()) {
        std::cerr << "File could not be accessed!" << '\n';
        return data;
    }

    std::string line;
    while (std::getline(file, line)) {
        data.push_back(line);
    }

    if (!file.eof()) {
        std::cout << "Error while reading file!, partial data fetched!\n";
        return data;
    }

    std::cout << "Data Fetched" << '\n';
    return data;
}