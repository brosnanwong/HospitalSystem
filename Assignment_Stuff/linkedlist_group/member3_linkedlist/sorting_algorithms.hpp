#pragma once
#include "doubly_structures.hpp"

namespace Member3 {
    
    // Insertion sort algorithms
    void insertionSortJobs(DoublyJobNode*& head);
    void insertionSortResumes(DoublyResumeNode*& head);
    void sortJobsBySkillCount(DoublyJobNode*& head, bool ascending = true);
    void sortResumesBySkillCount(DoublyResumeNode*& head, bool ascending = true);
    
}
