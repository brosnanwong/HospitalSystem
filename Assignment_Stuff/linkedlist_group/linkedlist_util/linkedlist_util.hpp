#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

// ===================== STRUCT DEFINITIONS =====================

struct SkillNode {
    string skill;
    SkillNode* next;
};

struct JobNode {
    int jobID;
    string title;
    SkillNode* skills;
    SkillNode* skillTail;
    JobNode* next;
};

struct ResumeNode {
    int resumeID;
    SkillNode* skills;
    SkillNode* skillTail;
    ResumeNode* next;
};

// ===================== LINKED LIST OPERATIONS =====================

// --- Skill List ---
void insertSkill(SkillNode*& head, SkillNode*& tail, const string& skill);
void printSkill(const SkillNode* head);
void freeSkills(SkillNode* head);

// --- Job List ---
JobNode* insertJob(JobNode*& head, JobNode*& tail, int jobID, const string& title);
void printJobs(const JobNode* head, int limit = 10);
void freeJobs(JobNode* head);

// --- Resume List ---
ResumeNode* insertResume(ResumeNode*& head, ResumeNode*& tail, int resumeID);
void printResumes(const ResumeNode* head, int limit = 10);
void freeResumes(ResumeNode* head);

// ===================== STRING HELPER FUNCTIONS =====================

string ltrim(const string& s);
string rtrim(const string& s);
string trim(const string& s);
string toLowerCopy(const string& s);
string sanitizeSkillToken(const string& s);
bool isValidSkill(const string& skill);

// ===================== PARSING & DATA EXTRACTION =====================

void extractSkillsToList(const string& line, const string& marker,
                         SkillNode*& head, SkillNode*& tail);

void loadJobsFromCSV(JobNode*& jobList, JobNode*& jobTail, const string& filename);
void loadResumeFromCSV(ResumeNode*& resumeList, ResumeNode*& resumeTail, const string& filename);
