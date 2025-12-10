// Member 2 - Melvin Chen Wen Jian

#include "ArrayAlgorithms.hpp"
#include <iostream>
#include <ctime>
#include <unordered_set>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <unordered_map> 
#include <regex>

using namespace std;

// Helper to split text into lowercase words
static std::vector<std::string> tokenize(const std::string& text) {
    std::vector<std::string> words;
    std::string word;
    std::stringstream ss(text);
    while (ss >> word) {
        // remove the punctuations
        word.erase(std::remove_if(word.begin(), word.end(),
                                  [](char c) { return !isalnum(c); }), word.end());
        std::transform(word.begin(), word.end(), word.begin(), ::tolower);
        if (!word.empty()) words.push_back(word);
    }
    return words;
}

// 1. Bubble Sort
void bubbleSortJobs(Member2Array<Job>& jobs, bool sortByTitle, bool ascending) {
    for (size_t i = 0; i + 1 < jobs.size(); ++i) {
        for (size_t j = 0; j + 1 < jobs.size() - i; ++j) {
            bool condition;
            if (sortByTitle) {
                condition = ascending ? (jobs[j].title > jobs[j + 1].title)
                                      : (jobs[j].title < jobs[j + 1].title);
            } else {
                condition = ascending ? (jobs[j].id > jobs[j + 1].id)
                                      : (jobs[j].id < jobs[j + 1].id);
            }

            if (condition) {
                Job tmp = jobs[j];
                jobs[j] = jobs[j + 1];
                jobs[j + 1] = tmp;
            }
        }
    }
}

void bubbleSortResumes(Member2Array<Resume>& resumes, bool ascending) {
    for (size_t i = 0; i + 1 < resumes.size(); ++i) {
        for (size_t j = 0; j + 1 < resumes.size() - i; ++j) {
            bool condition = ascending ? (resumes[j].id > resumes[j + 1].id)
                                       : (resumes[j].id < resumes[j + 1].id);
            if (condition) {
                Resume tmp = resumes[j];
                resumes[j] = resumes[j + 1];
                resumes[j + 1] = tmp;
            }
        }
    }
}

// 2. Linear Search
int linearSearch(const Member2Array<Resume>& resumes, const string& keyword) {
    clock_t start = clock();

    for (size_t i = 0; i < resumes.size(); ++i) {
        if (resumes[i].description.find(keyword) != string::npos) {
            double elapsed = double(clock() - start) / CLOCKS_PER_SEC;
            cout << "Found match at index " << i << " in " << elapsed << " s\n";
            return static_cast<int>(i);
        }
    }

    double elapsed = double(clock() - start) / CLOCKS_PER_SEC;
    cout << "No match found (" << elapsed << " s)\n";
    return -1;
}

// 3. Rule-Based Matching
std::vector<std::pair<int, double>> ruleBasedMatch(
    const Member2Array<Job>& jobs,
    const Resume& resume
) {
    // Common stopwords to ignore
    const std::unordered_set<std::string> stopwords = {
        "a","an","and","are","as","at","be","by","for","from","has","he",
        "in","is","it","its","of","on","that","the","to","was","were","will",
        "with","this","those","these","their","your","you","i","we","our",
        "or","not","but","if","then","there","here","can","should","would",
        "could","need","needed","us","them","they","his","her","my","me",
        "mine","hers","him","she","have","had","been","being","also","just",
        "do","does","did"
    };

    // Regex patterns to capture :)
    // 1. Normal words (letters/numbers)
    // 2. Programming terms like C++, C#, .NET, Node.js
    // 3. Hyphenated or dotted words like front-end, machine-learning, data-science
    std::regex wordPattern(R"(([A-Za-z0-9]+(?:\+{1,2}|#[A-Za-z0-9]*)?|\.NET|[A-Za-z0-9]+(?:[-.][A-Za-z0-9]+)*))");

    // Tokenizer using regex
    auto tokenizeRegex = [&](const std::string& text) {
        std::unordered_set<std::string> words;
        std::sregex_iterator it(text.begin(), text.end(), wordPattern);
        std::sregex_iterator end;
        for (; it != end; ++it) {
            std::string word = it->str();
            std::transform(word.begin(), word.end(), word.begin(), ::tolower);
            if (!stopwords.count(word))
                words.insert(word); 
        }
        return words;
    };

    // Tokenize the resume once
    auto resumeWords = tokenizeRegex(resume.description);

    std::vector<std::pair<int, double>> results;

    // Compare resume with every job description
    for (size_t i = 0; i < jobs.size(); ++i) {
        auto jobWords = tokenizeRegex(jobs[i].description);

        // Count overlap between resume and job
        size_t overlap = 0;
        for (const auto& word : jobWords)
            if (resumeWords.count(word))
                ++overlap;

        if (overlap > 0) {
            double score = 100.0 * overlap / jobWords.size();
            if (score >= 1.0)
                results.emplace_back(jobs[i].id, score);
        }
    }

    // Sort matches by descending score
    std::sort(results.begin(), results.end(),
              [](const std::pair<int, double>& a, const std::pair<int, double>& b) { return a.second > b.second; });

    return results;
}

