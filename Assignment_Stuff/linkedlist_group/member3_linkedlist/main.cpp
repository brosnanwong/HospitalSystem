#include <iostream>
#include "../linkedlist_util/linkedlist_util.hpp"
#include "member3.hpp"
#include "performance_tracker.hpp"
using namespace std;
using namespace Member3;

// Custom skill list for filter input (no vector allowed)
struct SkillFilterNode {
    string skill;
    SkillFilterNode* next;
    
    SkillFilterNode(const string& s) : skill(s), next(nullptr) {}
};

class SkillFilterList {
private:
    SkillFilterNode* head;
    SkillFilterNode* tail;
    int count;
    
public:
    SkillFilterList() : head(nullptr), tail(nullptr), count(0) {}
    
    void add(const string& skill) {
        SkillFilterNode* newNode = new SkillFilterNode(skill);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }
    
    bool empty() const { return count == 0; }
    int size() const { return count; }
    
    // Iterator-like access
    SkillFilterNode* begin() const { return head; }
    
    ~SkillFilterList() {
        while (head) {
            SkillFilterNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Forward declarations
int countSkills(DoublySkillNode* skills);
void printDoublySkills(DoublySkillNode* skills);

// Helper function to count doubly linked skills
int countSkills(DoublySkillNode* skills) {
    int count = 0;
    while (skills) {
        count++;
        skills = skills->next;
    }
    return count;
}

// Helper function to print doubly linked skills
void printDoublySkills(DoublySkillNode* skills) {
    while (skills) {
        cout << skills->skill;
        if (skills->next) cout << ", ";
        skills = skills->next;
    }
}

// Deep copy functions (from original)
DoublyJobNode* deepCopyJobs(DoublyJobNode* original) {
    if (!original) return nullptr;
    
    DoublyJobNode* newHead = nullptr;
    DoublyJobNode* newTail = nullptr;
    
    for (DoublyJobNode* curr = original; curr; curr = curr->next) {
        DoublyJobNode* newJob = new DoublyJobNode(curr->jobID, curr->title);
        
        // Copy skills
        DoublySkillNode* skillHead = nullptr;
        DoublySkillNode* skillTail = nullptr;
        for (DoublySkillNode* skill = curr->skills; skill; skill = skill->next) {
            DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
            if (!skillHead) skillHead = skillTail = newSkill;
            else {
                skillTail->next = newSkill;
                newSkill->prev = skillTail;
                skillTail = newSkill;
            }
        }
        newJob->skills = skillHead;
        
        if (!newHead) newHead = newTail = newJob;
        else {
            newTail->next = newJob;
            newJob->prev = newTail;
            newTail = newJob;
        }
    }
    return newHead;
}

DoublyResumeNode* deepCopyResumes(DoublyResumeNode* original) {
    if (!original) return nullptr;
    
    DoublyResumeNode* newHead = nullptr;
    DoublyResumeNode* newTail = nullptr;
    
    for (DoublyResumeNode* curr = original; curr; curr = curr->next) {
        DoublyResumeNode* newResume = new DoublyResumeNode(curr->resumeID);
        
        // Copy skills
        DoublySkillNode* skillHead = nullptr;
        DoublySkillNode* skillTail = nullptr;
        for (DoublySkillNode* skill = curr->skills; skill; skill = skill->next) {
            DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
            if (!skillHead) skillHead = skillTail = newSkill;
            else {
                skillTail->next = newSkill;
                newSkill->prev = skillTail;
                skillTail = newSkill;
            }
        }
        newResume->skills = skillHead;
        
        if (!newHead) newHead = newTail = newResume;
        else {
            newTail->next = newResume;
            newResume->prev = newTail;
            newTail = newResume;
        }
    }
    return newHead;
}

void viewJobs(DoublyJobNode* originalJobs) {
    // Do deep copy outside performance measurement
    DoublyJobNode* workingList = deepCopyJobs(originalJobs);
    int offset = 0;
    
    while (true) {
        // Count total items
        int total = 0;
        DoublyJobNode* counter = workingList;
        while (counter) {
            total++;
            counter = counter->next;
        }
        
        // Navigate to offset
        DoublyJobNode* temp = workingList;
        for (int i = 0; i < offset && temp; i++) {
            temp = temp->next;
        }
        
        cout << "\n=== Jobs (showing " << (offset + 1) << "-" << min(offset + 10, total) << " of " << total << ") ===\n";
        int displayed = 0;
        while (temp && displayed < 10) {
            cout << "ID: " << temp->jobID << " | Title: " << temp->title 
                 << " | Skills (" << countSkills(temp->skills) << "): ";
            printDoublySkills(temp->skills);
            cout << "\n";
            temp = temp->next;
            displayed++;
        }
        
        cout << "\n1. Next 10\n2. Previous 10\n3. Sort\n4. Filter by skills\n5. Reset list\n0. Back\nSelect: ";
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
            cout << "Sort by:\n1. ID\n2. Number of skills\nSelect: ";
            int sortType;
            cin >> sortType;
            cout << "Order:\n1. Ascending\n2. Descending\nSelect: ";
            int order;
            cin >> order;
            cin.ignore();
            
            if (sortType == 1) {
                // Measure ONLY the sorting operation
                PerformanceTracker tracker;
                tracker.startMeasurement("Insertion Sort");
                
                insertionSortJobs(workingList);
                
                tracker.endMeasurement();
                
                if (order == 2) {
                    // Reverse the list for descending order
                    DoublyJobNode* prev = nullptr;
                    DoublyJobNode* current = workingList;
                    while (current) {
                        DoublyJobNode* next = current->next;
                        current->next = prev;
                        current->prev = next;
                        prev = current;
                        current = next;
                    }
                    workingList = prev;
                }
            } else if (sortType == 2) {
                sortJobsBySkillCount(workingList, order == 1);
            }
            offset = 0;
            cout << "List sorted.\n";
        }
        else if (choice == 4) {
            SkillFilterList skills;
            cout << "Enter skills to filter by (type '0' to stop):\n";
            string skill;
            while (true) {
                cout << "Skill: ";
                getline(cin, skill);
                if (skill == "0") break;
                if (!skill.empty()) {
                    // Check if skill exists in any job
                    bool skillExists = false;
                    for (DoublyJobNode* job = workingList; job && !skillExists; job = job->next) {
                        for (DoublySkillNode* jobSkill = job->skills; jobSkill; jobSkill = jobSkill->next) {
                            if (toLowerCopy(jobSkill->skill) == toLowerCopy(skill)) {
                                skillExists = true;
                                break;
                            }
                        }
                    }
                    
                    if (skillExists) {
                        skills.add(skill);
                    } else {
                        cout << "Warning: '" << skill << "' may not be a valid skill.\n";
                    }
                }
            }
            
            if (!skills.empty()) {
                PerformanceTracker tracker;
                tracker.startMeasurement("Filter Jobs by Skills");
                
                // Filter jobs that have ALL specified skills
                DoublyJobNode* filteredHead = nullptr;
                DoublyJobNode* filteredTail = nullptr;
                
                for (DoublyJobNode* current = workingList; current; current = current->next) {
                    bool hasAllSkills = true;
                    
                    // Check if job has all required skills
                    for (SkillFilterNode* reqSkillNode = skills.begin(); reqSkillNode; reqSkillNode = reqSkillNode->next) {
                        const string& reqSkill = reqSkillNode->skill;
                        bool hasSkill = false;
                        for (DoublySkillNode* jobSkill = current->skills; jobSkill; jobSkill = jobSkill->next) {
                            if (toLowerCopy(jobSkill->skill) == toLowerCopy(reqSkill)) {
                                hasSkill = true;
                                break;
                            }
                        }
                        if (!hasSkill) {
                            hasAllSkills = false;
                            break;
                        }
                    }
                    
                    if (hasAllSkills) {
                        // Create a copy of this job
                        DoublyJobNode* newJob = new DoublyJobNode(current->jobID, current->title);
                        
                        // Copy skills
                        DoublySkillNode* skillHead = nullptr;
                        DoublySkillNode* skillTail = nullptr;
                        for (DoublySkillNode* skill = current->skills; skill; skill = skill->next) {
                            DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
                            if (!skillHead) skillHead = skillTail = newSkill;
                            else {
                                skillTail->next = newSkill;
                                newSkill->prev = skillTail;
                                skillTail = newSkill;
                            }
                        }
                        newJob->skills = skillHead;
                        
                        if (!filteredHead) filteredHead = filteredTail = newJob;
                        else {
                            filteredTail->next = newJob;
                            newJob->prev = filteredTail;
                            filteredTail = newJob;
                        }
                    }
                }
                
                // Replace working list with filtered results
                freeDoublyJobs(workingList);
                workingList = filteredHead;
                offset = 0;
                
                tracker.endMeasurement();
                
                cout << "Filtered by skills: ";
                bool first = true;
                for (SkillFilterNode* skillNode = skills.begin(); skillNode; skillNode = skillNode->next) {
                    if (!first) cout << ", ";
                    cout << skillNode->skill;
                    first = false;
                }
                cout << "\n";
            }
        }
        else if (choice == 5) {
            freeDoublyJobs(workingList);
            workingList = deepCopyJobs(originalJobs);
            offset = 0;
            cout << "List reset to original.\n";
        }
    }
    freeDoublyJobs(workingList);
}

void viewResumes(DoublyResumeNode* originalResumes) {
    // Do deep copy outside performance measurement
    DoublyResumeNode* workingList = deepCopyResumes(originalResumes);
    int offset = 0;
    
    while (true) {
        // Count total items
        int total = 0;
        DoublyResumeNode* counter = workingList;
        while (counter) {
            total++;
            counter = counter->next;
        }
        
        // Navigate to offset
        DoublyResumeNode* temp = workingList;
        for (int i = 0; i < offset && temp; i++) {
            temp = temp->next;
        }
        
        cout << "\n=== Resumes (showing " << (offset + 1) << "-" << min(offset + 10, total) << " of " << total << ") ===\n";
        int displayed = 0;
        while (temp && displayed < 10) {
            cout << "ID: " << temp->resumeID 
                 << " | Skills (" << countSkills(temp->skills) << "): ";
            printDoublySkills(temp->skills);
            cout << "\n";
            temp = temp->next;
            displayed++;
        }
        
        cout << "\n1. Next 10\n2. Previous 10\n3. Sort\n4. Filter by skills\n5. Reset list\n0. Back\nSelect: ";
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
            cout << "Sort by:\n1. ID\n2. Number of skills\nSelect: ";
            int sortType;
            cin >> sortType;
            cout << "Order:\n1. Ascending\n2. Descending\nSelect: ";
            int order;
            cin >> order;
            cin.ignore();
            
            if (sortType == 1) {
                // Measure ONLY the sorting operation
                PerformanceTracker tracker;
                tracker.startMeasurement("Insertion Sort");
                
                insertionSortResumes(workingList);
                
                tracker.endMeasurement();
                
                if (order == 2) {
                    // Reverse the list for descending order
                    DoublyResumeNode* prev = nullptr;
                    DoublyResumeNode* current = workingList;
                    while (current) {
                        DoublyResumeNode* next = current->next;
                        current->next = prev;
                        current->prev = next;
                        prev = current;
                        current = next;
                    }
                    workingList = prev;
                }
            } else if (sortType == 2) {
                sortResumesBySkillCount(workingList, order == 1);
            }
            offset = 0;
            cout << "List sorted.\n";
        }
        else if (choice == 4) {
            SkillFilterList skills;
            cout << "Enter skills to filter by (type '0' to stop):\n";
            string skill;
            while (true) {
                cout << "Skill: ";
                getline(cin, skill);
                if (skill == "0") break;
                if (!skill.empty()) {
                    // Check if skill exists in any resume
                    bool skillExists = false;
                    for (DoublyResumeNode* resume = workingList; resume && !skillExists; resume = resume->next) {
                        for (DoublySkillNode* resumeSkill = resume->skills; resumeSkill; resumeSkill = resumeSkill->next) {
                            if (toLowerCopy(resumeSkill->skill) == toLowerCopy(skill)) {
                                skillExists = true;
                                break;
                            }
                        }
                    }
                    
                    if (skillExists) {
                        skills.add(skill);
                    } else {
                        cout << "Warning: '" << skill << "' may not be a valid skill.\n";
                    }
                }
            }
            
            if (!skills.empty()) {
                PerformanceTracker tracker;
                tracker.startMeasurement("Filter Resumes by Skills");
                
                // Filter resumes that have ALL specified skills
                DoublyResumeNode* filteredHead = nullptr;
                DoublyResumeNode* filteredTail = nullptr;
                
                for (DoublyResumeNode* current = workingList; current; current = current->next) {
                    bool hasAllSkills = true;
                    
                    // Check if resume has all required skills
                    for (SkillFilterNode* reqSkillNode = skills.begin(); reqSkillNode; reqSkillNode = reqSkillNode->next) {
                        const string& reqSkill = reqSkillNode->skill;
                        bool hasSkill = false;
                        for (DoublySkillNode* resumeSkill = current->skills; resumeSkill; resumeSkill = resumeSkill->next) {
                            if (toLowerCopy(resumeSkill->skill) == toLowerCopy(reqSkill)) {
                                hasSkill = true;
                                break;
                            }
                        }
                        if (!hasSkill) {
                            hasAllSkills = false;
                            break;
                        }
                    }
                    
                    if (hasAllSkills) {
                        // Create a copy of this resume
                        DoublyResumeNode* newResume = new DoublyResumeNode(current->resumeID);
                        
                        // Copy skills
                        DoublySkillNode* skillHead = nullptr;
                        DoublySkillNode* skillTail = nullptr;
                        for (DoublySkillNode* skill = current->skills; skill; skill = skill->next) {
                            DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
                            if (!skillHead) skillHead = skillTail = newSkill;
                            else {
                                skillTail->next = newSkill;
                                newSkill->prev = skillTail;
                                skillTail = newSkill;
                            }
                        }
                        newResume->skills = skillHead;
                        
                        if (!filteredHead) filteredHead = filteredTail = newResume;
                        else {
                            filteredTail->next = newResume;
                            newResume->prev = filteredTail;
                            filteredTail = newResume;
                        }
                    }
                }
                
                // Replace working list with filtered results
                freeDoublyResumes(workingList);
                workingList = filteredHead;
                offset = 0;
                
                tracker.endMeasurement();
                
                cout << "Filtered by skills: ";
                bool first = true;
                for (SkillFilterNode* skillNode = skills.begin(); skillNode; skillNode = skillNode->next) {
                    if (!first) cout << ", ";
                    cout << skillNode->skill;
                    first = false;
                }
                cout << "\n";
            }
        }
        else if (choice == 5) {
            freeDoublyResumes(workingList);
            workingList = deepCopyResumes(originalResumes);
            offset = 0;
            cout << "List reset to original.\n";
        }
    }
    freeDoublyResumes(workingList);
}

int main() {
    JobNode* sJobHead = nullptr;
    JobNode* sJobTail = nullptr;
    ResumeNode* sResumeHead = nullptr;
    ResumeNode* sResumeTail = nullptr;

    cout << "Loading data...\n";
    loadJobsFromCSV(sJobHead, sJobTail, "../../data/job_description.csv");
    loadResumeFromCSV(sResumeHead, sResumeTail, "../../data/resume.csv");

    DoublyJobNode* jobs = convertToDoublyJobs(sJobHead);
    DoublyResumeNode* resumes = convertToDoublyResumes(sResumeHead);

    while (true) {
        cout << "\n=== MAIN MENU ===\n";
        cout << "1. View Jobs/Resumes\n";
        cout << "2. Match Resume to Jobs\n";
        cout << "0. Exit\n";
        cout << "Select: ";
        
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 0) break;
        else if (choice == 1) {
            cout << "\n1. Jobs\n2. Resumes\nSelect: ";
            int subChoice;
            cin >> subChoice;
            cin.ignore();
            
            if (subChoice == 1) viewJobs(jobs);
            else if (subChoice == 2) viewResumes(resumes);
        }
        else if (choice == 2) {
            cout << "\n1. Job\n2. Resume\n0. Back\nSelect: ";
            int matchChoice;
            cin >> matchChoice;
            cin.ignore();
            
            if (matchChoice == 0) {
                // Do nothing, go back to main menu
            } else if (matchChoice == 1) {
                weightedJobMatch(jobs, resumes);
            } else if (matchChoice == 2) {
                weightedResumeMatch(jobs, resumes);
            }
        }
    }

    // Cleanup
    freeJobs(sJobHead);
    freeResumes(sResumeHead);
    freeDoublyJobs(jobs);
    freeDoublyResumes(resumes);

    return 0;
}
