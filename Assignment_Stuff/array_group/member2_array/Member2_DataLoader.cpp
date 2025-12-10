// Member 2 - Melvin Chen Wen Jian

#include "Member2_DataLoader.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <vector>
#include <regex>  

using namespace std;

// Helper functions
namespace {
    static inline char safe_tolower(char c) {
        return static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }

    // Trim whitespace
    static inline string trim(const string& s) {
        const char* ws = " \t\n\r\f\v";
        size_t start = s.find_first_not_of(ws);
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(ws);
        return s.substr(start, end - start + 1);
    }

    // Basic text cleaner: remove punctuation, lowercase
    static string cleanText(const string& input) {
        string out;
        out.reserve(input.size());
        for (char ch : input) {
            unsigned char uc = static_cast<unsigned char>(ch);
            if (isalnum(uc) || isspace(uc)) out.push_back(safe_tolower(ch));
        }
        return trim(out);
    }

    // Detects if first CSV line is header
    static bool looksLikeHeader(const string& line) {
        string lower = line;
        transform(lower.begin(), lower.end(), lower.begin(), safe_tolower);
        return (lower.find("job") != string::npos && lower.find("description") != string::npos)
            || lower.find("resume") != string::npos;
    }
}

// Load Job CSV
Member2Array<Job> Member2DataLoader::loadJobs(const string& filepath) {
    ifstream file(filepath);
    Member2Array<Job> jobs;

    if (!file.is_open()) {
        cerr << "Could not open job file: " << filepath << endl;
        return jobs;
    }

    string line;
    int currentId = 1;

    // Check header
    if (getline(file, line)) {
        if (!looksLikeHeader(line)) {
            file.clear();
            file.seekg(0, ios::beg);
        }
    }

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string desc;
        getline(ss, desc);

        desc = cleanText(desc);
        if (desc.empty()) continue;

        Job job;
        job.id = currentId++;
        job.title = "Job " + to_string(job.id);
        job.description = desc;
        jobs.add(job);
    }

    file.close();
    cout << "Loaded " << jobs.size() << " job records." << endl;
    return jobs;
}

// Load Resume CSV
Member2Array<Resume> Member2DataLoader::loadResumes(const string& filepath) {
    ifstream file(filepath);
    Member2Array<Resume> resumes;

    if (!file.is_open()) {
        cerr << "Could not open resume file: " << filepath << endl;
        return resumes;
    }

    string line;
    int currentId = 1;

    if (getline(file, line)) {
        if (!looksLikeHeader(line)) {
            file.clear();
            file.seekg(0, ios::beg);
        }
    }

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string desc;
        getline(ss, desc);

        desc = cleanText(desc);
        if (desc.empty()) continue;

        Resume res;
        res.id = currentId++;
        res.description = desc;
        resumes.add(res);
    }

    file.close();
    cout << "Loaded " << resumes.size() << " resume records." << endl;
    return resumes;
}
