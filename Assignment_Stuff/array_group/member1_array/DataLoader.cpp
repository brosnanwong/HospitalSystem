// Member1 AKA qicai punya CSV parser and data cleaner

#include "DataLoader.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>

namespace { // Private helper functions

static inline char safe_tolower(char c) { return static_cast<char>(std::tolower(static_cast<unsigned char>(c))); }

static inline std::string trim(const std::string& s) {
    const char* whitespace = " \t\n\r\f\v";
    std::size_t start = s.find_first_not_of(whitespace);
    if (start == std::string::npos) return "";
    std::size_t end = s.find_last_not_of(whitespace);
    return s.substr(start, end - start + 1);
}

static Member1Array<std::string> parseCSVLineFields(const std::string& line) {
    Member1Array<std::string> fields;
    std::string cur;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i+1] == '"') {
                cur.push_back('"'); ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == ',' && !inQuotes) {
            fields.add(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    fields.add(cur);
    return fields;
}

static std::string normalizeSkill(const std::string& token_in) {
    std::string out;
    out.reserve(token_in.size());
    for (char ch : token_in) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (std::isalnum(uc) || std::isspace(uc) || ch == '+' || ch == '#' || ch == '-' || ch == '.') {
            out.push_back(safe_tolower(ch));
        }
    }
    return trim(out);
}

static bool containsSkill(const Member1Array<std::string>& skills, const std::string& skill) {
    for (std::size_t i = 0; i < skills.size(); ++i) {
        if (skills[i] == skill) return true;
    }
    return false;
}

static Member1Array<std::string> splitSkillString(std::string text) {
    Member1Array<std::string> parts;
    std::string lower = text;
    std::transform(lower.begin(), lower.end(), lower.begin(), safe_tolower);
    std::size_t pos = 0;
    while ((pos = lower.find(" and ", pos)) != std::string::npos) {
        text.replace(pos, 5, ",");
        lower.replace(pos, 5, ",");
        pos += 1;
    }
    for (char &c : text) if (c == ';') c = ',';
    
    std::stringstream ss(text);
    std::string seg;
    while (std::getline(ss, seg, ',')) {
        std::string t = trim(seg);
        if (!t.empty()) parts.add(t);
    }
    return parts;
}

static Member1Array<std::string> makeStopwords() {
    Member1Array<std::string> s;
    const char* arr[] = {
        "and","or","the","a","an","with","in","on","for","to","of","is","are","by","that","this",
        "we","our","well","try","again","hair","wait","mr","mrs","ms","dr","sir","madam","as","be",
        "it","its","from","at","have","has","had","i","you","he","she","they","them","youre","your",
        "yourself","mine","who","which","what","how","where"
    };
    for (const char* p : arr) s.add(std::string(p));
    return s;
}
static const Member1Array<std::string> STOPWORDS = makeStopwords();

static bool isStopword(const std::string& token) {
    for (std::size_t i = 0; i < STOPWORDS.size(); ++i) {
        if (STOPWORDS[i] == token) return true;
    }
    return false;
}

static inline std::size_t letter_count(const std::string& s) {
    std::size_t cnt = 0;
    for (char c : s) if (std::isalpha(static_cast<unsigned char>(c))) ++cnt;
    return cnt;
}

static Member1Array<std::string> extractSkillsFromText(const std::string& text) {
    Member1Array<std::string> skills;
    const Member1Array<std::string> markers = [](){
        Member1Array<std::string> m;
        m.add(std::string("experience in"));
        m.add(std::string("skilled in"));
        m.add(std::string("skills:"));
        m.add(std::string("requirements:"));
        m.add(std::string("experience:"));
        return m;
    }();

    std::string lower_text = text;
    std::transform(lower_text.begin(), lower_text.end(), lower_text.begin(), safe_tolower);

    for (std::size_t mi = 0; mi < markers.size(); ++mi) {
        const std::string& marker = markers[mi];
        std::size_t pos = lower_text.find(marker);
        if (pos != std::string::npos) {
            std::size_t start = pos + marker.length();
            std::size_t end_dot = lower_text.find('.', start);
            std::size_t end = (end_dot == std::string::npos) ? text.size() : end_dot;
            const std::size_t MAX_WINDOW = 120;
            if (end > start + MAX_WINDOW) end = start + MAX_WINDOW;
            if (end > text.size()) end = text.size();
            
            std::string skill_section = text.substr(start, end - start);
            Member1Array<std::string> tokens = splitSkillString(skill_section);
            
            for (std::size_t i = 0; i < tokens.size(); ++i) {
                std::string n = normalizeSkill(tokens[i]);
                if (n.empty() || n.size() < 3 || letter_count(n) < 2 || isStopword(n)) {
                    continue;
                }
                if (!containsSkill(skills, n)) skills.add(n);
            }
            return skills;
        }
    }
    return skills;
}

static bool looksLikeHeader(const std::string& line) {
    std::string lower = line;
    std::transform(lower.begin(), lower.end(), lower.begin(), safe_tolower);
    if (lower.find("job_description") != std::string::npos ||
        (lower.find("job") != std::string::npos && lower.find("description") != std::string::npos) ||
        lower.find("resume") != std::string::npos) {
        return true;
    }
    return false;
}

} // anonymous namespace

Member1Array<Job> DataLoader::loadJobs(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "DataLoader::loadJobs: Could not open file '" << filepath << "'\n";
        return Member1Array<Job>();
    }

    Member1Array<Job> jobs;
    std::string line;
    int currentId = 1;

    if (std::getline(file, line)) {
        if (!looksLikeHeader(line)) {
            file.clear();
            file.seekg(0, std::ios::beg);
        }
    }

    while (std::getline(file, line)) {
        Member1Array<std::string> fields = parseCSVLineFields(line);
        if (fields.size() == 0) continue;
        std::string description = trim(fields[0]);
        if (description.empty()) continue;

        Job newJob;
        newJob.id = currentId++;

        std::string lower_desc = description;
        std::transform(lower_desc.begin(), lower_desc.end(), lower_desc.begin(), safe_tolower);
        const std::string title_marker = " needed with experience in";
        size_t pos = lower_desc.find(title_marker);
        if (pos != std::string::npos) {
            newJob.title = trim(description.substr(0, pos));
        } else {
            newJob.title = "Unknown Title";
        }

        newJob.skills = extractSkillsFromText(description);
        jobs.add(std::move(newJob));
    }
    file.close();
    return jobs;
}

Member1Array<Resume> DataLoader::loadResumes(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "DataLoader::loadResumes: Could not open file '" << filepath << "'\n";
        return Member1Array<Resume>();
    }

    Member1Array<Resume> resumes;
    std::string line;
    int currentId = 1;

    if (std::getline(file, line)) {
        if (!looksLikeHeader(line)) {
            file.clear();
            file.seekg(0, std::ios::beg);
        }
    }

    while (std::getline(file, line)) {
        Member1Array<std::string> fields = parseCSVLineFields(line);
        if (fields.size() == 0) continue;
        std::string description = trim(fields[0]);
        if (description.empty()) continue;

        Resume newResume;
        newResume.id = currentId++;
        newResume.skills = extractSkillsFromText(description);
        resumes.add(std::move(newResume));
    }
    file.close();
    return resumes;
}