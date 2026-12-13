#ifndef AREA_MLL_H
#define AREA_MLL_H
#include <string>
using namespace std;

struct PartNode {
    int id;
    string name;
    string rewardMaterial;
    int hp;
    int maxHp;
    bool broken;
    PartNode *next;
};

struct AreaMonster {
    int id;
    string name;
    int hp;
    int maxHp;
    int attack;
    string carveMaterial;
    PartNode *parts;
    AreaMonster *next;
};
struct AreaNode {
    int id;
    string name;
    AreaMonster *monsters;
    AreaNode *next;
};
struct AreaList {
    AreaNode *head;
    AreaList();
};
AreaNode *searchArea(AreaList &, int);
const AreaNode *searchArea(const AreaList &, int);
AreaMonster *searchMonster(AreaList &, int);
const AreaMonster *searchMonster(const AreaList &, int);
bool insertArea(AreaList &, int, const string &);
bool insertMonsterToArea(AreaList &, int, int, const string &, int, int, const string &);
bool insertPart(AreaList &, int, int, const string &, int, const string &);
bool deleteMonsterFromArea(AreaList &, int, int);
void showMap(const AreaList &);
int findAreaForMonster(const AreaList &, int);
void destroyAreas(AreaList &);
#endif
