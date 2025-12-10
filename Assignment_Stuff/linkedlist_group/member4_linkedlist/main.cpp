#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <fstream>
#include "../linkedlist_util/linkedlist_util.hpp"
#include "matching.hpp"
#include "sorting.hpp"
#include "display.hpp"
using namespace std;
using namespace std::chrono;

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#endif

size_t getCurrentMemoryUsage() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize;
    }
    return 0;
#else
    std::ifstream statusFile("/proc/self/status");
    std::string line;
    while (getline(statusFile, line)) {
        if (line.substr(0, 6) == "VmRSS:") {
            std::istringstream iss(line);
            std::string label, value, unit;
            iss >> label >> value >> unit;
            return stoul(value) * 1024;
        }
    }
    return 0;
#endif
}
int main() {
    JobNode* jobHead = nullptr; JobNode* jobTail = nullptr;
    ResumeNode* resumeHead = nullptr; ResumeNode* resumeTail = nullptr;

    cout << "\n==============================\n";
    cout << "   Loading Data From CSVs...\n";
    cout << "==============================\n";

    auto loadStart = high_resolution_clock::now();
    loadJobsFromCSV(jobHead, jobTail, "../../data/job_description.csv");
    loadResumeFromCSV(resumeHead, resumeTail, "../../data/resume.csv");
    auto loadEnd = high_resolution_clock::now();

    double loadTime = duration<double, milli>(loadEnd - loadStart).count();
    size_t loadMem = estimateMemoryUsage(jobHead, resumeHead);

    cout << fixed << setprecision(2);
    cout << "\n Data loaded successfully!";
    cout << "\n  Load time: " << loadTime << " ms";
    cout << "\n Estimated memory usage: " << loadMem / (1024.0 * 1024.0) << " MB\n";

    bool running = true;
    while (running) {
        cout << "\n==============================\n";
        cout << " JOB & RESUME MANAGEMENT SYSTEM\n";
        cout << "==============================\n";
        cout << "1. Match Resume to Jobs\n";
        cout << "2. View All Jobs\n";
        cout << "3. View All Resumes\n";
        cout << "4. Exit\n";
        cout << "Select an option: ";
        string choice; getline(cin, choice);

        if (choice == "1") {
            cout << "\nEnter Resume ID: ";
            string input; getline(cin, input);
            ResumeNode* r = searchResume(resumeHead, input);
            if (!r) {
                cout << "No resume found with ID: " << input << "\n";
                continue;
            }
            cout << "\n--------------------------------\n";
            cout << "           RESUME DETAILS\n";
            cout << "--------------------------------\n";
            cout << "Resume ID     : " << r->resumeID << "\n";
            cout << "Skill Count   : " << countSkills(r->skills) << "\n";
            cout << "Skills        : ";
            printSkill(r->skills);
            cout << "--------------------------------\n";
            cout << "Proceed with matching? (y/n): ";
            string confirm; getline(cin, confirm);
            if (toLowerCopy(confirm) != "y") {
                cout << "Returning to main menu...\n";
                continue;
            }
            auto start = high_resolution_clock::now();
            size_t memBefore = getCurrentMemoryUsage();
            JobMatch* head = nullptr; JobMatch* tail = nullptr;
            for (JobNode* j = jobHead; j; j = j->next) {
                int matched, total;
                string matchedSkills = matchResumeJob(r, j, matched, total);
                if (matched == 0) continue;
                double score = 1.0;
                JobMatch* nm = new JobMatch{ j, score, matched, total, matchedSkills, nullptr };
                if (!head) head = tail = nm;
                else { tail->next = nm; tail = nm; }
            }
            mergeSort(&head);
            auto end = high_resolution_clock::now();
            double timeTaken = duration<double, milli>(end - start).count();
            size_t memAfter = getCurrentMemoryUsage();
            long long memoryDelta = (long long)memAfter - (long long)memBefore;
            cout << fixed << setprecision(2);
            cout << "\n[Time: " << timeTaken << "ms | Memory: " << memoryDelta/1024.0 << "KB]\n";

            if (!head) {
                cout << "\nNo matching jobs found.\n";
                while (head) {
                    JobMatch* tmp = head;
                    head = head->next;
                    delete tmp;
                }
                continue;
            }
            const int pageSize = 10;
            int pageIndex = 0;
            int totalCount = 0;
            for (JobMatch* m = head; m; m = m->next) totalCount++;
            bool paging = true;
            while (paging) {
                JobMatch* cur = head;
                for (int i = 0; i < pageIndex * pageSize && cur; i++) cur = cur->next;
                if (!cur) {
                    cout << "\nNo more job results.\n";
                    break;
                }
                auto pstart = high_resolution_clock::now();
                int shown = 0;
                int startNum = pageIndex * pageSize + 1;
                cout << "\nTop 50 Matching Jobs:\n";
                cout << "--------------------------------\n";
                JobMatch* temp = cur;
                while (temp && shown < pageSize) {
                    cout << setw(2) << startNum + shown << ". Job ID: " << temp->job->jobID
                         << " (" << temp->job->title << ")\n";
                    cout << "   Matched Skills: " << temp->matchedSkills << "\n";
                    cout << "   Total Skills Matched: " << temp->matched << " / " << temp->total << "\n";
                    cout << "--------------------------------\n";
                    shown++;
                    temp = temp->next;
                }
                auto pend = high_resolution_clock::now();
                double ptime = duration<double, milli>(pend - pstart).count();
                size_t pmem = estimateMemoryUsage(jobHead, resumeHead);
                cout << fixed << setprecision(2);
                cout << "Time taken to display: " << ptime << " ms\n";
                cout << "Estimated memory usage: " << pmem / (1024.0 * 1024.0) << " MB\n";
                cout << "\n1. Next 50\n2. Previous 50\n3. Exit to main menu\nChoose option: ";
                string nav; getline(cin, nav);
                if (nav == "1") {
                    JobMatch* test = cur;
                    for (int i = 0; i < pageSize && test; i++) test = test->next;
                    if (test) pageIndex++;
                    else cout << "No next 50 jobs.\n";
                } else if (nav == "2") {
                    if (pageIndex > 0) pageIndex--;
                    else cout << "No previous 50 jobs.\n";
                } else if (nav == "3") {
                    paging = false;
                } else {
                    cout << "Invalid input.\n";
                }
            }
            while (head) {
                JobMatch* tmp = head;
                head = head->next;
                delete tmp;
            }
        } else if (choice == "2") {
            interactiveJobView(jobHead);
        } else if (choice == "3") {
            interactiveResumeView(resumeHead);
        } else if (choice == "4") {
            running = false;
        } else {
            cout << "Invalid input.\n";
        }
    }
    freeJobs(jobHead);
    freeResumes(resumeHead);
    return 0;
}
