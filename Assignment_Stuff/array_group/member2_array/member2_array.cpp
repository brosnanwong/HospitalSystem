// Member 2 - Melvin Chen Wen Jian - Basically the main

#include "Member2_DataLoader.hpp"
#include "ArrayAlgorithms.hpp"
#include <iostream>
#include <string>
#include <chrono>
#include <iomanip> 
#include <windows.h>
#include <psapi.h>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
#include <sstream>

using namespace std;

size_t getMemoryUsageKB() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024; // Convert bytes → KB
    }
    return 0;
}

int main() {
    // Measure the memory + time for job loading
    size_t memBeforeJobs = getMemoryUsageKB();
    auto startJobs = chrono::high_resolution_clock::now();
    Member2Array<Job> jobs = Member2DataLoader::loadJobs(
        "../../data/job_description.csv"
    );
    auto endJobs = chrono::high_resolution_clock::now();
    size_t memAfterJobs = getMemoryUsageKB();
    chrono::duration<double> elapsedJobs = endJobs - startJobs;

    cout << "Job data loaded in " << fixed << setprecision(2)
        << elapsedJobs.count() << "s\n";
    cout << "Memory used: " << fixed << setprecision(2)
        << (memAfterJobs - memBeforeJobs) / 1024.0 << " MB\n\n";

    // Measure the memory + time for resume loading
    size_t memBeforeRes = getMemoryUsageKB();
    auto startRes = chrono::high_resolution_clock::now();
    Member2Array<Resume> resumes = Member2DataLoader::loadResumes(
        "../../data/resume.csv"
    );
    auto endRes = chrono::high_resolution_clock::now();
    size_t memAfterRes = getMemoryUsageKB();
    chrono::duration<double> elapsedRes = endRes - startRes;

    cout << "Resume data loaded in " << fixed << setprecision(2)
        << elapsedRes.count() << "s\n";
    cout << "Memory used: " << fixed << setprecision(2)
        << (memAfterRes - memBeforeRes) / 1024.0 << " MB\n\n";

    int choice;
    bool running = true;

    // Menu UI it looks good
    while (running) {
        cout << "\n===== MENU =====\n";
        cout << "1. View Job Records\n";
        cout << "2. Search Datasets by Keyword (Linear Search)\n";
        cout << "3. Sort Dataset (Bubble Sort)\n";
        cout << "4. Match Resumes to Jobs (Rule-Based)\n";
        cout << "5. Exit\n";
        cout << "Select: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            // View Job Records
            size_t total = jobs.size();
            size_t page = 0;
            const size_t perPage = 50;
            bool viewing = true;

            while (viewing) {
                size_t startIdx = page * perPage;
                size_t endIdx = min(startIdx + perPage, total);

                cout << "\nDisplaying Job Records " << (startIdx + 1)
                    << " to " << endIdx << " of " << total << ":\n";
                cout << "----------------------------------------\n";

                for (size_t i = startIdx; i < endIdx; ++i) {
                    stringstream ss(jobs[i].title);
                    string w1, w2;
                    ss >> w1 >> w2;
                    string shortTitle = w1 + (w2.empty() ? "" : " " + w2);
                    cout << setw(4) << jobs[i].id << ". [" << shortTitle << "] - "
                        << jobs[i].description.substr(0, 80) << "...\n";
                }

                cout << "----------------------------------------\n";
                cout << "[N] Next Page  [P] Previous Page  [B] Back to Menu\n";
                cout << "Select: ";
                char nav;
                cin >> nav;
                nav = toupper(nav);

                if (nav == 'N') {
                    if ((page + 1) * perPage >= total)
                        cout << "No more pages.\n";
                    else
                        ++page;
                } else if (nav == 'P') {
                    if (page == 0)
                        cout << "Already at the first page.\n";
                    else
                        --page;
                } else if (nav == 'B') {
                    viewing = false;
                } else {
                    cout << "Invalid input. Use N, P, or B.\n";
                }
            }
        // Linear Search
        } else if (choice == 2) {
            int datasetChoice;
            cout << "\nSearch in:\n";
            cout << "1. Resume Dataset\n";
            cout << "2. Job Description Dataset\n";
            cout << "Select: ";
            cin >> datasetChoice;
            cin.ignore();

            string keyword;
            cout << "Enter keyword: ";
            getline(cin, keyword);

            // Convert keyword to lowercase
            transform(keyword.begin(), keyword.end(), keyword.begin(), ::tolower);

            size_t memBefore = getMemoryUsageKB();
            auto start = chrono::high_resolution_clock::now();

            vector<pair<int, string>> matches; // id + snippet

            if (datasetChoice == 1) {
                // Search in resumes
                for (size_t i = 0; i < resumes.size(); ++i) {
                    string desc = resumes[i].description;
                    transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
                    if (desc.find(keyword) != string::npos)
                        matches.emplace_back(resumes[i].id, resumes[i].description);
                }
            } else if (datasetChoice == 2) {
                // Search in jobs
                for (size_t i = 0; i < jobs.size(); ++i) {
                    string desc = jobs[i].description;
                    transform(desc.begin(), desc.end(), desc.begin(), ::tolower);
                    if (desc.find(keyword) != string::npos)
                        matches.emplace_back(jobs[i].id, jobs[i].description);
                }
            } else {
                cout << "Invalid choice.\n";
                continue;
            }

            auto end = chrono::high_resolution_clock::now();
            size_t memAfter = getMemoryUsageKB();
            chrono::duration<double> elapsed = end - start;

            cout << "\nSearch completed in " << fixed << setprecision(2)
                << elapsed.count() << "s.\n";
            cout << "Memory used: " << fixed << setprecision(2)
                << (memAfter - memBefore) / 1024.0 << " MB\n";
            cout << "Total matches found: " << matches.size() << "\n";

            if (matches.empty()) {
                cout << "No matching records found.\n";
                continue;
            }

            // Pagination for Search Results
            size_t total = matches.size();
            size_t page = 0;
            const size_t perPage = 50;
            bool viewing = true;

            while (viewing) {
                size_t startIdx = page * perPage;
                size_t endIdx = min(startIdx + perPage, total);

                cout << "\nSearch Results (Page " << (page + 1)
                    << " of " << ((total + perPage - 1) / perPage) << "):\n";
                cout << "----------------------------------------\n";

                for (size_t i = startIdx; i < endIdx; ++i) {
                    cout << setw(3) << (i + 1) << ". ID " << matches[i].first
                        << " - " << matches[i].second.substr(0, 100) << "...\n";
                }

                cout << "----------------------------------------\n";
                cout << "[N] Next Page  [P] Previous Page  [B] Back to Menu\n";
                cout << "Select: ";
                char nav;
                cin >> nav;
                nav = toupper(nav);

                if (nav == 'N') {
                    if ((page + 1) * perPage >= total)
                        cout << "No more pages.\n";
                    else
                        ++page;
                } else if (nav == 'P') {
                    if (page == 0)
                        cout << "Already at the first page.\n";
                    else
                        --page;
                } else if (nav == 'B') {
                    viewing = false;
                } else {
                    cout << "Invalid input. Use N, P, or B.\n";
                }
            }
        // BUBBLE SORT
        } else if (choice == 3) {
            int datasetChoice;
            cout << "\nSort which dataset?\n";
            cout << "1. Jobs\n";
            cout << "2. Resumes\n";
            cout << "Select: ";
            cin >> datasetChoice;

            char orderChoice;
            cout << "\nSort order (A = Ascending, D = Descending): ";
            cin >> orderChoice;
            orderChoice = toupper(orderChoice);
            bool ascending = (orderChoice == 'A');

            size_t memBefore = getMemoryUsageKB();
            auto start = chrono::high_resolution_clock::now();

            // Bubble Sort Alphabetically
            if (datasetChoice == 1) {
                for (size_t i = 0; i + 1 < jobs.size(); ++i) {
                    for (size_t j = 0; j + 1 < jobs.size() - i; ++j) {
                        bool condition = ascending
                            ? (jobs[j].title > jobs[j + 1].title)
                            : (jobs[j].title < jobs[j + 1].title);
                        if (condition) {
                            Job tmp = jobs[j];
                            jobs[j] = jobs[j + 1];
                            jobs[j + 1] = tmp;
                        }
                    }
                }
            } 
            else if (datasetChoice == 2) {
                for (size_t i = 0; i + 1 < resumes.size(); ++i) {
                    for (size_t j = 0; j + 1 < resumes.size() - i; ++j) {
                        bool condition = ascending
                            ? (resumes[j].description > resumes[j + 1].description)
                            : (resumes[j].description < resumes[j + 1].description);
                        if (condition) {
                            Resume tmp = resumes[j];
                            resumes[j] = resumes[j + 1];
                            resumes[j + 1] = tmp;
                        }
                    }
                }
            } 
            else {
                cout << "Invalid dataset choice.\n";
                continue;
            }

            auto end = chrono::high_resolution_clock::now();
            size_t memAfter = getMemoryUsageKB();
            chrono::duration<double> elapsed = end - start;

            cout << "\nSorting completed in " << fixed << setprecision(2)
                << elapsed.count() << "s.\n";
            cout << "Memory used: " << fixed << setprecision(2)
                << (memAfter - memBefore) / 1024.0 << " MB\n";

            // Paginated for Sort Results
            size_t total = (datasetChoice == 1 ? jobs.size() : resumes.size());
            size_t page = 0;
            const size_t perPage = 50;
            bool viewing = true;

            while (viewing) {
                size_t startIdx = page * perPage;
                size_t endIdx = min(startIdx + perPage, total);

                cout << "\nDisplaying records " << (startIdx + 1)
                    << " to " << endIdx << " of " << total << ":\n";
                cout << "----------------------------------------\n";

                for (size_t i = startIdx; i < endIdx; ++i) {
                    if (datasetChoice == 1) {
                        // Show first 2 words of title
                        stringstream ss(jobs[i].title);
                        string word1, word2;
                        ss >> word1 >> word2;
                        string shortTitle = word1 + (word2.empty() ? "" : " " + word2);

                        cout << setw(3) << (i + 1)
                            << ". [" << shortTitle << "] - "
                            << jobs[i].description.substr(0, 80) << "...\n";
                    } else {
                        cout << setw(3) << (i + 1)
                            << ". Resume ID " << resumes[i].id
                            << " - " << resumes[i].description.substr(0, 80) << "...\n";
                    }
                }

                cout << "----------------------------------------\n";
                cout << "[N] Next Page  [P] Previous Page  [B] Back to Menu\n";
                cout << "Select: ";
                char nav;
                cin >> nav;
                nav = toupper(nav);

                if (nav == 'N') {
                    if ((page + 1) * perPage >= total)
                        cout << "No more pages.\n";
                    else
                        ++page;
                } else if (nav == 'P') {
                    if (page == 0)
                        cout << "Already at the first page.\n";
                    else
                        --page;
                } else if (nav == 'B') {
                    viewing = false;
                } else {
                    cout << "Invalid input. Use N, P, or B.\n";
                }
            }
        // RULE BASED MATCHING
        } else if (choice == 4) {
            int resumeId;
            cout << "Enter Resume ID to match: ";
            cin >> resumeId;

            if (resumeId <= 0 || resumeId > resumes.size()) {
                cout << "Invalid Resume ID.\n";
                continue;
            }

            const Resume& selectedResume = resumes[resumeId - 1];
            cout << "\n[INFO] Matching Resume ID " << selectedResume.id
                << " against all job descriptions...\n";

            // Preprocessing helpers
            auto tokenizeClean = [&](const string& text) {
                vector<string> words;
                string word;
                stringstream ss(text);
                while (ss >> word) {
                word.erase(remove_if(word.begin(), word.end(),
                    [](char c){ return !isalnum(c); }), word.end());
                transform(word.begin(), word.end(), word.begin(), ::tolower);
                if (!word.empty())
                    words.push_back(word);
                } 
                return words;
            };

            // Run matching
            size_t memBefore = getMemoryUsageKB();
            auto start = chrono::high_resolution_clock::now();

            auto matches = ruleBasedMatch(jobs, selectedResume);

            auto end = chrono::high_resolution_clock::now();
            size_t memAfter = getMemoryUsageKB();
            chrono::duration<double> elapsed = end - start;
            double memUsedMB = (memAfter - memBefore) / 1024.0;

            cout << "\nMatching completed in " << fixed << setprecision(2)
                << elapsed.count() << "s.\n";
            cout << "Memory used: " << fixed << setprecision(2)
                << memUsedMB << " MB\n";

            if (matches.empty()) {
                cout << "No matching jobs found.\n";
                continue;
            }

            // Pagination Loop
            size_t total = matches.size();
            size_t page = 0;
            const size_t perPage = 20;
            bool viewing = true;

            while (viewing) {
                size_t startIdx = page * perPage;
                size_t endIdx = min(startIdx + perPage, total);

                cout << "\nTop Matching Jobs (Page " << (page + 1)
                    << " of " << ((total + perPage - 1) / perPage) << "):\n";
                cout << "----------------------------------------\n";

                for (size_t i = startIdx; i < endIdx; ++i) {
                    int jobId = matches[i].first;
                    double score = matches[i].second;
                    const Job& job = jobs[jobId - 1];

                    unordered_set<string> jobWords, resumeWords;

                    if (job.skills.size() > 0) {
                        for (size_t k = 0; k < job.skills.size(); ++k)
                            jobWords.insert(job.skills[k]);
                    } else {
                        for (const auto& w : tokenizeClean(job.description))
                            jobWords.insert(w);
                    }

                    if (selectedResume.skills.size() > 0) {
                        for (size_t k = 0; k < selectedResume.skills.size(); ++k)
                            resumeWords.insert(selectedResume.skills[k]);
                    } else {
                        for (const auto& w : tokenizeClean(selectedResume.description))
                            resumeWords.insert(w);
                    }

                    // Collect matched skills only
                    vector<string> matchedSkills;
                    for (const auto& w : jobWords)
                        if (resumeWords.count(w))
                            matchedSkills.push_back(w);

                    cout << setw(3) << (i + 1) << ". Job " << setw(5) << jobId
                        << " - " << fixed << setprecision(2)
                        << score << "% match\n";

                    // Show first two words of job title
                    stringstream ss(job.title);
                    string w1, w2; ss >> w1 >> w2;
                    cout << "    [" << w1 << (w2.empty() ? "" : " " + w2) << "]\n";

                    // Show matched keywords
                    cout << "    Skills Matched: ";
                    if (matchedSkills.empty()) cout << "(none)";
                    else {
                        for (size_t k = 0; k < min<size_t>(matchedSkills.size(), 3); ++k) {
                            if (k) cout << ", ";
                            cout << matchedSkills[k];
                        }
                        if (matchedSkills.size() > 3) cout << "...";
                    }
                    cout << "\n\n";
                }

                cout << "----------------------------------------\n";
                cout << "[N] Next Page  [P] Previous Page  [B] Back to Menu\n";
                cout << "Select: ";
                char nav;
                cin >> nav;
                nav = toupper(nav);

                if (nav == 'N') {
                    if ((page + 1) * perPage >= total)
                        cout << "No more pages.\n";
                    else
                        ++page;
                } else if (nav == 'P') {
                    if (page == 0)
                        cout << "Already at the first page.\n";
                    else
                        --page;
                } else if (nav == 'B') {
                    viewing = false;
                } else {
                    cout << "Invalid input. Use N, P, or B.\n";
                }
            }
        } else if (choice == 5) {
            cout << "Exiting program...\n";
            running = false;
        }
    }
    return 0;
}