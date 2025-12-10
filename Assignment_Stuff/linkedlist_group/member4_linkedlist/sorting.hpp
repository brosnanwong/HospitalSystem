#pragma once
#include "../linkedlist_util/linkedlist_util.hpp"

void splitJobList(JobNode* source, JobNode** front, JobNode** back);
JobNode* mergeByID(JobNode* a, JobNode* b);
JobNode* mergeBySkillCount(JobNode* a, JobNode* b);
void mergeSortJobs(JobNode** headRef, int type);
int getJobCount(JobNode* head);

struct ResumeView {
    ResumeNode* res;
    ResumeView* next;
};

ResumeView* makeResumeViewFromList(ResumeNode* head);
int getResumeViewCount(ResumeView* head);
void freeResumeView(ResumeView* head);
ResumeView* mergeResumeByID(ResumeView* a, ResumeView* b);
ResumeView* mergeResumeBySkillCount(ResumeView* a, ResumeView* b);
void splitResumeView(ResumeView* source, ResumeView** front, ResumeView** back);
void mergeSortResumeView(ResumeView** headRef, int type);
