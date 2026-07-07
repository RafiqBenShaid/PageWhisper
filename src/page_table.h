#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

#include <unordered_set>

class PageTable {
    int numFrames;
    std::unordered_set<int> resident;
    int totalFaults;
    int totalRefs;
public:
    PageTable(int frames = 8);
    bool isResident(int page) const;
    void loadPage(int page);
    void evictPage(int page);
    int faultCount() const;
    int occupiedFrames() const;
    int maxFrames() const;
    std::unordered_set<int> residentSet() const;
    void incRefs();
    int refCount() const;
};

#endif
