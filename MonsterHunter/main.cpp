#include "AreaMechanics.h"
#include "HuntSystem.h"
#include "MonsterMechanics.h"
#include "QuestSLL.h"
#include "QuestMechanics.h"
#include "MaterialSLL.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    AreaList areas;
    QuestList quests;
    MaterialList materials;
    string hunterName = "Guild Hunter";
    int zenny = 0;
    int activeQuestId = -1;

    seedAreas(areas);
    seedQuests(quests);
    int menuChoice = 0;

    do {
        cout << "\n=== MONSTER HUNTER: CONSOLE GUILD ===\nHunter: " << hunterName
             << " | Zenny: " << zenny << "\n1. Lihat Arena dan Monster"
             << "\n2. Lihat Quest Board"
             << "\n3. Mulai Hunt"
             << "\n4. Lihat Inventori Material"
             << "\n0. Keluar"
             << "\nPilih: ";
        cin >> menuChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            menuChoice = -1;
            cout << "Masukkan angka.\n";
        }

        switch (menuChoice) {
        case 1:
            menuAreas(areas);
            break;
        case 2:
            menuQuests(quests, areas, zenny);
            break;
        case 3:
            runHunt(areas, quests, materials, zenny, activeQuestId);
            break;
        case 4:
            showMaterials(materials);
            break;
        case 0:
            cout << "Sampai jumpa, Hunter.\n";
            break;
        default:
            cout << "Pilihan tidak tersedia.\n";
        }
    } while (menuChoice != 0);

    destroyQuests(quests);
    destroyAreas(areas);
    destroyMaterials(materials);
    return 0;
}
