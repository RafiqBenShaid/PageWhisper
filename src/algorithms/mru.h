#ifndef MRU_H
#define MRU_H

#include "algorithm.h"
#include <unordered_map>
#include <list>

class MRU : public ReplacementAlgorithm {
    int capacity;
    std::list<int> order;
    std::unordered_map<int, std::list<int>::iterator> map;
public:
    MRU(int frames);
    int selectVictim() override;
    void onAccess(int page) override;
    void onLoad(int page) override;
    void onEvict(int page) override;
    std::string name() override;
};

#endif
