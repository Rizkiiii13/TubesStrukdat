#ifndef QUEST_SLL_H
#define QUEST_SLL_H
#include "AreaMLL.h"
#include <string>
using namespace std;

struct Quest {
    int id;
    string title;
    int starRank;
    int targetMonsterId;
    int rewardZenny;
    bool active;
    Quest *next;
};
struct QuestList {
    Quest *head;
    QuestList();
};
Quest *searchQuest(QuestList &, int);
void seedQuests(QuestList &);
bool insertQuest(QuestList &, int, const string &, int, int, int);
bool deleteQuest(QuestList &, int);
void showQuest(const QuestList &, const AreaList &);
void destroyQuests(QuestList &);
#endif
