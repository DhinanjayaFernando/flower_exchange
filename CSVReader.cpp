#include "CSVReader.h"
#include <fstream>
#include <sstream>

using namespace std;

vector<string> CSVReader::parseLine(const string& line) {
    vector<string> fields;
    stringstream ss(line);
    string field;
    while (getline(ss, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

string CSVReader::trim(const string& s) {
    int start = 0;
    int end = s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r'))
        end--;
    return s.substr(start, end - start + 1);
}

vector<vector<string>> CSVReader::readFile(const string& filename) {
    vector<vector<string>> rows;
    ifstream inFile(filename);

    if (!inFile.is_open()) {
        return rows;
    }

    string line;
    getline(inFile, line);

    while (getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) continue;
        rows.push_back(parseLine(line));
    }

    inFile.close();
    return rows;
}
