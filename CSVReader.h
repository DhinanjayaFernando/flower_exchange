#ifndef CSVREADER_H
#define CSVREADER_H

#include <string>
#include <vector>

class CSVReader {
public:
    static std::vector<std::string> parseLine(const std::string& line);
    static std::string trim(const std::string& s);
    static std::vector<std::vector<std::string>> readFile(const std::string& filename);
};

#endif
