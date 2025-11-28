//
// Created by taha on 11/28/25.
//

#ifndef JSON_PARSER_READER_H
#define JSON_PARSER_READER_H

#include <fstream>
#include <string>
#include <filesystem>
#include <string>

class Reader {
    std::string text;
    std::string path;
public:
    Reader(const std::string& _path):path(_path){}

    void readFile() {
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("Cannot open file");

        const size_t size = std::filesystem::file_size(path);

        text.resize(size);
        file.read(text.data(), size);
    }
    const std::string& getText() const{
        return text;
    }

};
#endif //JSON_PARSER_READER_H