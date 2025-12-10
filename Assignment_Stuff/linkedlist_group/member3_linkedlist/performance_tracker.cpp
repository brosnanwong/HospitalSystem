#include "performance_tracker.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#endif

namespace Member3 {
    
    void PerformanceTracker::startMeasurement(const string& operation) {
        currentOperation = operation;
        initialMemory = getCurrentMemoryUsage();
        startTime = high_resolution_clock::now();
    }
    
    void PerformanceTracker::endMeasurement() {
        auto endTime = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(endTime - startTime);
        size_t finalMemory = getCurrentMemoryUsage();
        long long memoryDelta = (long long)finalMemory - (long long)initialMemory;
        
        // Show memory delta, but handle negative values better
        if (memoryDelta == 0) { // No change
            cout << "[Time: " << duration.count() << "ms | Memory: 0.0KB]" << endl;
        } else if (memoryDelta < 0) { // Memory was freed (net reduction)
            // Show as positive value with "net" indicator
            long long absMemory = abs(memoryDelta);
            if (absMemory < 1024) {
                cout << "[Time: " << duration.count() << "ms | Memory: -" 
                     << absMemory << "B (net freed)]" << endl;
            } else if (absMemory < 1024 * 1024) {
                double memoryKB = absMemory / 1024.0;
                cout << "[Time: " << duration.count() << "ms | Memory: -" 
                     << fixed << setprecision(1) << memoryKB << "KB (net freed)]" << endl;
            } else {
                double memoryMB = absMemory / (1024.0 * 1024.0);
                cout << "[Time: " << duration.count() << "ms | Memory: -" 
                     << fixed << setprecision(2) << memoryMB << "MB (net freed)]" << endl;
            }
        } else { // Memory was allocated (positive delta)
            if (memoryDelta < 1024) {
                cout << "[Time: " << duration.count() << "ms | Memory: +" 
                     << memoryDelta << "B]" << endl;
            } else if (memoryDelta < 1024 * 1024) {
                double memoryKB = memoryDelta / 1024.0;
                cout << "[Time: " << duration.count() << "ms | Memory: +" 
                     << fixed << setprecision(1) << memoryKB << "KB]" << endl;
            } else {
                double memoryMB = memoryDelta / (1024.0 * 1024.0);
                cout << "[Time: " << duration.count() << "ms | Memory: +" 
                     << fixed << setprecision(2) << memoryMB << "MB]" << endl;
            }
        }
    }
    
    size_t PerformanceTracker::getCurrentMemoryUsage() {
#ifdef _WIN32
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
            return pmc.WorkingSetSize;
        }
        return 0;
#else
        ifstream statusFile("/proc/self/status");
        string line;
        while (getline(statusFile, line)) {
            if (line.substr(0, 6) == "VmRSS:") {
                istringstream iss(line);
                string label, value, unit;
                iss >> label >> value >> unit;
                return stoul(value) * 1024;
            }
        }
        return 0;
#endif
    }
    
}
