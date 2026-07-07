#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <string>

class ReplacementAlgorithm {
public:
    virtual ~ReplacementAlgorithm() = default;
    virtual int selectVictim() = 0;
    virtual void onAccess(int page) = 0;
    virtual void onLoad(int page) = 0;
    virtual void onEvict(int page) {}
    virtual std::string name() = 0;
};

#endif
