//Member1 AKA qicai's implementation file for the weighted scoring + merge sorting + binary search algorithms

#include "Member1Algorithms.hpp"
#include <utility>
#include <iostream>

// Definition for MemoryTracker global counter (exactly one definition in project)
std::atomic<std::size_t> MemoryTracker::g_bytes{0};

using MR = Member1Algorithms::MatchResult;

// ----------------------------- weightedScoring -----------------------------
Member1Array<Member1Algorithms::MatchResult> Member1Algorithms::weightedScoring(
    const Member1Array<Job>& jobs, const Resume& res) {

    Member1Array<MatchResult> results;
    results.reserve(jobs.size());

    for (std::size_t ji = 0; ji < jobs.size(); ++ji) {
        const Job& job = jobs[ji];
        int count = 0;

        for (std::size_t js = 0; js < job.skills.size(); ++js) {
            for (std::size_t rs = 0; rs < res.skills.size(); ++rs) {
                if (job.skills[js] == res.skills[rs]) {
                    ++count;
                    break; // count each job skill at most once
                }
            }
        }

        MatchResult mr;
        mr.job = job;   // deep copy as required by assignment
        mr.score = count;
        results.add(std::move(mr));
    }
    return results;
}

// ----------------------------- MatchResult mergesort (descending by score) -----------------------------
void Member1Algorithms::mergeSortRange(MatchResult* data, MatchResult* buffer, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;

    mergeSortRange(data, buffer, left, mid);
    mergeSortRange(data, buffer, mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        if (data[i].score >= data[j].score) {
            buffer[k++] = data[i++];
        } else {
            buffer[k++] = data[j++];
        }
    }
    while (i <= mid) buffer[k++] = data[i++];
    while (j <= right) buffer[k++] = data[j++];

    for (int idx = left; idx <= right; ++idx) data[idx] = buffer[idx];
}

void Member1Algorithms::mergeSort(Member1Array<MatchResult>& arr) {
    std::size_t n = arr.size();
    if (n <= 1) return;

    // track the temporary buffer allocation
    MemoryTracker::add_bytes(sizeof(MatchResult) * n);
    MatchResult* buffer = new MatchResult[n];

    mergeSortRange(arr.data(), buffer, 0, static_cast<int>(n) - 1);

    MemoryTracker::remove_bytes(sizeof(MatchResult) * n);
    delete[] buffer;
}

int Member1Algorithms::binarySearch(const Member1Array<MatchResult>& arr, int targetScore) {
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    int found = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int s = arr[mid].score;
        if (s == targetScore) {
            found = mid;
            high = mid - 1; // search left side for leftmost
        } else if (s < targetScore) {
            high = mid - 1; // descending sorted: larger scores are left
        } else {
            low = mid + 1;
        }
    }
    return found;
}

// ----------------------------- Job mergesort helpers -----------------------------
void Member1Algorithms::mergeSortJobsRange(Job* data, Job* buffer, int left, int right, bool asc) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;

    mergeSortJobsRange(data, buffer, left, mid, asc);
    mergeSortJobsRange(data, buffer, mid + 1, right, asc);

    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        bool takeLeft;
        if (asc) {
            takeLeft = (data[i].id <= data[j].id);
        } else {
            takeLeft = (data[i].id >= data[j].id);
        }
        if (takeLeft) buffer[k++] = data[i++];
        else buffer[k++] = data[j++];
    }
    while (i <= mid) buffer[k++] = data[i++];
    while (j <= right) buffer[k++] = data[j++];

    for (int idx = left; idx <= right; ++idx) data[idx] = buffer[idx];
}

void Member1Algorithms::mergeSortJobsByID_Asc(Member1Array<Job>& jobs) {
    std::size_t n = jobs.size();
    if (n <= 1) return;
    MemoryTracker::add_bytes(sizeof(Job) * n);
    Job* buffer = new Job[n];
    mergeSortJobsRange(jobs.data(), buffer, 0, static_cast<int>(n) - 1, true);
    MemoryTracker::remove_bytes(sizeof(Job) * n);
    delete[] buffer;
}

void Member1Algorithms::mergeSortJobsByID_Desc(Member1Array<Job>& jobs) {
    std::size_t n = jobs.size();
    if (n <= 1) return;
    MemoryTracker::add_bytes(sizeof(Job) * n);
    Job* buffer = new Job[n];
    mergeSortJobsRange(jobs.data(), buffer, 0, static_cast<int>(n) - 1, false);
    MemoryTracker::remove_bytes(sizeof(Job) * n);
    delete[] buffer;
}

// ----------------------------- Binary search by Job ID (ascending) -----------------------------
int Member1Algorithms::binarySearchByJobID(const Member1Array<Job>& sortedJobs, int targetID) {
    int low = 0;
    int high = static_cast<int>(sortedJobs.size()) - 1;
    int found = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int id = sortedJobs[mid].id;
        if (id == targetID) {
            found = mid;
            high = mid - 1; // find leftmost occurrence
        } else if (id < targetID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return found;
}
