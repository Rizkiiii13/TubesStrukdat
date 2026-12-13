#include "AreaMLL.h"
#include <iostream>
using namespace std;

AreaList::AreaList() : head(0) {
}

AreaNode *searchArea(AreaList &areaList, int areaId) {
    AreaNode *p = areaList.head;

    while (p != 0) {
        if (p->id == areaId) {
            return p;
        }
        p = p->next;
    }

    return 0;
}

const AreaNode *searchArea(const AreaList &areaList, int areaId) {
    const AreaNode *p = areaList.head;

    while (p != 0) {
        if (p->id == areaId) {
            return p;
        }
        p = p->next;
    }

    return 0;
}

AreaMonster *searchMonster(AreaList &areaList, int monsterId) {
    AreaNode *p = areaList.head;

    while (p != 0) {
        AreaMonster *q = p->monsters;

        while (q != 0) {
            if (q->id == monsterId) {
                return q;
            }
            q = q->next;
        }
        p = p->next;
    }

    return 0;
}

const AreaMonster *searchMonster(const AreaList &areaList, int monsterId) {
    const AreaNode *p = areaList.head;

    while (p != 0) {
        const AreaMonster *q = p->monsters;

        while (q != 0) {
            if (q->id == monsterId) {
                return q;
            }
            q = q->next;
        }
        p = p->next;
    }

    return 0;
}

bool insertArea(AreaList &areaList, int areaId, const string &areaName) {
    if (areaId <= 0 || searchArea(areaList, areaId) != 0) {
        return false;
    }

    AreaNode *p = new AreaNode;
    p->id = areaId;
    p->name = areaName;
    p->monsters = 0;
    p->next = 0;

    if (areaList.head == 0) {
        areaList.head = p;
    } else {
        AreaNode *q = areaList.head;

        while (q->next != 0) {
            q = q->next;
        }
        q->next = p;
    }

    return true;
}

bool insertMonsterToArea(AreaList &areaList, int areaId, int monsterId, const string &monsterName,
                         int monsterHp, int monsterAttack, const string &carveMaterial) {
    AreaNode *p = searchArea(areaList, areaId);

    if (p == 0 || monsterId <= 0 || searchMonster(areaList, monsterId) != 0) {
        return false;
    }

    AreaMonster *q = new AreaMonster;
    q->id = monsterId;
    q->name = monsterName;
    q->hp = monsterHp;
    q->maxHp = monsterHp;
    q->attack = monsterAttack;
    q->carveMaterial = carveMaterial;
    q->parts = 0;
    q->next = 0;

    if (p->monsters == 0) {
        p->monsters = q;
    } else {
        AreaMonster *prec = p->monsters;

        while (prec->next != 0) {
            prec = prec->next;
        }
        prec->next = q;
    }

    return true;
}

bool insertPart(AreaList &areaList, int monsterId, int partId, const string &partName, int partHp,
                const string &rewardMaterial) {
    AreaMonster *p = searchMonster(areaList, monsterId);

    if (p == 0 || partId <= 0 || partHp <= 0) {
        return false;
    }

    PartNode *q = p->parts;
    while (q != 0) {
        if (q->id == partId) {
            return false;
        }
        q = q->next;
    }

    PartNode *prec = new PartNode;
    prec->id = partId;
    prec->name = partName;
    prec->rewardMaterial = rewardMaterial;
    prec->hp = partHp;
    prec->maxHp = partHp;
    prec->broken = false;
    prec->next = 0;

    if (p->parts == 0) {
        p->parts = prec;
    } else {
        PartNode *prev = p->parts;

        while (prev->next != 0) {
            prev = prev->next;
        }
        prev->next = prec;
    }

    return true;
}

bool deleteMonsterFromArea(AreaList &areaList, int areaId, int monsterId) {
    AreaNode *p = searchArea(areaList, areaId);
    if (p == 0) {
        return false;
    }

    AreaMonster *q = p->monsters;
    AreaMonster *prev = 0;

    while (q != 0 && q->id != monsterId) {
        prev = q;
        q = q->next;
    }

    if (q == 0) {
        return false;
    }

    if (prev == 0) {
        p->monsters = q->next;
    } else {
        prev->next = q->next;
    }

    while (q->parts != 0) {
        PartNode *prec = q->parts;
        q->parts = prec->next;
        delete prec;
    }

    delete q;
    return true;
}

void showMap(const AreaList &areaList) {
    AreaNode *p = areaList.head;

    while (p != 0) {
        cout << "Arena #" << p->id << ": " << p->name << "\n";

        AreaMonster *q = p->monsters;
        if (q == 0) {
            cout << "  Belum ada monster.\n";
        }

        while (q != 0) {
            cout << "  Monster #" << q->id << ": " << q->name << " | HP " << q->hp << " | ATK "
                 << q->attack << "\n";

            PartNode *prev = q->parts;
            while (prev != 0) {
                cout << "    Part #" << prev->id << ": " << prev->name << " | HP " << prev->hp;
                if (prev->broken) {
                    cout << " [BROKEN]";
                }
                cout << "\n";
                prev = prev->next;
            }

            q = q->next;
        }
        p = p->next;
    }
}

int findAreaForMonster(const AreaList &areaList, int monsterId) {
    AreaNode *p = areaList.head;

    while (p != 0) {
        AreaMonster *q = p->monsters;

        while (q != 0) {
            if (q->id == monsterId) {
                return p->id;
            }
            q = q->next;
        }
        p = p->next;
    }

    return -1;
}

void destroyAreas(AreaList &areaList) {
    while (areaList.head != 0) {
        AreaNode *p = areaList.head;
        areaList.head = p->next;

        while (p->monsters != 0) {
            AreaMonster *q = p->monsters;
            p->monsters = q->next;

            while (q->parts != 0) {
                PartNode *prev = q->parts;
                q->parts = prev->next;
                delete prev;
            }

            delete q;
        }

        delete p;
    }
}
