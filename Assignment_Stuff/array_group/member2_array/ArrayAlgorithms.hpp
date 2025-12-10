// Member 2 - Melvin Chen Wen Jian

#ifndef ARRAY_ALGORITHMS_HPP
#define ARRAY_ALGORITHMS_HPP

#include <string>
#include <vector>
#include "Member2_Array.hpp"
#include "Member2_DataLoader.hpp"

// Data structure for matching results
struct MatchResult {
    int jobId;
    std::string jobTitle;
    std::vector<std::pair<int, double>> resumeMatches; // {resumeId, score%}

    MatchResult() = default;
    MatchResult(int id, const std::string& title,
                const std::vector<std::pair<int,double>>& matches)
        : jobId(id), jobTitle(title), resumeMatches(matches) {}
};

// Algorithm declarations

// Sorting
void bubbleSortJobs(Member2Array<Job>& jobs, bool sortByTitle, bool ascending);
void bubbleSortResumes(Member2Array<Resume>& resumes, bool ascending);

// Searching
int linearSearch(const Member2Array<Resume>& resumes, const std::string& keyword);

// Rule-Based Matching
std::vector<std::pair<int, double>> ruleBasedMatch(
    const Member2Array<Job>& jobs,
    const Resume& resume
);

#endif // ARRAY_ALGORITHMS_HPP
