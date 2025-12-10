#pragma once
#include <string>
using namespace std;

namespace Member3 {

    struct DoublySkillNode {
        string skill;
        DoublySkillNode* next;
        DoublySkillNode* prev;
        DoublySkillNode(const string& s) : skill(s), next(nullptr), prev(nullptr) {}
    };

    struct DoublyJobNode {
        int jobID;
        string title;
        DoublySkillNode* skills;
        DoublyJobNode* next;
        DoublyJobNode* prev;
        DoublyJobNode(int id, const string& t)
            : jobID(id), title(t), skills(nullptr), next(nullptr), prev(nullptr) {}
    };

    struct DoublyResumeNode {
        int resumeID;
        DoublySkillNode* skills;
        DoublyResumeNode* next;
        DoublyResumeNode* prev;
        DoublyResumeNode(int id)
            : resumeID(id), skills(nullptr), next(nullptr), prev(nullptr) {}
    };

}
