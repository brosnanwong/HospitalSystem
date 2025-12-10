// Member1 AKA qicai's main for performance benchmark and testing

#include <iostream>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <algorithm>

#include "DataLoader.hpp"
#include "Member1Algorithms.hpp"

using Clock = std::chrono::high_resolution_clock;

int main() {
    std::cout << "Benchmark suite (Weighted Scoring | MergeSort by Job ID | BinarySearch by Job ID)\n";

    std::string job_path = "data/job_description.csv";
    std::string resume_path = "data/resume.csv";

    // Load datasets
    std::cout << "Loading jobs from: " << job_path << "\n";
    Member1Array<Job> jobs = DataLoader::loadJobs(job_path);
    std::cout << "Loading resumes from: " << resume_path << "\n";
    Member1Array<Resume> resumes = DataLoader::loadResumes(resume_path);

    if (jobs.size() == 0 || resumes.size() == 0) {
        std::cerr << "Error: jobs or resumes empty. Check file paths/format.\n";
        return 1;
    }

    // Print baseline tracked memory (in KB)
    double baseline_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    std::cout << "Tracked heap after load: " << std::fixed << std::setprecision(3)
              << baseline_kb << " KB\n\n";

    // --- Test 1: Matching (Resume ID 67) ---
    const std::size_t resumeIndexTarget = 66; // index for ID 67
    if (resumeIndexTarget >= resumes.size()) {
        std::cerr << "Error: Resume with ID 67 (index " << resumeIndexTarget << ") not found. Dataset too small.\n";
    } else {
        const Resume& r67 = resumes[resumeIndexTarget];

        // memory before matching
        double mem_before_match_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
        std::cout << "Tracked BEFORE Matching: " << std::fixed << std::setprecision(3)
                  << mem_before_match_kb << " KB\n";

        // time only the weightedScoring function
        auto t0_match = Clock::now();
        Member1Array<Member1Algorithms::MatchResult> matchResults = Member1Algorithms::weightedScoring(jobs, r67);
        auto t1_match = Clock::now();
        double match_ms = std::chrono::duration<double, std::milli>(t1_match - t0_match).count();

        double mem_after_match_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
        std::cout << "Tracked AFTER Matching: " << std::fixed << std::setprecision(3)
                  << mem_after_match_kb << " KB\n";

        std::cout << "Matching (Resume 67) Time: " << std::fixed << std::setprecision(3) << match_ms << " ms\n\n";
    }

    // --- Test 2: Sort by Job ID Desc (timing only the sort) ---
    Member1Array<Job> jobs_for_desc = jobs; // copy to preserve original
    double mem_before_sortdesc_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    std::cout << "Tracked BEFORE Sort (Desc): " << std::fixed << std::setprecision(3)
              << mem_before_sortdesc_kb << " KB\n";

    auto t0_sortdesc = Clock::now();
    Member1Algorithms::mergeSortJobsByID_Desc(jobs_for_desc);
    auto t1_sortdesc = Clock::now();
    double sortdesc_ms = std::chrono::duration<double, std::milli>(t1_sortdesc - t0_sortdesc).count();

    double mem_after_sortdesc_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    std::cout << "Tracked AFTER Sort (Desc): " << std::fixed << std::setprecision(3)
              << mem_after_sortdesc_kb << " KB\n";

    std::cout << "Sort (ID Desc) Time: " << std::fixed << std::setprecision(3) << sortdesc_ms << " ms\n\n";

    // --- Test 3: Search test for Job ID 9876 ---
    int targetID = 9876;
    Member1Array<Job> jobs_for_asc = jobs; // copy original
    double mem_before_sortasc_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    std::cout << "Tracked BEFORE Sort (Asc): " << std::fixed << std::setprecision(3)
              << mem_before_sortasc_kb << " KB\n";

    auto t0_sortasc = Clock::now();
    Member1Algorithms::mergeSortJobsByID_Asc(jobs_for_asc);
    auto t1_sortasc = Clock::now();
    double sortasc_ms = std::chrono::duration<double, std::milli>(t1_sortasc - t0_sortasc).count();

    double mem_after_sortasc_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    std::cout << "Tracked AFTER Sort (Asc): " << std::fixed << std::setprecision(3)
              << mem_after_sortasc_kb << " KB\n";

    std::cout << "Search (Sort Cost) Time: " << std::fixed << std::setprecision(3) << sortasc_ms << " ms\n";

    // binary search time (should be negligible)
    double mem_before_search_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;
    auto t0_search = Clock::now();
    int foundIndex = Member1Algorithms::binarySearchByJobID(jobs_for_asc, targetID);
    auto t1_search = Clock::now();
    double search_ms = std::chrono::duration<double, std::milli>(t1_search - t0_search).count();
    double mem_after_search_kb = static_cast<double>(Member1Array<Job>::tracked_bytes()) / 1024.0;

    std::cout << "Tracked BEFORE Search: " << std::fixed << std::setprecision(3)
              << mem_before_search_kb << " KB\n";
    std::cout << "Tracked AFTER Search: " << std::fixed << std::setprecision(3)
              << mem_after_search_kb << " KB\n";

    if (foundIndex >= 0) {
        std::cout << "Search (Binary for ID " << targetID << ") Time: " << std::fixed << std::setprecision(3)
                  << search_ms << " ms -- Found at index: " << foundIndex
                  << ", JobID: " << jobs_for_asc[foundIndex].id << "\n";
    } else {
        std::cout << "Search (Binary for ID " << targetID << ") Time: " << std::fixed << std::setprecision(3)
                  << search_ms << " ms -- Not found\n";
    }

    return 0;
}
