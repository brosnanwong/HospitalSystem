#pragma once
#include "../linkedlist_util/linkedlist_util.hpp"
#include "doubly_structures.hpp"

namespace Member3 {
    
    // Convert singly linked lists to doubly linked lists
    DoublyJobNode* convertToDoublyJobs(JobNode* sHead);
    DoublyResumeNode* convertToDoublyResumes(ResumeNode* sHead);
    
    // Memory cleanup
    void freeDoublyJobs(DoublyJobNode* head);
    void freeDoublyResumes(DoublyResumeNode* head);
    
}
