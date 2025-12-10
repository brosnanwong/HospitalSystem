#pragma once
#include "doubly_structures.hpp"

namespace Member3 {
    
    // Matching algorithms
    void weightedJobMatch(DoublyJobNode* jobHead, DoublyResumeNode* resumeHead);
    void weightedResumeMatch(DoublyJobNode* jobHead, DoublyResumeNode* resumeHead);
    
}
