#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include "trace_reader.h"
#include "simulator.h"

struct Args {
    std::string trace;
    int frames = 8;
    std::string mode = "adaptive";
    int window = 50;
    std::string csv;
    bool compare = false;
};

Args parseArgs(int argc, char** argv) {
    Args args;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg.find("--trace=") == 0) args.trace = arg.substr(8);
        else if (arg.find("--frames=") == 0) args.frames = std::stoi(arg.substr(9));
        else if (arg.find("--mode=") == 0) args.mode = arg.substr(7);
        else if (arg.find("--window=") == 0) args.window = std::stoi(arg.substr(9));
        else if (arg.find("--csv=") == 0) args.csv = arg.substr(6);
        else if (arg == "--compare") args.compare = true;
    }
    return args;
}

void printResult(const SimResult& r, const std::string& label) {
    std::cout << "\n=== " << label << " ===\n";
    std::cout << "Total references: " << r.totalRefs << "\n";
    std::cout << "Total faults:     " << r.totalFaults << "\n";
    std::cout << "Fault rate:       " << std::fixed << std::setprecision(2) << r.faultRate << "%\n";
    if (r.switches > 0) {
        std::cout << "Algo switches:    " << r.switches << "\n";
    }
}

void saveCSV(const std::string& path, const SimResult& r) {
    std::ofstream f(path);
    f << "ref_index,phase,active_algorithm,cumulative_faults,fault_rate\n";
    for (size_t i = 0; i < r.curveRefIndex.size(); i++) {
        f << r.curveRefIndex[i] << ","
          << r.curvePhase[i] << ","
          << r.curveAlgorithm[i] << ","
          << r.curveFaults[i] << ","
          << std::fixed << std::setprecision(2) << r.faultRateCurve[i] << "\n";
    }
    f.close();
    std::cout << "CSV written to " << path << "\n";
}

int main(int argc, char** argv) {
    Args args = parseArgs(argc, argv);

    if (args.trace.empty()) {
        std::cerr << "Usage: ./pagewhisper --trace=<file> [--frames=N] [--mode=adaptive|lru|mru|clock] [--window=N] [--compare] [--csv=<file>]\n";
        return 1;
    }

    TraceReader reader;
    std::vector<TraceEntry> entries = reader.load(args.trace);
    if (entries.empty()) {
        std::cerr << "Error: no trace entries loaded from " << args.trace << "\n";
        return 1;
    }

    std::vector<int> refs;
    for (const auto& e : entries) refs.push_back(e.page);

    if (!args.compare) {
        Simulator sim(args.frames, args.window);
        SimResult r = sim.run(refs, args.mode);
        printResult(r, args.mode);
        if (!args.csv.empty()) saveCSV(args.csv, r);
    } else {
        std::vector<std::pair<std::string, std::string>> modes = {
            {"adaptive", "Adaptive"},
            {"lru", "LRU"},
            {"mru", "MRU"},
            {"clock", "Clock"}
        };
        std::vector<SimResult> results;

        for (const auto& [key, label] : modes) {
            Simulator sim(args.frames, args.window);
            results.push_back(sim.run(refs, key));
        }

        std::cout << "\n=== Comparison Table ===\n";
        std::cout << "Trace: " << args.trace << "  Frames: " << args.frames << "\n\n";
        std::cout << std::left << std::setw(12) << "Mode"
                  << std::right << std::setw(12) << "Faults"
                  << std::setw(14) << "Fault Rate %"
                  << std::setw(14) << "Switches" << "\n";
        std::cout << std::string(52, '-') << "\n";

        for (size_t i = 0; i < modes.size(); i++) {
            const auto& r = results[i];
            std::cout << std::left << std::setw(12) << modes[i].second
                      << std::right << std::setw(12) << r.totalFaults
                      << std::setw(14) << std::fixed << std::setprecision(2) << r.faultRate
                      << std::setw(14) << (modes[i].first == "adaptive" ? std::to_string(r.switches) : "N/A") << "\n";
        }

        if (!args.csv.empty()) saveCSV(args.csv, results[0]);
    }

    return 0;
}
