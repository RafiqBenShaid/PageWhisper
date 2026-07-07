#ifndef CLOCK_H
#define CLOCK_H

#include "algorithm.h"
#include <vector>
#include <unordered_map>

class Clock : public ReplacementAlgorithm {
    int capacity;
    std::vector<int> frames;
    std::vector<bool> occupied;
    std::unordered_map<int, bool> refBits;
    std::unordered_map<int, int> pageIndex;
    int hand;
public:
    Clock(int frames);
    int selectVictim() override;
    void onAccess(int page) override;
    void onLoad(int page) override;
    void onEvict(int page) override;
    std::string name() override;
};

#endif
