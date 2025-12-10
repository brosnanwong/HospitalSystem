#include "conversion.hpp"

namespace Member3 {

    DoublyJobNode* convertToDoublyJobs(JobNode* sHead) {
        if (!sHead) return nullptr;
        
        DoublyJobNode* dHead = nullptr;
        DoublyJobNode* dTail = nullptr;
        
        for (JobNode* curr = sHead; curr; curr = curr->next) {
            DoublyJobNode* newJob = new DoublyJobNode(curr->jobID, curr->title);
            
            // Convert skills
            DoublySkillNode* skillHead = nullptr;
            DoublySkillNode* skillTail = nullptr;
            for (SkillNode* skill = curr->skills; skill; skill = skill->next) {
                DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
                if (!skillHead) {
                    skillHead = skillTail = newSkill;
                } else {
                    skillTail->next = newSkill;
                    newSkill->prev = skillTail;
                    skillTail = newSkill;
                }
            }
            newJob->skills = skillHead;
            
            // Link job nodes
            if (!dHead) {
                dHead = dTail = newJob;
            } else {
                dTail->next = newJob;
                newJob->prev = dTail;
                dTail = newJob;
            }
        }
        return dHead;
    }

    DoublyResumeNode* convertToDoublyResumes(ResumeNode* sHead) {
        if (!sHead) return nullptr;
        
        DoublyResumeNode* dHead = nullptr;
        DoublyResumeNode* dTail = nullptr;
        
        for (ResumeNode* curr = sHead; curr; curr = curr->next) { // Iterate through singly linked list
            DoublyResumeNode* newResume = new DoublyResumeNode(curr->resumeID);
            
            // Convert skills
            DoublySkillNode* skillHead = nullptr;
            DoublySkillNode* skillTail = nullptr;
            for (SkillNode* skill = curr->skills; skill; skill = skill->next) {
                DoublySkillNode* newSkill = new DoublySkillNode(skill->skill);
                if (!skillHead) {
                    skillHead = skillTail = newSkill;
                } else {
                    skillTail->next = newSkill;
                    newSkill->prev = skillTail;
                    skillTail = newSkill;
                }
            }
            newResume->skills = skillHead;
            
            // Link resume nodes
            if (!dHead) {
                dHead = dTail = newResume;
            } else {
                dTail->next = newResume;
                newResume->prev = dTail;
                dTail = newResume;
            }
        }
        return dHead;
    }

    void freeDoublyJobs(DoublyJobNode* head) {
        while (head) {
            // Free skills first
            DoublySkillNode* skill = head->skills;
            while (skill) {
                DoublySkillNode* nextSkill = skill->next;
                delete skill;
                skill = nextSkill;
            }
            
            DoublyJobNode* nextJob = head->next;
            delete head;
            head = nextJob;
        }
    }

    void freeDoublyResumes(DoublyResumeNode* head) {
        while (head) {
            // Free skills first
            DoublySkillNode* skill = head->skills;
            while (skill) {
                DoublySkillNode* nextSkill = skill->next;
                delete skill;
                skill = nextSkill;
            }
            
            DoublyResumeNode* nextResume = head->next;
            delete head;
            head = nextResume;
        }
    }

}
