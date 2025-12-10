#include "matching_algorithms.hpp"
#include "performance_tracker.hpp"
#include "../linkedlist_util/linkedlist_util.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

namespace Member3 {

    // Forward declaration - defined in sorting_algorithms.cpp
    int countSkills(DoublySkillNode* skills);

    struct MatchResult {
        int id;
        string title;
        double percentage;
        DoublySkillNode* matchedSkills;
        DoublySkillNode* allSkills;
        
        MatchResult(int i, const string& t, double p) : id(i), title(t), percentage(p), matchedSkills(nullptr), allSkills(nullptr) {}
    };

    // Custom container for MatchResult (no vector allowed)
    struct MatchResultNode {
        MatchResult result;
        MatchResultNode* next;
        
        MatchResultNode(const MatchResult& r) : result(r), next(nullptr) {}
    };

    class MatchResultList {
    private:
        MatchResultNode* head;
        MatchResultNode* tail;
        int count;
        
    public:
        MatchResultList() : head(nullptr), tail(nullptr), count(0) {}
        
        void push_back(const MatchResult& result) {
            MatchResultNode* newNode = new MatchResultNode(result);
            if (!head) {
                head = tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
            count++;
        }
        
        int size() const { return count; }
        bool empty() const { return count == 0; }
        
        // Array-like access for compatibility
        MatchResult& operator[](int index) {
            MatchResultNode* current = head;
            for (int i = 0; i < index && current; i++) {
                current = current->next;
            }
            return current->result;
        }
        
        // Sort function (bubble sort for simplicity)
        void sortByPercentage(bool descending = true) {
            if (count <= 1) return;
            
            for (int i = 0; i < count - 1; i++) {
                MatchResultNode* current = head;
                for (int j = 0; j < count - 1 - i; j++) {
                    bool shouldSwap = descending ? 
                        (current->next && current->next->result.percentage > current->result.percentage) :
                        (current->next && current->next->result.percentage < current->result.percentage);
                        
                    if (shouldSwap) {
                        // Swap the results
                        MatchResult temp = current->result;
                        current->result = current->next->result;
                        current->next->result = temp;
                    }
                    if (current->next) current = current->next;
                }
            }
        }
        
        // Filter function to remove results below minimum percentage
        void filterByMinPercentage(double minPercent) {
            MatchResultNode* current = head;
            MatchResultNode* prev = nullptr;
            
            while (current) {
                if (current->result.percentage < minPercent) {
                    // Remove this node
                    if (prev) {
                        prev->next = current->next;
                    } else {
                        head = current->next;
                    }
                    
                    if (current == tail) {
                        tail = prev;
                    }
                    
                    MatchResultNode* toDelete = current;
                    current = current->next;
                    delete toDelete;
                    count--;
                } else {
                    prev = current;
                    current = current->next;
                }
            }
        }
        
        ~MatchResultList() {
            while (head) {
                MatchResultNode* temp = head;
                head = head->next;
                delete temp;
            }
        }
    };

    void printSkills(DoublySkillNode* skills) {
        while (skills) {
            cout << skills->skill;
            if (skills->next) cout << ", ";
            skills = skills->next;
        }
    }

    // Helper functions for matched skills linked list
    void addMatchedSkill(DoublySkillNode*& head, DoublySkillNode*& tail, const string& skill) {
        DoublySkillNode* newSkill = new DoublySkillNode(skill);
        if (!head) {
            head = tail = newSkill;
        } else {
            tail->next = newSkill;
            newSkill->prev = tail;
            tail = newSkill;
        }
    }

    int countMatchedSkills(DoublySkillNode* head) {
        int count = 0;
        while (head) {
            count++;
            head = head->next;
        }
        return count;
    }

    void printMatchedSkills(DoublySkillNode* head) {
        bool first = true;
        while (head) {
            if (!first) cout << ", ";
            cout << head->skill;
            first = false;
            head = head->next;
        }
    }

