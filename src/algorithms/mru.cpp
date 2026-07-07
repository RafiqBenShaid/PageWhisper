#include "mru.h"

MRU::MRU(int frames) : capacity(frames) {}

int MRU::selectVictim() {
    return order.front();
}

void MRU::onAccess(int page) {
    if (map.find(page) != map.end()) {
        order.erase(map[page]);
    }
    order.push_front(page);
    map[page] = order.begin();
}

void MRU::onLoad(int page) {
    order.push_front(page);
    map[page] = order.begin();
}

void MRU::onEvict(int page) {
    auto it = map.find(page);
    if (it != map.end()) {
        order.erase(it->second);
        map.erase(it);
    }
}

std::string MRU::name() {
    return "MRU";
}
