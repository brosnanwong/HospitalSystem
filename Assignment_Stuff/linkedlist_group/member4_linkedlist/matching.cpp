#include "matching.hpp"
#include <iostream>
using namespace std;

bool isNumber(const string& s) {
    for (char c : s) if (!isdigit(c)) return false;
    return !s.empty();
}

int countSkills(SkillNode* head) {
    int c = 0;
    for (SkillNode* cur = head; cur; cur = cur->next) c++;
    return c;
}

size_t estimateMemoryUsage(JobNode* jobs, ResumeNode* resumes) {
    size_t total = 0;
    for (JobNode* j = jobs; j; j = j->next) {
        total += sizeof(JobNode);
        for (SkillNode* s = j->skills; s; s = s->next)
            total += sizeof(SkillNode) + s->skill.capacity();
    }
    for (ResumeNode* r = resumes; r; r = r->next) {
        total += sizeof(ResumeNode);
        for (SkillNode* s = r->skills; s; s = s->next)
            total += sizeof(SkillNode) + s->skill.capacity();
    }
    return total;
}

ResumeNode* searchResume(ResumeNode* head, const string& input) {
    if (isNumber(input)) {
        int id = stoi(input);
        for (ResumeNode* cur = head; cur; cur = cur->next)
            if (cur->resumeID == id) return cur;
    }
    return nullptr;
}

string matchResumeJob(ResumeNode* r, JobNode* j, int& matched, int& total) {
    matched = 0;
    total = countSkills(j->skills);
    string result = "";
    for (SkillNode* rs = r->skills; rs; rs = rs->next)
        for (SkillNode* js = j->skills; js; js = js->next)
            if (toLowerCopy(rs->skill) == toLowerCopy(js->skill)) {
                if (!result.empty()) result += ", ";
                result += rs->skill;
                matched++;
                break;
            }
    return result;
}

JobMatch* merge(JobMatch* a, JobMatch* b) {
    if (!a) return b;
    if (!b) return a;
    JobMatch* result = nullptr;
    if (a->matched >= b->matched) { 
        result = a;
        result->next = merge(a->next, b);
    } else {
        result = b;
        result->next = merge(a, b->next);
    }
    return result;
}


void splitList(JobMatch* source, JobMatch** front, JobMatch** back) {
    if (!source || !source->next) {
        *front = source;
        *back = nullptr;
        return;
    }
    JobMatch* slow = source;
    JobMatch* fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = nullptr;
}

void mergeSort(JobMatch** headRef) {
    JobMatch* head = *headRef;
    if (!head || !head->next) return;
    JobMatch* a;
    JobMatch* b;
    splitList(head, &a, &b);
    mergeSort(&a);
    mergeSort(&b);
    *headRef = merge(a, b);
}

bool skillExistsInJobs(JobNode* jobs, const string& skill) {
    string key = toLowerCopy(skill);
    for (JobNode* j = jobs; j; j = j->next)
        for (SkillNode* s = j->skills; s; s = s->next)
            if (toLowerCopy(s->skill) == key)
                return true;
    return false;
}

bool skillExistsInResumes(ResumeNode* resumes, const string& skill) {
    string key = toLowerCopy(skill);
    for (ResumeNode* r = resumes; r; r = r->next)
        for (SkillNode* s = r->skills; s; s = s->next)
            if (toLowerCopy(s->skill) == key) return true;
    return false;
}