    bool isSkillMatched(DoublySkillNode* matchedHead, const string& skill) {
        while (matchedHead) {
            if (toLowerCopy(matchedHead->skill) == toLowerCopy(skill)) {
                return true;
            }
            matchedHead = matchedHead->next;
        }
        return false;
    }

    void viewMatchResults(MatchResultList& matches) {
        int offset = 0;
        
        while (true) {
            int total = matches.size();
            
            cout << "\n=== Match Results (showing " << (offset + 1) << "-" << min(offset + 10, total) << " of " << total << ") ===\n";
            for (int i = offset; i < min(offset + 10, total); i++) {
                cout << "ID: " << matches[i].id << " | " << matches[i].title 
                     << " | Match: " << fixed << setprecision(1) << matches[i].percentage << "%\n";
                cout << "  Matched Skills (" << countMatchedSkills(matches[i].matchedSkills) << "): ";
                printMatchedSkills(matches[i].matchedSkills);
                
                // Show other skills (unmatched ones)
                cout << "\n  Other Skills: ";
                bool first = true;
                DoublySkillNode* skill = matches[i].allSkills;
                while (skill) {
                    if (!isSkillMatched(matches[i].matchedSkills, skill->skill)) {
                        if (!first) cout << ", ";
                        cout << skill->skill;
                        first = false;
                    }
                    skill = skill->next;
                }
                cout << "\n";
            }
            
            cout << "\n1. Next 10\n2. Previous 10\n3. Sort by percentage\n4. Filter by minimum percentage\n0. Back\nSelect: ";
            int choice;
            cin >> choice;
            cin.ignore();
            
            if (choice == 0) break;
            else if (choice == 1) {
                if (offset + 10 < total) offset += 10;
                else cout << "No more items.\n";
            }
            else if (choice == 2) {
                if (offset >= 10) offset -= 10;
                else cout << "Already at the beginning.\n";
            }
            else if (choice == 3) {
                cout << "Order:\n1. Highest to Lowest\n2. Lowest to Highest\nSelect: ";
                int order;
                cin >> order;
                cin.ignore();
                
                PerformanceTracker tracker;
                tracker.startMeasurement("Sort Match Results");
                
                if (order == 1) {
                    matches.sortByPercentage(true);  // descending
                } else {
                    matches.sortByPercentage(false); // ascending
                }
                
                tracker.endMeasurement();
                
                offset = 0;
                cout << "Results sorted by percentage.\n";
            }
            else if (choice == 4) {
                cout << "Enter minimum percentage (0-100): ";
                double minPercent;
                cin >> minPercent;
                cin.ignore();
                
                PerformanceTracker tracker;
                tracker.startMeasurement("Filter Match Results");
                
                matches.filterByMinPercentage(minPercent);
                
                tracker.endMeasurement();
                
                offset = 0;
                cout << "Filtered to show matches >= " << minPercent << "%\n";
            }
        }
    }

