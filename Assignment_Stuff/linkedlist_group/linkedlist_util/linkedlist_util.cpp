#include "linkedlist_util.hpp"
#include <vector>

void insertSkill(SkillNode*& head, SkillNode*& tail, const string& skill) {
    SkillNode* newNode = new SkillNode{skill, nullptr};
    if (!head) head = tail = newNode;
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

void printSkill(const SkillNode* head) {
    const SkillNode* cur = head;
    while (cur != nullptr) {
        cout << cur->skill;
        if (cur->next != nullptr) cout << ", ";
        cur = cur->next;
    }
    cout << endl;
}

void freeSkills(SkillNode* head) {
    while (head != nullptr) {
        SkillNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

JobNode* insertJob(JobNode*& head, JobNode*& tail, int jobID, const string& title) {
    JobNode* newJob = new JobNode{jobID, title, nullptr, nullptr, nullptr};
    if (!head) head = tail = newJob;
    else {
        tail->next = newJob;
        tail = newJob;
    }
    return newJob;
}

void printJobs(const JobNode* head, int limit) {
    const JobNode* cur = head;
    int count = 0;
    while (cur != nullptr && count < limit) {
        cout << "Job ID: " << cur->jobID << " (" << cur->title << ")\n";
        cout << "Skills: ";
        printSkill(cur->skills);
        cout << "------------------\n";
        cur = cur->next;
        ++count;
    }
}

void freeJobs(JobNode* head) {
    while (head != nullptr) {
        freeSkills(head->skills);
        JobNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

ResumeNode* insertResume(ResumeNode*& head, ResumeNode*& tail, int resumeID) {
    ResumeNode* newResume = new ResumeNode{resumeID, nullptr, nullptr, nullptr};
    if (!head) head = tail = newResume;
    else {
        tail->next = newResume;
        tail = newResume;
    }
    return newResume;
}

void printResumes(const ResumeNode* head, int limit) {
    const ResumeNode* cur = head;
    int count = 0;
    while (cur != nullptr && count < limit) {
        cout << "Resume ID: " << cur->resumeID << "\n";
        cout << "Skills: ";
        printSkill(cur->skills);
        cout << "------------------\n";
        cur = cur->next;
        ++count;
    }
}

void freeResumes(ResumeNode* head) {
    while (head != nullptr) {
        freeSkills(head->skills);
        ResumeNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

string ltrim(const string& s) {
    size_t i = 0;
    while (i < s.size() && isspace((unsigned char)s[i])) ++i;
    return s.substr(i);
}

string rtrim(const string& s) {
    if (s.empty()) return s;
    size_t i = s.size() - 1;
    while (i < s.size() && isspace((unsigned char)s[i])) {
        if (i == 0) return "";
        --i;
    }
    return s.substr(0, i + 1);
}

string trim(const string& s) {
    return rtrim(ltrim(s));
}

string toLowerCopy(const string& s) {
    string out;
    out.reserve(s.size());
    for (unsigned char c : s) out.push_back((char)tolower(c));
    return out;
}

bool isValidSkill(const string& skill) {
    // Check if it's too short (less than 2 characters)
    if (skill.length() < 2) return false;
    
    // Targeted list of uppercase noise words that pass the case filter
    static const vector<string> invalidWords = {
        // Common uppercase noise words from data analysis
        "mr", "mrs", "democrat", "republican", "american", "southern", "national",
        "general", "senior", "major", "personal", "individual", "professional",
        "economic", "military", "commercial", "popular", "social", "political",
        "cultural", "natural", "physical", "medical", "legal", "financial",
        // Uppercase noise words observed in CSV
        "across", "agreement", "air", "almost", "alone", "already", "animal", 
        "audience", "black", "both", "box", "clear", "enough", "far", "fast", 
        "film", "fire", "friend", "future", "green", "happen", "hard", "head",
        "her", "high", "hit", "hotel", "image", "improve", "institution", 
        "interview", "knowledge", "language", "least", "life", "like", "low",
        "make", "mention", "message", "mouth", "offer", "office", "onto", 
        "other", "others", "owner", "push", "quickly", "record", "safe", 
        "science", "season", "seat", "second", "section", "sense", "sister",
        "situation", "soon", "space", "speak", "street", "study", "suggest",
        "tax", "their", "them", "themselves", "tough", "unit", "use", "various",
        "voice", "vote", "well", "whole", "wish", "world", "yourself"
    };
    
    string lowerSkill = toLowerCopy(skill);
    
    // Check if it's in the invalid words list
    for (const string& invalid : invalidWords) {
        if (lowerSkill == invalid) return false;
    }
    
    // Check if it's all numbers
    bool allNumbers = true;
    for (char c : lowerSkill) {
        if (!isdigit(c)) {
            allNumbers = false;
            break;
        }
    }
    if (allNumbers) return false;
    
    return true;
}

string sanitizeSkillToken(const string& s) {
    string out;
    out.reserve(s.size());
    for (char c : s) {
        if (isalnum((unsigned char)c) || c == '+' || c == '#') out.push_back((char)tolower((unsigned char)c));
        else if (isspace((unsigned char)c)) out.push_back(' ');
        else out.push_back(' ');
    }
    string collapsed;
    bool inSpace = false;
    for (char c : out) {
        if (c == ' ') {
            if (!inSpace) {
                collapsed.push_back(c);
                inSpace = true;
            }
        } else {
            collapsed.push_back(c);
            inSpace = false;
        }
    }
    return trim(collapsed);
}

void extractSkillsToList(const string& line, const string& marker, SkillNode*& head, SkillNode*& tail) {
    size_t pos = line.find(marker);
    if (pos == string::npos) return;
    size_t start = pos + marker.length();
    if (start >= line.size()) return;
    string rest = line.substr(start);
    size_t dot = rest.find('.');
    if (dot != string::npos) rest = rest.substr(0, dot);
    stringstream ss(rest);
    string token;
    while (getline(ss, token, ',')) {
        string original = trim(token);
        if (!original.empty() && original.front() == '"') original.erase(0, 1);
        if (!original.empty() && original.back() == '"') original.pop_back();
        if (original.empty()) continue;
        if (original.empty()) continue;

        bool hasUpper = false;
        for (char c : original) {
            if (isupper((unsigned char)c)) {
                hasUpper = true;
                break;
            }
        }
        if (!hasUpper) continue;
        string cleaned = sanitizeSkillToken(original);
        if (cleaned.empty() || !isValidSkill(cleaned)) continue;
        insertSkill(head, tail, cleaned); 
    }
}

void loadJobsFromCSV(JobNode*& jobList, JobNode*& jobTail, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open " << filename << endl;
        return;
    }
    string line;
    int jobCounter = 1;
    const string marker = "needed with experience in";
    while (getline(file, line)) {
        if (line.size() == 0) continue;
        size_t pos = line.find(marker);
        if (pos == string::npos) continue;
        string title = trim(line.substr(0, pos));
        if (title.empty()) title = "Unknown Job";
        if (!title.empty() && title.front() == '"') title.erase(0, 1);
        if (!title.empty() && title.back() == '"') title.pop_back();
        JobNode* jnode = insertJob(jobList, jobTail, jobCounter++, title);
        extractSkillsToList(line, marker, jnode->skills, jnode->skillTail);
    }
    file.close();
}

void loadResumeFromCSV(ResumeNode*& resumeList, ResumeNode*& resumeTail, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open " << filename << endl;
        return;
    }
    string line;
    int resumeCounter = 1;
    const string marker = "skilled in";
    while (getline(file, line)) {
        if (line.size() == 0) continue;
        size_t pos = line.find(marker);
        if (pos == string::npos) continue;
        ResumeNode* rnode = insertResume(resumeList, resumeTail, resumeCounter++);
        extractSkillsToList(line, marker, rnode->skills, rnode->skillTail);
    }
    file.close();
}
