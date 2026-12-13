#include "QuestMechanics.h"
#include <iostream>
using namespace std;

bool acceptQuest(QuestList &questList, const AreaList &areaList, int &activeQuestId, int questId) {
    if (activeQuestId != -1) {
        return false;
    }

    Quest *p = searchQuest(questList, questId);
    if (p == 0 || p->active || searchMonster(areaList, p->targetMonsterId) == 0) {
        return false;
    }

    p->active = true;
    activeQuestId = questId;
    return true;
}
bool completeQuest(QuestList &questList, int &activeQuestId, int questId) {
    Quest *p = searchQuest(questList, questId);
    if (p == 0 || !p->active || activeQuestId != questId) {
        return false;
    }

    p->active = false;
    activeQuestId = -1;
    return true;
}
void menuQuests(const QuestList &questList, const AreaList &areaList, int zenny) {
    showQuest(questList, areaList);
    cout << "Zenny: " << zenny << "\n";
}