    void weightedJobMatch(DoublyJobNode* jobHead, DoublyResumeNode* resumeHead) {
        int jobID;
        cout << "Enter Job ID to match against (0 to go back): ";
        cin >> jobID;
        cin.ignore();
        
        if (jobID == 0) return;
        
        // Find the job
        DoublyJobNode* targetJob = jobHead;
        while (targetJob && targetJob->jobID != jobID) {
            targetJob = targetJob->next;
        }
        
        if (!targetJob) {
            cout << "Job ID not found.\n";
            return;
        }
        
        // Display job details
        cout << "\n=== Job Details ===\n";
        cout << "ID: " << targetJob->jobID << "\n";
        cout << "Title: " << targetJob->title << "\n";
        cout << "Skills (" << countSkills(targetJob->skills) << "): ";
        printSkills(targetJob->skills);
        cout << "\n\nProceed with matching? (y/n): ";
        
        char proceed;
        cin >> proceed;
        cin.ignore();
        
        if (proceed != 'y' && proceed != 'Y') return;
        
        PerformanceTracker tracker;
        tracker.startMeasurement("Weighted Job Match");
        
        // Calculate matches
        MatchResultList matches;
        int totalJobSkills = countSkills(targetJob->skills);
        
        for (DoublyResumeNode* resume = resumeHead; resume; resume = resume->next) {
            int matchedCount = 0;
            DoublySkillNode* matchedSkillsHead = nullptr;
            DoublySkillNode* matchedSkillsTail = nullptr;
            
            for (DoublySkillNode* jobSkill = targetJob->skills; jobSkill; jobSkill = jobSkill->next) {
                for (DoublySkillNode* resumeSkill = resume->skills; resumeSkill; resumeSkill = resumeSkill->next) {
                    if (toLowerCopy(jobSkill->skill) == toLowerCopy(resumeSkill->skill)) {
                        matchedCount++;
                        addMatchedSkill(matchedSkillsHead, matchedSkillsTail, jobSkill->skill);
                        break;
                    }
                }
            }
            
            if (matchedCount > 0) {
                double percentage = (double)matchedCount / totalJobSkills * 100.0;
                MatchResult result(resume->resumeID, "Resume", percentage);
                result.matchedSkills = matchedSkillsHead;
                result.allSkills = resume->skills;
                matches.push_back(result);
            }
        }
        
        // Sort by percentage descending
        matches.sortByPercentage(true);
        
        cout << "\n=== Match Results for Job: " << targetJob->title << " ===\n";
        cout << "Found " << matches.size() << " matching resumes.\n";
        
        tracker.endMeasurement();
        
        // Show results with pagination
        viewMatchResults(matches);
    }

    void weightedResumeMatch(DoublyJobNode* jobHead, DoublyResumeNode* resumeHead) {
        int resumeID;
        cout << "Enter Resume ID to match against (0 to go back): ";
        cin >> resumeID;
        cin.ignore();
        
        if (resumeID == 0) return;
        
        // Find the resume
        DoublyResumeNode* targetResume = resumeHead;
        while (targetResume && targetResume->resumeID != resumeID) {
            targetResume = targetResume->next;
        }
        
        if (!targetResume) {
            cout << "Resume ID not found.\n";
            return;
        }
        
        // Display resume details
        cout << "\n=== Resume Details ===\n";
        cout << "ID: " << targetResume->resumeID << "\n";
        cout << "Skills (" << countSkills(targetResume->skills) << "): ";
        printSkills(targetResume->skills);
        cout << "\n\nProceed with matching? (y/n): ";
        
        char proceed;
        cin >> proceed;
        cin.ignore();
        
        if (proceed != 'y' && proceed != 'Y') return;
        
        PerformanceTracker tracker;
        tracker.startMeasurement("Weighted Resume Match");
        
        // Calculate matches
        MatchResultList matches;
        
        for (DoublyJobNode* job = jobHead; job; job = job->next) {
            int matchedCount = 0;
            DoublySkillNode* matchedSkillsHead = nullptr;
            DoublySkillNode* matchedSkillsTail = nullptr;
            int totalJobSkills = countSkills(job->skills);
            
            for (DoublySkillNode* jobSkill = job->skills; jobSkill; jobSkill = jobSkill->next) {
                for (DoublySkillNode* resumeSkill = targetResume->skills; resumeSkill; resumeSkill = resumeSkill->next) {
                    if (toLowerCopy(jobSkill->skill) == toLowerCopy(resumeSkill->skill)) {
                        matchedCount++;
                        addMatchedSkill(matchedSkillsHead, matchedSkillsTail, jobSkill->skill);
                        break;
                    }
                }
            }
            
            if (matchedCount > 0) {
                double percentage = (double)matchedCount / totalJobSkills * 100.0;
                MatchResult result(job->jobID, job->title, percentage);
                result.matchedSkills = matchedSkillsHead;
                result.allSkills = job->skills;
                matches.push_back(result);
            }
        }
        
        // Sort by percentage descending
        matches.sortByPercentage(true);
        
        cout << "\n=== Match Results for Resume ID: " << targetResume->resumeID << " ===\n";
        cout << "Found " << matches.size() << " matching jobs.\n";
        
        tracker.endMeasurement();
        
        // Show results with pagination
        viewMatchResults(matches);
    }
}
