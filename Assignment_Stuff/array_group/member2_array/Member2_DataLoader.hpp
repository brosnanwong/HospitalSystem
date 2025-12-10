// Member 2 - Melvin Chen Wen Jian

#ifndef MEMBER2_DATALOADER_HPP
#define MEMBER2_DATALOADER_HPP

#include <string>
#include <vector>
#include "Member2_Array.hpp"
#include "Member2_Models.hpp"


// Utility class for loading Job and Resume data from CSV files.

class Member2DataLoader {
public:
    static Member2Array<Job> loadJobs(const std::string& filepath);
    static Member2Array<Resume> loadResumes(const std::string& filepath);
};

#endif // MEMBER2_DATALOADER_HPP
