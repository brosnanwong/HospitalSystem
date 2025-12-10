#include "display.hpp"
#include "matching.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>
using namespace std;
using namespace std::chrono;
// Forward declaration - defined in main.cpp
size_t getCurrentMemoryUsage();

void displayJobs(JobNode* head, int start, int count, int total) {
    JobNode* cur = head;
    for (int i = 1; i < start && cur; ++i) cur = cur->next;
    cout << "\n==============================\n";
    cout << "             JOBS\n";
    cout << "(showing results " << start << "-" << min(start + count - 1, total)
         << " of " << total << ")\n";
    cout << "==============================\n";
    int shown = 0;
    while (cur && shown < count) {
        cout << "Job ID: " << cur->jobID << " (" << cur->title << ")\n";
        cout << "Skills: ";
        printSkill(cur->skills);
        cout << "------------------\n";
        cur = cur->next;
        shown++;
    }
}

void displayResumesFromView(ResumeView* head, int start, int count, int total) {
    ResumeView* cur = head;
    for (int i = 1; i < start && cur; ++i) cur = cur->next;
    cout << "\n==============================\n";
    cout << "           RESUMES\n";
    cout << "(showing results " << start << "-" << min(start + count - 1, total)
         << " of " << total << ")\n";
    cout << "==============================\n";
    int shown = 0;
    while (cur && shown < count) {
        if (countSkills(cur->res->skills) > 0) {
            cout << "Resume ID: " << cur->res->resumeID << "\n";
            cout << "Skills: ";
            printSkill(cur->res->skills);
            cout << "------------------\n";
            shown++;
        }
        cur = cur->next;
    }
}

bool jobHasAllSkills(JobNode* job, SkillNode* filters) {
    for (SkillNode* f = filters; f; f = f->next) {
        bool found = false;
        for (SkillNode* s = job->skills; s; s = s->next)
            if (toLowerCopy(s->skill) == toLowerCopy(f->skill)) { found = true; break; }
        if (!found) return false;
    }
    return true;
}

bool resumeHasAllSkills(ResumeNode* resume, SkillNode* filters) {
    for (SkillNode* f = filters; f; f = f->next) {
        bool found = false;
        for (SkillNode* s = resume->skills; s; s = s->next)
            if (toLowerCopy(s->skill) == toLowerCopy(f->skill)) { found = true; break; }
        if (!found) return false;
    }
    return true;
}

void filteredJobView(JobNode* jobHead) {
    if (!jobHead) {
        cout << "No jobs available.\n";
        return;
    }

    while (true) {
        cout << "\nEnter skill(s) to filter (comma-separated): ";
        string input;
        getline(cin, input);
        SkillNode* filters = nullptr; SkillNode* tail = nullptr;
        stringstream ss(input); string token;
        bool valid = true;
        
        while (getline(ss, token, ',')) {
            string sk = trim(token);
            if (sk.empty()) continue;
            if (!skillExistsInJobs(jobHead, sk)) {
                cout << "Error: Skill '" << sk << "' not recognized.\n";
                cout << "1. Return to previous menu\n2. Try another skill\nChoose option: ";
                string choice;
                getline(cin, choice);
                if (choice == "1") {
                    freeSkills(filters);
                    return;
                }
                valid = false;
                break;
            }
            insertSkill(filters, tail, sk);
        }
        if (!valid) { freeSkills(filters); continue; }

        JobNode* matches[10000];
        int totalMatches = 0;

        auto filterStart = high_resolution_clock::now();
        size_t memBefore = getCurrentMemoryUsage();
        
        for (JobNode* current = jobHead; current; current = current->next) {
            if (jobHasAllSkills(current, filters)) {
                matches[totalMatches++] = current;
            }
        }

        auto filterEnd = high_resolution_clock::now();
        double filterTime = duration<double, milli>(filterEnd - filterStart).count();
        cout << fixed << setprecision(1);
        size_t memAfter = getCurrentMemoryUsage();
        long long memoryDelta = (long long)memAfter - (long long)memBefore;
        cout << "\n[Time: " << filterTime << "ms | Memory: " << (memoryDelta == 0 ? "0.0KB" : to_string(memoryDelta/1024.0) + "KB") << "]\n";

        if (totalMatches == 0) {
            cout << "No jobs found with all specified skills.\n";
            freeSkills(filters);
            break;
        }

        string skillList = "";
        for (SkillNode* f = filters; f; f = f->next) {
            if (!skillList.empty()) skillList += ", ";
            skillList += f->skill;
        }

        int startIndex = 0;
        const int pageSize = 10;
        bool viewing = true;
        
        while (viewing) {
            cout << "\n==============================\n";
            cout << "    FILTERED JOBS: " << skillList << "\n";
            cout << "(showing results " << (startIndex + 1) << "-" 
                 << min(startIndex + pageSize, totalMatches) << " of " << totalMatches << ")\n";
            cout << "==============================\n";
            
            int shown = 0;
            for (int i = startIndex; i < totalMatches && shown < pageSize; i++, shown++) {
                cout << "Job ID: " << matches[i]->jobID << " (" << matches[i]->title << ")\n";
                cout << "Skills: ";
                printSkill(matches[i]->skills);
                cout << "------------------\n";
            }
            
            cout << "\n1. View next 10\n2. View previous 10\n3. Back to job menu\nChoose option: ";
            string choice;
            getline(cin, choice);
            
            if (choice == "1") {
                if (startIndex + pageSize < totalMatches) {
                    startIndex += pageSize;
                } else {
                    cout << "No more results.\n";
                }
            } else if (choice == "2") {
                if (startIndex - pageSize >= 0) {
                    startIndex -= pageSize;
                } else {
                    cout << "Already at beginning.\n";
                }
            } else if (choice == "3") {
                viewing = false;
            } else {
                cout << "Invalid input.\n";
            }
        }
        
        freeSkills(filters);
        break;
    }
}

