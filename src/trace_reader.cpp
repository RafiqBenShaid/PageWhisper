#include "trace_reader.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::vector<TraceEntry> TraceReader::load(const std::string& filepath) {
    std::vector<TraceEntry> entries;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: could not open trace file: " << filepath << std::endl;
        return entries;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        TraceEntry entry;
        entry.rw = 'R';
        if (!(iss >> entry.page)) continue;
        iss >> entry.rw;
        entries.push_back(entry);
    }
    return entries;
}
