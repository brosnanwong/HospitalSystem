#include "sorting.hpp"
#include "matching.hpp"

void splitJobList(JobNode* source, JobNode** front, JobNode** back) {
    if (!source || !source->next) { *front = source; *back = nullptr; return; }
    JobNode* slow = source;
    JobNode* fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) { slow = slow->next; fast = fast->next; }
    }
    *front = source;
    *back = slow->next;
    slow->next = nullptr;
}

JobNode* mergeByID(JobNode* a, JobNode* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->jobID < b->jobID) { a->next = mergeByID(a->next, b); return a; }
    else { b->next = mergeByID(a, b->next); return b; }
}
JobNode* mergeByIDDesc(JobNode* a, JobNode* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->jobID > b->jobID) { a->next = mergeByIDDesc(a->next, b); return a; }
    else { b->next = mergeByIDDesc(a, b->next); return b; }
}
JobNode* mergeBySkillCount(JobNode* a, JobNode* b) {
    if (!a) return b;
    if (!b) return a;
    int sa = countSkills(a->skills);
    int sb = countSkills(b->skills);
    if (sa < sb) { 
        a->next = mergeBySkillCount(a->next, b); 
        return a; 
    } else if (sa > sb) { 
        b->next = mergeBySkillCount(a, b->next); 
        return b; 
    } else {
        // Same skill count, use Job ID as tiebreaker
        if (a->jobID < b->jobID) {
            a->next = mergeBySkillCount(a->next, b);
            return a;
        } else {
            b->next = mergeBySkillCount(a, b->next);
            return b;
        }
    }
}

void mergeSortJobs(JobNode** headRef, int type) {
    JobNode* head = *headRef;
    if (!head || !head->next) return;
    JobNode* a; JobNode* b;
    splitJobList(head, &a, &b);
    mergeSortJobs(&a, type);
    mergeSortJobs(&b, type);
    *headRef = (type == 1) ? mergeByID(a, b) : 
               (type == 2) ? mergeBySkillCount(a, b) : 
               mergeByIDDesc(a, b);
}

int getJobCount(JobNode* head) {
    int count = 0;
    for (JobNode* cur = head; cur; cur = cur->next) count++;
    return count;
}

ResumeView* makeResumeViewFromList(ResumeNode* head) {
    ResumeView* vh = nullptr;
    ResumeView* vt = nullptr;
    for (ResumeNode* r = head; r; r = r->next) {
        // Only include resumes that have at least one skill
        if (countSkills(r->skills) > 0) {
            ResumeView* n = new ResumeView{ r, nullptr };
            if (!vh) vh = vt = n;
            else { vt->next = n; vt = n; }
        }
    }
    return vh;
}

int getResumeViewCount(ResumeView* head) {
    int c = 0;
    for (ResumeView* cur = head; cur; cur = cur->next) c++;
    return c;
}

void freeResumeView(ResumeView* head) {
    while (head) {
        ResumeView* tmp = head;
        head = head->next;
        delete tmp;
    }
}

ResumeView* mergeResumeByID(ResumeView* a, ResumeView* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->res->resumeID < b->res->resumeID) { a->next = mergeResumeByID(a->next, b); return a; }
    else { b->next = mergeResumeByID(a, b->next); return b; }
}

ResumeView* mergeResumeByIDDesc(ResumeView* a, ResumeView* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->res->resumeID > b->res->resumeID) { a->next = mergeResumeByIDDesc(a->next, b); return a; }
    else { b->next = mergeResumeByIDDesc(a, b->next); return b; }
}
ResumeView* mergeResumeBySkillCount(ResumeView* a, ResumeView* b) {
    if (!a) return b;
    if (!b) return a;
    int sa = countSkills(a->res->skills);
    int sb = countSkills(b->res->skills);
    if (sa < sb) { 
        a->next = mergeResumeBySkillCount(a->next, b); 
        return a; 
    } else if (sa > sb) { 
        b->next = mergeResumeBySkillCount(a, b->next); 
        return b; 
    } else {
        if (a->res->resumeID < b->res->resumeID) {
            a->next = mergeResumeBySkillCount(a->next, b);
            return a;
        } else {
            b->next = mergeResumeBySkillCount(a, b->next);
            return b;
        }
    }
}

void splitResumeView(ResumeView* source, ResumeView** front, ResumeView** back) {
    if (!source || !source->next) {
        *front = source;
        *back = nullptr;
        return;
    }
    ResumeView* slow = source;
    ResumeView* fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) { slow = slow->next; fast = fast->next; }
    }
    *front = source;
    *back = slow->next;
    slow->next = nullptr;
}

void mergeSortResumeView(ResumeView** headRef, int type) {
    ResumeView* head = *headRef;
    if (!head || !head->next) return;
    ResumeView* a; ResumeView* b;
    splitResumeView(head, &a, &b);
    mergeSortResumeView(&a, type);
    mergeSortResumeView(&b, type);
    *headRef = (type == 1) ? mergeResumeByID(a, b) : 
               (type == 2) ? mergeResumeBySkillCount(a, b) : 
               mergeResumeByIDDesc(a, b);
}
