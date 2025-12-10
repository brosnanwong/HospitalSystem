// The header file that defines the algorithms (weightedScoring, mergeSort, binarySearch).

#ifndef MEMBER1_ALGORITHMS_HPP
#define MEMBER1_ALGORITHMS_HPP

#include "Models.hpp"
#include "Member1Array.hpp"
#include <cstddef>

/**
 * Member1Algorithms
 *
 * - Keep weightedScoring (score = simple count of matching normalized skills)
 * - Merge sort for MatchResult (already present in previous files) is kept elsewhere.
 * - New: mergeSortJobsByID_Asc / Desc (use Job.id as key), using arr.data() and a heap buffer.
 * - New: binarySearchByJobID (works on ascending-sorted jobs).
 */
class Member1Algorithms {
public:
    struct MatchResult {
        Job job;
        int score;
    };

    // Weighted scoring: compute a MatchResult for every job given a resume.
    static Member1Array<MatchResult> weightedScoring(const Member1Array<Job>& jobs, const Resume& res);

    // Merge sort for MatchResult (descending by score) -- keep if needed elsewhere
    static void mergeSort(Member1Array<MatchResult>& arr);

    // Binary search on MatchResult (descending by score) to find leftmost index with score == target
    static int binarySearch(const Member1Array<MatchResult>& arr, int targetScore);

    // --- New: Job-level sorting (by Job.id) ---
    static void mergeSortJobsByID_Asc(Member1Array<Job>& jobs);
    static void mergeSortJobsByID_Desc(Member1Array<Job>& jobs);

    // Binary search by Job ID on ascending-sorted jobs (returns index or -1)
    static int binarySearchByJobID(const Member1Array<Job>& sortedJobs, int targetID);

private:
    // existing helper for MatchResult mergesort
    static void mergeSortRange(MatchResult* data, MatchResult* buffer, int left, int right);

    // new helper for Job mergesort; 'asc' controls ascending/descending
    static void mergeSortJobsRange(Job* data, Job* buffer, int left, int right, bool asc);
};

#endif // MEMBER1_ALGORITHMS_HPP
