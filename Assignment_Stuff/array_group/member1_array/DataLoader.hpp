// header file that define DataLoader.cpp

#ifndef DATA_LOADER_HPP
#define DATA_LOADER_HPP

#include <string>
#include "Models.hpp"

/**
 * @brief Utility class for loading Job and Resume records from CSV files.
 */
class DataLoader {
public:
    /**
     * @brief Load job postings from a CSV file.
     */
    static Member1Array<Job> loadJobs(const std::string& filepath);

    /**
     * @brief Load resumes from a CSV file.
     */
    static Member1Array<Resume> loadResumes(const std::string& filepath);
};

#endif // DATA_LOADER_HPP