void filteredResumeView(ResumeNode* resumeHead) {
    while (true) {
        cout << "\nEnter skill(s) to filter (comma-separated): ";
        string input; getline(cin, input);
        SkillNode* filters = nullptr; SkillNode* tail = nullptr;
        stringstream ss(input); string token;
        bool valid = true;
        
        while (getline(ss, token, ',')) {
            string sk = trim(token);
            if (sk.empty()) continue;
            if (!skillExistsInResumes(resumeHead, sk)) {
                cout << "Error: Skill '" << sk << "' not recognized.\n";
                cout << "1. Return to previous menu\n2. Try another skill\nChoose option: ";
                string choice;
                getline(cin, choice);
                if (choice == "1") {
                    freeSkills(filters);
                    return;
                }
                valid = false;
                break;
            }
            insertSkill(filters, tail, sk);
        }
        if (!valid) { freeSkills(filters); continue; }
        
        ResumeNode* matches[10000];
        int totalMatches = 0;
        
        for (ResumeNode* r = resumeHead; r; r = r->next) {
            if (resumeHasAllSkills(r, filters)) {
                matches[totalMatches++] = r;
            }
        }
        
        if (totalMatches == 0) {
            cout << "No resumes match all entered skills.\n";
            freeSkills(filters);
            break;
        }
        
        string skillList = "";
        for (SkillNode* f = filters; f; f = f->next) {
            if (!skillList.empty()) skillList += ", ";
            skillList += f->skill;
        }
        
        int startIndex = 0;
        const int pageSize = 10;
        bool viewing = true;
        
        while (viewing) {
            cout << "\n==============================\n";
            cout << "  FILTERED RESUMES: " << skillList << "\n";
            cout << "(showing results " << (startIndex + 1) << "-" 
                 << min(startIndex + pageSize, totalMatches) << " of " << totalMatches << ")\n";
            cout << "==============================\n";
            
            int shown = 0;
            for (int i = startIndex; i < totalMatches && shown < pageSize; i++, shown++) {
                cout << "Resume ID: " << matches[i]->resumeID << "\n";
                cout << "Skills: ";
                printSkill(matches[i]->skills);
                cout << "------------------\n";
            }
            
            cout << "\n1. View next 10\n2. View previous 10\n3. Back to resume menu\nChoose option: ";
            string choice;
            getline(cin, choice);
            
            if (choice == "1") {
                if (startIndex + pageSize < totalMatches) {
                    startIndex += pageSize;
                } else {
                    cout << "No more results.\n";
                }
            } else if (choice == "2") {
                if (startIndex - pageSize >= 0) {
                    startIndex -= pageSize;
                } else {
                    cout << "Already at beginning.\n";
                }
            } else if (choice == "3") {
                viewing = false;
            } else {
                cout << "Invalid input.\n";
            }
        }
        
        freeSkills(filters);
        break;
    }
}

