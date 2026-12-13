#ifndef MATERIAL_SLL_H
#define MATERIAL_SLL_H
#include <string>
using namespace std;

struct MaterialNode {
    string name;
    int quantity;
    MaterialNode *next;
};

struct MaterialList {
    MaterialNode *head;
    MaterialList();
};

void addMaterial(MaterialList &, const string &, int);
void showMaterials(const MaterialList &);
void destroyMaterials(MaterialList &);
#endif
