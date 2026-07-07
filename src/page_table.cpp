#include "page_table.h"

PageTable::PageTable(int frames) : numFrames(frames), totalFaults(0), totalRefs(0) {}

bool PageTable::isResident(int page) const {
    return resident.find(page) != resident.end();
}

void PageTable::loadPage(int page) {
    resident.insert(page);
    totalFaults++;
}

void PageTable::evictPage(int page) {
    resident.erase(page);
}

int PageTable::faultCount() const {
    return totalFaults;
}

int PageTable::occupiedFrames() const {
    return resident.size();
}

int PageTable::maxFrames() const {
    return numFrames;
}

std::unordered_set<int> PageTable::residentSet() const {
    return resident;
}

void PageTable::incRefs() {
    totalRefs++;
}

int PageTable::refCount() const {
    return totalRefs;
}
