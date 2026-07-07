#ifndef PHASE_DETECTOR_H
#define PHASE_DETECTOR_H

#include <string>
#include <deque>
#include <vector>

enum class PhaseType { LOOP, SCAN, RANDOM, UNKNOWN };

class PhaseDetector {
    int windowSize;
    std::deque<int> window;
public:
    PhaseDetector(int window = 50);
    PhaseType update(int newPageRef);
    PhaseType classifyWindow(const std::deque<int>& w) const;
    static PhaseType classify(const std::vector<int>& refs);
    int getWindowSize() const;
};

#endif
