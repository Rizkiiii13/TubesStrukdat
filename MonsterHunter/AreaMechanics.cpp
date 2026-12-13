#include "AreaMechanics.h"
using namespace std;

void seedAreas(AreaList &areaList) {
    insertArea(areaList, 1, "Ancient Forest");
    insertArea(areaList, 2, "Wildspire Waste");
    insertArea(areaList, 3, "Coral Highlands");
    insertArea(areaList, 4, "Rotten Vale");
    insertArea(areaList, 5, "Elder's Recess");

    insertMonsterToArea(areaList, 1, 1, "Rathalos", 180, 20, "Rathalos Carapace");
    insertMonsterToArea(areaList, 2, 2, "Barroth", 160, 16, "Barroth Carapace");
    insertMonsterToArea(areaList, 3, 3, "Tzitzi-Ya-Ku", 140, 14, "Tzitzi-Ya-Ku Hide+");
    insertMonsterToArea(areaList, 4, 4, "Great Girros", 150, 15, "Great Girros Hide+");
    insertMonsterToArea(areaList, 5, 5, "Dodogama", 180, 18, "Dodogama Hide+");

    insertPart(areaList, 1, 1, "Head", 45, "Rathalos Scale+");
    insertPart(areaList, 1, 2, "Tail", 40, "Rathalos Tail");
    insertPart(areaList, 1, 3, "Wings", 40, "Rathalos Wing");
    insertPart(areaList, 2, 1, "Head", 45, "Barroth Scalp");
    insertPart(areaList, 2, 2, "Forelimbs", 40, "Barroth Claw+");
    insertPart(areaList, 3, 1, "Pulse Organs", 40, "Tzitzi-Ya-Ku Photophore+");
    insertPart(areaList, 3, 2, "Claws", 30, "Tzitzi-Ya-Ku Claw+");
    insertPart(areaList, 4, 1, "Head", 45, "Great Girros Hood+");
    insertPart(areaList, 4, 2, "Forelimbs", 35, "Great Girros Hide+");
    insertPart(areaList, 5, 1, "Head", 50, "Dodogama Jaw");
    insertPart(areaList, 5, 2, "Forelimbs", 40, "Dodogama Talon");
}

void menuAreas(const AreaList &areaList) {
    showMap(areaList);
}
