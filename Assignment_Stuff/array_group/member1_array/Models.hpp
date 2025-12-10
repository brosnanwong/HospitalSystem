// the core data structures which are Job and Resume

#ifndef MODELS_HPP
#define MODELS_HPP

#include <string>
#include "Member1Array.hpp"

/**
 * @brief Represents a job posting with an ID, title, and a list of skills.
 */
struct Job {
    int id;
    std::string title;
    Member1Array<std::string> skills;
};

/**
 * @brief Represents a resume with an ID and a list of skills.
 */
struct Resume {
    int id;
    Member1Array<std::string> skills;
};

#endif // MODELS_HPP