void interactiveJobView(JobNode*& jobHead) {
    if (!jobHead) { cout << "No jobs to display.\n"; return; }
    mergeSortJobs(&jobHead, 1);
    int total = getJobCount(jobHead);
    int startIndex = 1;
    const int pageSize = 10;
    bool viewing = true;
    while (viewing) {
        auto tstart = high_resolution_clock::now();
        displayJobs(jobHead, startIndex, pageSize, total);
        auto tend = high_resolution_clock::now();
        double timeTaken = duration<double, milli>(tend - tstart).count();

        cout << fixed << setprecision(2);
        cout << "\n[Time: " << timeTaken << "ms | Memory: 0.0KB]\n";
        cout << "\n1. View next 10\n2. View previous 10\n3. Sort\n4. Filter by skills\n5. Back to main menu\nChoose option: ";
        string choice; getline(cin, choice);
        if (choice == "1") {
            if (startIndex + pageSize <= total) startIndex += pageSize;
            else cout << "No more jobs.\n";
        } else if (choice == "2") {
            if (startIndex - pageSize >= 1) startIndex -= pageSize;
            else cout << "Already at beginning.\n";
        } else if (choice == "3") {
            cout << "\nSort Options:\n1. Sort by Job ID (ascending)\n2. Sort by Number of Skills (ascending)\n3. Sort by Job ID (descending)\n4. Back\nChoose: ";
            string sortChoice; getline(cin, sortChoice);
            if (sortChoice == "1" || sortChoice == "2" || sortChoice == "3") {
                auto sstart = high_resolution_clock::now();
                int sortType = (sortChoice == "1") ? 1 : (sortChoice == "2") ? 2 : 3;
                mergeSortJobs(&jobHead, sortType);
                auto send = high_resolution_clock::now();
                cout << "\nSorting completed in " << duration<double, milli>(send - sstart).count() << " ms.\n";
                startIndex = 1;
            } else if (sortChoice == "4") {
                // Do nothing, just go back
            } else {
                cout << "Invalid sort option.\n";
            }
        } else if (choice == "4") {
            filteredJobView(jobHead);
        } else if (choice == "5") viewing = false;
        else cout << "Invalid input.\n";
    }
}

void interactiveResumeView(ResumeNode*& resumeHead) {
    if (!resumeHead) { cout << "No resumes to display.\n"; return; }
    ResumeView* vhead = makeResumeViewFromList(resumeHead);
    mergeSortResumeView(&vhead, 1);
    int total = getResumeViewCount(vhead);
    int startIndex = 1;
    const int pageSize = 10;
    bool viewing = true;
    while (viewing) {
        auto tstart = high_resolution_clock::now();
        displayResumesFromView(vhead, startIndex, pageSize, total);
        auto tend = high_resolution_clock::now();
        double timeTaken = duration<double, milli>(tend - tstart).count();

        cout << fixed << setprecision(2);
        cout << "\n[Time: " << timeTaken << "ms | Memory: 0.0KB]\n";
        cout << "\n1. View next 10\n2. View previous 10\n3. Sort\n4. Filter by skills\n5. Back to main menu\nChoose option: ";
        string choice; getline(cin, choice);
        if (choice == "1") {
            if (startIndex + pageSize <= total) startIndex += pageSize;
            else cout << "No more resumes.\n";
        } else if (choice == "2") {
            if (startIndex - pageSize >= 1) startIndex -= pageSize;
            else cout << "Already at beginning.\n";
        } else if (choice == "3") {
            cout << "\nSort Options:\n1. Sort by Resume ID (ascending)\n2. Sort by Number of Skills (ascending)\n3. Sort by Resume ID (descending)\n4. Back\nChoose: ";
            string sortChoice; getline(cin, sortChoice);
            if (sortChoice == "1" || sortChoice == "2" || sortChoice == "3") {
                auto sstart = high_resolution_clock::now();
                int sortType = (sortChoice == "1") ? 1 : (sortChoice == "2") ? 2 : 3;
                mergeSortResumeView(&vhead, sortType);
                auto send = high_resolution_clock::now();
                cout << "\nSorting completed in " << duration<double, milli>(send - sstart).count() << " ms.\n";
                total = getResumeViewCount(vhead);
                startIndex = 1;
            } else if (sortChoice == "4") {
                // Do nothing, just go back
            } else {
                cout << "Invalid sort option.\n";
            }
        } else if (choice == "4") {
            filteredResumeView(resumeHead);
        } else if (choice == "5") viewing = false;
        else cout << "Invalid input.\n";
    }
    freeResumeView(vhead);
}
