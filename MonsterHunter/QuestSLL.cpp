#include "QuestSLL.h"
#include <iostream>
using namespace std;

QuestList::QuestList() : head(0) {
}
Quest *searchQuest(QuestList &questList, int questId) {
    Quest *p = questList.head;
    while (p != 0) {
        if (p->id == questId) {
            return p;
        }
        p = p->next;
    }
    return 0;
}
void seedQuests(QuestList &questList) {
    insertQuest(questList, 1, "A Fiery Throne Atop the Forest", 5, 1, 5400);
    insertQuest(questList, 2, "Rathalos Rematch", 7, 1, 12600);
    insertQuest(questList, 3, "Mired in the Spire", 3, 2, 2520);
    insertQuest(questList, 4, "A Crown of Mud and Anger", 6, 2, 7200);
    insertQuest(questList, 5, "A Tzitzi for Science", 4, 3, 3240);
    insertQuest(questList, 6, "A Rotten Thing To Do", 4, 4, 3240);
    insertQuest(questList, 7, "Dodogama Drama", 6, 5, 9000);
}
bool insertQuest(QuestList &questList, int questId, const string &questTitle, int starRank,
                 int targetMonsterId, int rewardZenny) {
    if (questId <= 0 || targetMonsterId <= 0 || searchQuest(questList, questId) != 0) {
        return false;
    }

    Quest *q = new Quest;
    q->id = questId;
    q->title = questTitle;
    q->starRank = starRank;
    q->targetMonsterId = targetMonsterId;
    q->rewardZenny = rewardZenny;
    q->active = false;
    q->next = 0;

    if (questList.head == 0) {
        questList.head = q;
    } else {
        Quest *p = questList.head;
        while (p->next != 0) {
            p = p->next;
        }
        p->next = q;
    }
    return true;
}
bool deleteQuest(QuestList &questList, int questId) {
    Quest *p = questList.head;
    Quest *prev = 0;
    while (p != 0 && p->id != questId) {
        prev = p;
        p = p->next;
    }
    if (p == 0)
        return false;
    if (prev != 0)
        prev->next = p->next;
    else
        questList.head = p->next;
    delete p;
    return true;
}
void showQuest(const QuestList &questList, const AreaList &areaList) {
    if (questList.head == 0) {
        cout << "Quest kosong.\n";
        return;
    }
    Quest *p = questList.head;
    while (p != 0) {
        const AreaMonster *q = searchMonster(areaList, p->targetMonsterId);
        int areaId = findAreaForMonster(areaList, p->targetMonsterId);
        const AreaNode *prev = 0;
        if (areaId >= 0) {
            prev = searchArea(areaList, areaId);
        }

        cout << "#" << p->id << " [" << p->starRank << " star] " << p->title;
        if (q != 0) {
            cout << " | target " << q->name;
        }
        if (prev != 0) {
            cout << " | arena " << prev->name;
        }
        cout << " | reward " << p->rewardZenny << "z";
        if (p->active) {
            cout << " [ACTIVE]";
        }
        cout << "\n";
        p = p->next;
    }
}
void destroyQuests(QuestList &questList) {
    while (questList.head != 0) {
        Quest *p = questList.head;
        questList.head = p->next;
        delete p;
    }
}
