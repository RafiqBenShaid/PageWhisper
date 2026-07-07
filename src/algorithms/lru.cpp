#include "lru.h"

LRU::LRU(int frames) : capacity(frames) {}

int LRU::selectVictim() {
    return order.back();
}

void LRU::onAccess(int page) {
    if (map.find(page) != map.end()) {
        order.erase(map[page]);
    }
    order.push_front(page);
    map[page] = order.begin();
}

void LRU::onLoad(int page) {
    order.push_front(page);
    map[page] = order.begin();
}

void LRU::onEvict(int page) {
    auto it = map.find(page);
    if (it != map.end()) {
        order.erase(it->second);
        map.erase(it);
    }
}

std::string LRU::name() {
    return "LRU";
}
