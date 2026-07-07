#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "page_table.h"
#include "phase_detector.h"
#include "algorithms/algorithm.h"
#include <memory>
#include <vector>
#include <string>

class LRU;
class MRU;
class Clock;

struct SimResult {
    int totalRefs;
    int totalFaults;
    double faultRate;
    int switches;
    int loopFaults;
    int scanFaults;
    int randomFaults;
    int loopSamples;
    int scanSamples;
    int randomSamples;
    std::vector<double> faultRateCurve;
    std::vector<int> curveRefIndex;
    std::vector<std::string> curvePhase;
    std::vector<std::string> curveAlgorithm;
    std::vector<int> curveFaults;
};

class Simulator {
    PageTable pageTable;
    PhaseDetector phaseDetector;
    std::unique_ptr<ReplacementAlgorithm> activeAlgo;
    std::unique_ptr<LRU> lruAlgo;
    std::unique_ptr<MRU> mruAlgo;
    std::unique_ptr<Clock> clockAlgo;
    int numSwitches;
    int loopFaults, scanFaults, randomFaults;
    int loopSamples, scanSamples, randomSamples;
    std::string activeAlgoName;
    int lastSampleFaults;
    PhaseType currentPhase;
    std::vector<double> faultRateCurve;
    std::vector<int> curveRefIndex;
    std::vector<std::string> curvePhase;
    std::vector<std::string> curveAlgorithm;
    std::vector<int> curveFaults;
    SimResult result;
    void switchAlgorithm(const std::string& algoName);
    void recordCurve(int refIndex);
public:
    Simulator(int frames = 8, int window = 50);
    ~Simulator();
    SimResult run(const std::vector<int>& refs, const std::string& mode = "adaptive");
};

#endif
