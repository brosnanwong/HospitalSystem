#pragma once
#include <chrono>
#include <string>
#include <iostream>
using namespace std;
using namespace std::chrono;

namespace Member3 {
    
    class PerformanceTracker {
    private:
        high_resolution_clock::time_point startTime;
        size_t initialMemory;
        string currentOperation;
        
    public:
        void startMeasurement(const string& operation);
        void endMeasurement();
        size_t getCurrentMemoryUsage();
    };
    
}
