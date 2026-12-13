#ifndef MONSTER_MECHANICS_H
#define MONSTER_MECHANICS_H
#include "AreaMLL.h"
#include "MaterialSLL.h"
using namespace std;

bool breakPart(AreaList &, MaterialList &, int, int, int);
int carveReward(const AreaMonster &);
#endif
