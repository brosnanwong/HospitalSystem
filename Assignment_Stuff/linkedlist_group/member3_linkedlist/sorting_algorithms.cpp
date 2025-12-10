#include "sorting_algorithms.hpp"
#include "performance_tracker.hpp"

namespace Member3 {

    void insertionSortJobs(DoublyJobNode*& head) {
        PerformanceTracker tracker;
        tracker.startMeasurement("Sort Jobs by ID");
        
        if (!head || !head->next) {
            tracker.endMeasurement();
            return;
        }

        DoublyJobNode* sorted = nullptr;
        DoublyJobNode* current = head;

        while (current) {
            DoublyJobNode* nextNode = current->next;
            current->prev = current->next = nullptr;

            if (!sorted) {
                sorted = current;
            } else {
                DoublyJobNode* scan = sorted;
                DoublyJobNode* prevNode = nullptr;

                while (scan && scan->jobID < current->jobID) {
                    prevNode = scan;
                    scan = scan->next;
                }

                if (!prevNode) {
                    current->next = sorted;
                    sorted->prev = current;
                    sorted = current;
                } else if (!scan) {
                    prevNode->next = current;
                    current->prev = prevNode;
                } else {
                    prevNode->next = current;
                    current->prev = prevNode;
                    current->next = scan;
                    scan->prev = current;
                }
            }
            current = nextNode;
        }
        head = sorted;
        tracker.endMeasurement();
    }

    void insertionSortResumes(DoublyResumeNode*& head) {
        PerformanceTracker tracker;
        tracker.startMeasurement("Sort Resumes by ID");
        
        if (!head || !head->next) {
            tracker.endMeasurement();
            return;
        }

        DoublyResumeNode* sorted = nullptr;
        DoublyResumeNode* current = head;

        while (current) {
            DoublyResumeNode* nextNode = current->next;
            current->prev = current->next = nullptr;

            if (!sorted) { // First node becomes sorted list
                sorted = current;
            } else if (current->resumeID < sorted->resumeID) { //If smaller than head, put in front
                current->next = sorted;
                sorted->prev = current;
                sorted = current;
            } else { // Find position to insert
                DoublyResumeNode* temp = sorted;
                while (temp->next && temp->next->resumeID < current->resumeID) {
                    temp = temp->next;
                }
                current->next = temp->next;
                if (temp->next) temp->next->prev = current;
                temp->next = current;
                current->prev = temp;
            }
            current = nextNode;
        }
        head = sorted;
        tracker.endMeasurement();
    }

    int countSkills(DoublySkillNode* head) {
        int count = 0;
        while (head) {
            count++;
            head = head->next;
        }
        return count;
    }

    void sortJobsBySkillCount(DoublyJobNode*& head, bool ascending) {
        PerformanceTracker tracker;
        tracker.startMeasurement("Sort Jobs by Skill Count");
        
        if (!head || !head->next) {
            tracker.endMeasurement();
            return;
        }

        DoublyJobNode* sorted = nullptr;
        DoublyJobNode* current = head;

        while (current) {
            DoublyJobNode* nextNode = current->next;
            current->prev = current->next = nullptr;

            if (!sorted) { // First node becomes sorted list
                sorted = current;
            } else { // Insert in sorted order based on skill count
                int currentSkills = countSkills(current->skills);
                DoublyJobNode* scan = sorted;
                DoublyJobNode* prevNode = nullptr;

                while (scan) { // Find correct position
                    int scanSkills = countSkills(scan->skills);
                    bool shouldInsert = ascending ? (currentSkills < scanSkills) : (currentSkills > scanSkills);
                    if (shouldInsert) break;
                    prevNode = scan;
                    scan = scan->next;
                }

                if (!prevNode) { // Insert at head
                    current->next = sorted;
                    sorted->prev = current;
                    sorted = current;
                } else if (!scan) { // Insert at end
                    prevNode->next = current;
                    current->prev = prevNode;
                } else { // Insert in middle
                    prevNode->next = current;
                    current->prev = prevNode;
                    current->next = scan;
                    scan->prev = current;
                }
            }
            current = nextNode;
        }
        head = sorted;
        tracker.endMeasurement();
    }

    void sortResumesBySkillCount(DoublyResumeNode*& head, bool ascending) {
        PerformanceTracker tracker;
        tracker.startMeasurement("Sort Resumes by Skill Count");
        
        if (!head || !head->next) {
            tracker.endMeasurement();
            return;
        }

        DoublyResumeNode* sorted = nullptr;
        DoublyResumeNode* current = head;

        while (current) {
            DoublyResumeNode* nextNode = current->next;
            current->prev = current->next = nullptr;

            if (!sorted) {
                sorted = current;
            } else {
                int currentSkills = countSkills(current->skills);
                DoublyResumeNode* scan = sorted;
                DoublyResumeNode* prevNode = nullptr;

                while (scan) {
                    int scanSkills = countSkills(scan->skills);
                    bool shouldInsert = ascending ? (currentSkills < scanSkills) : (currentSkills > scanSkills);
                    if (shouldInsert) break;
                    prevNode = scan;
                    scan = scan->next;
                }

                if (!prevNode) {
                    current->next = sorted;
                    sorted->prev = current;
                    sorted = current;
                } else if (!scan) {
                    prevNode->next = current;
                    current->prev = prevNode;
                } else {
                    prevNode->next = current;
                    current->prev = prevNode;
                    current->next = scan;
                    scan->prev = current;
                }
            }
            current = nextNode;
        }
        head = sorted;
        tracker.endMeasurement();
    }

}
