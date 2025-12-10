#pragma once
#include "../linkedlist_util/linkedlist_util.hpp"

struct JobMatch {
    JobNode* job;
    double score;
    int matched;
    int total;
    string matchedSkills;
    JobMatch* next;
};

ResumeNode* searchResume(ResumeNode* head, const string& input);
string matchResumeJob(ResumeNode* r, JobNode* j, int& matched, int& total);
JobMatch* merge(JobMatch* a, JobMatch* b);
void splitList(JobMatch* source, JobMatch** front, JobMatch** back);
void mergeSort(JobMatch** headRef);

int countSkills(SkillNode* head);
size_t estimateMemoryUsage(JobNode* jobs, ResumeNode* resumes);
bool isNumber(const string& s);
bool skillExistsInJobs(JobNode* jobs, const string& skill);
bool skillExistsInResumes(ResumeNode* resumes, const string& skill);
