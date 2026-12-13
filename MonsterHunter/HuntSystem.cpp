#include "HuntSystem.h"
#include "MonsterMechanics.h"
#include "QuestMechanics.h"
#include <iostream>
using namespace std;

void runHunt(AreaList &areaList, QuestList &questList, MaterialList &materials, int &zenny,
             int &activeQuestId) {
    bool chooseQuest = true;

    while (chooseQuest) {
        showQuest(questList, areaList);

        int questId;
        cout << "Pilih quest ID untuk diambil (0 untuk batal): ";
        cin >> questId;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            questId = -1;
        }

        if (questId == 0) {
            return;
        }

        if (!acceptQuest(questList, areaList, activeQuestId, questId)) {
            cout << "Quest tidak dapat diterima.\n";
            return;
        }

        Quest *p = searchQuest(questList, activeQuestId);
        if (p == 0) {
            cout << "Quest aktif tidak ditemukan.\n";
            activeQuestId = -1;
            return;
        }

        AreaMonster *q = searchMonster(areaList, p->targetMonsterId);
        if (q == 0) {
            cout << "Monster target tidak ditemukan.\n";
            return;
        }

        q->hp = q->maxHp;
        PartNode *prec = q->parts;
        while (prec != 0) {
            prec->hp = prec->maxHp;
            prec->broken = false;
            prec = prec->next;
        }

        int areaId = findAreaForMonster(areaList, q->id);
        AreaNode *prev = 0;
        if (areaId >= 0) {
            prev = searchArea(areaList, areaId);
        }

        cout << "Quest: " << p->title << "\n";
        cout << "Target: " << q->name << "\n";
        if (prev != 0) {
            cout << "Arena: " << prev->name << "\n";
        }

        int turnCount = 0;
        int hunterHp = 250;
        bool retreat = false;

        while (q->hp > 0 && hunterHp > 0 && !retreat) {
            cout << "\nHP " << q->name << ": " << q->hp << " | HP Hunter: " << hunterHp
                 << "\n1. Serang monster (30 damage)"
                 << "\n2. Serang part"
                 << "\n0. Mundur"
                 << "\nPilih aksi: ";

            int actionChoice;
            cin >> actionChoice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                actionChoice = -1;
            }

            if (actionChoice == 0) {
                p->active = false;
                activeQuestId = -1;
                retreat = true;
                cout << "Kamu mundur. Silakan pilih quest lain.\n";
            } else if (actionChoice == 1) {
                q->hp -= 30;
            } else if (actionChoice == 2) {
                PartNode *prec = q->parts;
                if (prec == 0) {
                    cout << "Monster tidak memiliki data part.\n";
                } else {
                    while (prec != 0) {
                        cout << prec->id << ". " << prec->name << " | HP " << prec->hp;
                        if (prec->broken) {
                            cout << " [BROKEN]";
                        }
                        cout << "\n";
                        prec = prec->next;
                    }
                    int partId;
                    cout << "Pilih ID part: ";
                    cin >> partId;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        partId = -1;
                    }

                    if (breakPart(areaList, materials, q->id, partId, 25)) {
                        q->hp -= 18;
                    } else {
                        cout << "ID part tidak valid atau part sudah patah.\n";
                    }
                }
            } else {
                cout << "Pilihan aksi tidak tersedia.\n";
            }

            if (actionChoice != 0) {
                if (q->hp < 0) {
                    q->hp = 0;
                }

                turnCount++;
                if (q->hp > 0) {
                    hunterHp -= q->attack;
                    cout << q->name << " membalas dan memberi " << q->attack << " damage.\n";
                }
            }
        }

        if (retreat) {
            cout << "\nPilih quest baru untuk memulai hunt.\n";
        } else if (q->hp <= 0) {
            int rewardFromParts = carveReward(*q);
            completeQuest(questList, activeQuestId, p->id);
            zenny += p->rewardZenny + rewardFromParts;
            addMaterial(materials, q->carveMaterial, 1);

            cout << "Quest selesai dalam " << turnCount << " giliran.\n";
            cout << "Reward quest: " << p->rewardZenny << "z\n";
            cout << "Reward carve sederhana: " << rewardFromParts << "z\n";
            cout << "Material carve didapat: " << q->carveMaterial << " x1\n";
            cout << "Total zenny sekarang: " << zenny << "z\n";
            chooseQuest = false;
        } else {
            p->active = false;
            activeQuestId = -1;
            cout << "Hunter tumbang. Quest gagal dan tidak mendapat reward.\n";
            chooseQuest = false;
        }
    }
}
