#pragma once
#include "../linkedlist_util/linkedlist_util.hpp"
#include "sorting.hpp"

void displayJobs(JobNode* head, int start, int count, int total);
void displayResumesFromView(ResumeView* head, int start, int count, int total);

void interactiveJobView(JobNode*& jobHead);
void interactiveResumeView(ResumeNode*& resumeHead);

void filteredJobView(JobNode* jobHead);
void filteredResumeView(ResumeNode* resumeHead);

bool jobHasAllSkills(JobNode* job, SkillNode* filters);
bool resumeHasAllSkills(ResumeNode* resume, SkillNode* filters);
