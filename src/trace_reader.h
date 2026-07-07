#ifndef TRACE_READER_H
#define TRACE_READER_H

#include <string>
#include <vector>

struct TraceEntry {
    int page;
    char rw;
};

class TraceReader {
public:
    std::vector<TraceEntry> load(const std::string& filepath);
};

#endif
