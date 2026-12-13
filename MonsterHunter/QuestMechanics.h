#ifndef QUEST_MECHANICS_H
#define QUEST_MECHANICS_H
#include "QuestSLL.h"
#include "AreaMLL.h"
using namespace std;

bool acceptQuest(QuestList &, const AreaList &, int &, int);
bool completeQuest(QuestList &, int &, int);
void menuQuests(const QuestList &, const AreaList &, int);
#endif
