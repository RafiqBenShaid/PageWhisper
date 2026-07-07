#include "clock.h"

Clock::Clock(int frames) : capacity(frames), hand(0) {
    this->frames.resize(capacity, -1);
    occupied.resize(capacity, false);
}

int Clock::selectVictim() {
    while (true) {
        if (!occupied[hand]) {
            int victim = frames[hand];
            hand = (hand + 1) % capacity;
            return victim;
        }
        int page = frames[hand];
        if (refBits[page]) {
            refBits[page] = false;
        } else {
            int victim = page;
            occupied[hand] = false;
            pageIndex.erase(victim);
            hand = (hand + 1) % capacity;
            return victim;
        }
        hand = (hand + 1) % capacity;
    }
}

void Clock::onAccess(int page) {
    refBits[page] = true;
}

void Clock::onLoad(int page) {
    if (pageIndex.find(page) != pageIndex.end()) {
        return;
    }
    for (int i = 0; i < capacity; i++) {
        int idx = (hand + i) % capacity;
        if (!occupied[idx]) {
            frames[idx] = page;
            occupied[idx] = true;
            pageIndex[page] = idx;
            refBits[page] = true;
            return;
        }
    }
}

void Clock::onEvict(int page) {
    auto idxIt = pageIndex.find(page);
    if (idxIt != pageIndex.end()) {
        occupied[idxIt->second] = false;
        pageIndex.erase(idxIt);
    }
    refBits.erase(page);
}

std::string Clock::name() {
    return "Clock";
}
