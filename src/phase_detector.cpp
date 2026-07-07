#include "phase_detector.h"
#include <unordered_set>

PhaseDetector::PhaseDetector(int window) : windowSize(window) {}

PhaseType PhaseDetector::update(int newPageRef) {
    window.push_back(newPageRef);
    if ((int)window.size() > windowSize) {
        window.pop_front();
    }
    if ((int)window.size() < windowSize) {
        return PhaseType::UNKNOWN;
    }
    return classifyWindow(window);
}

PhaseType PhaseDetector::classifyWindow(const std::deque<int>& w) const {
    std::vector<int> refs(w.begin(), w.end());
    return classify(refs);
}

PhaseType PhaseDetector::classify(const std::vector<int>& refs) {
    if (refs.size() < 2) return PhaseType::RANDOM;

    int n = refs.size();
    std::unordered_set<int> distinct(refs.begin(), refs.end());
    int distinctCount = distinct.size();

    int monotonicCount = 0;
    for (size_t i = 1; i < refs.size(); i++) {
        int diff = refs[i] - refs[i-1];
        if (diff == 1 || diff == -1) {
            monotonicCount++;
        }
    }
    double monotonicRatio = (double)monotonicCount / (n - 1);
    double distinctRatio = (double)distinctCount / n;

    if (distinctRatio < 0.35) {
        return PhaseType::LOOP;
    }
    if (monotonicRatio > 0.7) {
        return PhaseType::SCAN;
    }
    return PhaseType::RANDOM;
}

int PhaseDetector::getWindowSize() const {
    return windowSize;
}
