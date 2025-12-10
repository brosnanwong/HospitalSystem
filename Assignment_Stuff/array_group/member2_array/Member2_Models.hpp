// Member 2 - Melvin Chen Wen Jian

#ifndef MEMBER2_MODELS_HPP
#define MEMBER2_MODELS_HPP

#include <string>
#include "Member2_Array.hpp"

// a single job listing.
struct Job {
    int id;
    std::string title;
    std::string description;
    Member2Array<std::string> skills;
};

// a single resume.
struct Resume {
    int id;
    std::string description;
    Member2Array<std::string> skills; 
};

#endif // MEMBER2_MODELS_HPP
