#include "simulator.h"
#include "algorithms/lru.h"
#include "algorithms/mru.h"
#include "algorithms/clock.h"
#include <cmath>

Simulator::Simulator(int frames, int window)
    : pageTable(frames), phaseDetector(window),
      lruAlgo(std::make_unique<LRU>(frames)),
      mruAlgo(std::make_unique<MRU>(frames)),
      clockAlgo(std::make_unique<Clock>(frames)),
      numSwitches(0), loopFaults(0), scanFaults(0), randomFaults(0),
      loopSamples(0), scanSamples(0), randomSamples(0),
      lastSampleFaults(0), currentPhase(PhaseType::RANDOM) {}

Simulator::~Simulator() = default;

void Simulator::switchAlgorithm(const std::string& algoName) {
    if (algoName == "LRU") {
        activeAlgo = std::make_unique<LRU>(pageTable.maxFrames());
    } else if (algoName == "MRU") {
        activeAlgo = std::make_unique<MRU>(pageTable.maxFrames());
    } else if (algoName == "Clock") {
        activeAlgo = std::make_unique<Clock>(pageTable.maxFrames());
    }
    for (int p : pageTable.residentSet()) {
        activeAlgo->onLoad(p);
    }
    activeAlgoName = algoName;
    numSwitches++;
}

void Simulator::recordCurve(int refIndex) {
    int totalFaults = pageTable.faultCount();
    int deltaFaults = totalFaults - lastSampleFaults;
    double rate = (double)deltaFaults / 20.0 * 100.0;
    curveRefIndex.push_back(refIndex);
    curveFaults.push_back(totalFaults);
    faultRateCurve.push_back(rate);
    switch (currentPhase) {
        case PhaseType::LOOP: curvePhase.push_back("LOOP"); break;
        case PhaseType::SCAN: curvePhase.push_back("SCAN"); break;
        case PhaseType::RANDOM: curvePhase.push_back("RANDOM"); break;
        case PhaseType::UNKNOWN: curvePhase.push_back("UNKNOWN"); break;
    }
    curveAlgorithm.push_back(activeAlgoName);
    lastSampleFaults = totalFaults;
}

SimResult Simulator::run(const std::vector<int>& refs, const std::string& mode) {
    if (mode == "lru") {
        activeAlgo = std::make_unique<LRU>(pageTable.maxFrames());
        activeAlgoName = "LRU";
    } else if (mode == "mru") {
        activeAlgo = std::make_unique<MRU>(pageTable.maxFrames());
        activeAlgoName = "MRU";
    } else if (mode == "clock") {
        activeAlgo = std::make_unique<Clock>(pageTable.maxFrames());
        activeAlgoName = "Clock";
    } else {
        activeAlgo = std::make_unique<LRU>(pageTable.maxFrames());
        activeAlgoName = "LRU";
    }

    lastSampleFaults = 0;

    for (size_t i = 0; i < refs.size(); i++) {
        int page = refs[i];
        pageTable.incRefs();

        if (mode == "adaptive") {
            currentPhase = phaseDetector.update(page);
            std::string targetAlgo = activeAlgoName;
            switch (currentPhase) {
                case PhaseType::LOOP: targetAlgo = "LRU"; break;
                case PhaseType::SCAN: targetAlgo = "MRU"; break;
                case PhaseType::RANDOM: targetAlgo = "Clock"; break;
                case PhaseType::UNKNOWN: targetAlgo = activeAlgoName; break;
            }
            if (targetAlgo != activeAlgoName) {
                switchAlgorithm(targetAlgo);
            }
        }

        if (!pageTable.isResident(page)) {
            if (pageTable.occupiedFrames() >= pageTable.maxFrames()) {
                int victim = activeAlgo->selectVictim();
                pageTable.evictPage(victim);
                activeAlgo->onEvict(victim);
            }
            pageTable.loadPage(page);
            activeAlgo->onLoad(page);
            if (mode == "adaptive") {
                switch (currentPhase) {
                    case PhaseType::LOOP: loopFaults++; break;
                    case PhaseType::SCAN: scanFaults++; break;
                    case PhaseType::RANDOM: randomFaults++; break;
                    case PhaseType::UNKNOWN: break;
                }
            }
        } else {
            activeAlgo->onAccess(page);
        }

        if (i > 0 && i % 20 == 0) {
            recordCurve(i);
        }
    }

    result.totalRefs = refs.size();
    result.totalFaults = pageTable.faultCount();
    result.faultRate = (double)pageTable.faultCount() / refs.size() * 100.0;
    result.switches = mode == "adaptive" ? numSwitches : 0;
    result.loopFaults = loopFaults;
    result.scanFaults = scanFaults;
    result.randomFaults = randomFaults;
    result.loopSamples = loopSamples;
    result.scanSamples = scanSamples;
    result.randomSamples = randomSamples;
    result.faultRateCurve = faultRateCurve;
    result.curveRefIndex = curveRefIndex;
    result.curvePhase = curvePhase;
    result.curveAlgorithm = curveAlgorithm;
    result.curveFaults = curveFaults;

    return result;
}
