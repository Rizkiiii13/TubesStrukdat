#include "MonsterMechanics.h"
#include <iostream>
using namespace std;

bool breakPart(AreaList &areaList, MaterialList &materials, int monsterId, int partId, int damage) {
    AreaMonster *p = searchMonster(areaList, monsterId);
    if (p == 0)
        return false;
    PartNode *q = p->parts;
    while (q != 0) {
        if (q->id == partId && !q->broken) {
            q->hp -= damage;
            if (q->hp <= 0) {
                q->hp = 0;
                q->broken = true;
                cout << q->name << " berhasil dipatahkan!\n";
                addMaterial(materials, q->rewardMaterial, 1);
                cout << "Material didapat: " << q->rewardMaterial << " x1\n";
            }
            return true;
        }
        q = q->next;
    }
    return false;
}
int carveReward(const AreaMonster &monster) {
    int n = 0;
    PartNode *q = monster.parts;
    while (q != 0) {
        if (q->broken) {
            ++n;
        }
        q = q->next;
    }
    return 20 + n * 35;
}
