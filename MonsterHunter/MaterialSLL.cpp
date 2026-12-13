#include "MaterialSLL.h"
#include <iostream>
using namespace std;

MaterialList::MaterialList() : head(0) {
}

void addMaterial(MaterialList &materialList, const string &materialName, int quantity) {
    if (quantity <= 0) {
        return;
    }

    MaterialNode *p = materialList.head;
    while (p != 0) {
        if (p->name == materialName) {
            p->quantity += quantity;
            return;
        }
        p = p->next;
    }

    MaterialNode *q = new MaterialNode;
    q->name = materialName;
    q->quantity = quantity;
    q->next = 0;

    if (materialList.head == 0) {
        materialList.head = q;
    } else {
        p = materialList.head;
        while (p->next != 0) {
            p = p->next;
        }
        p->next = q;
    }
}

void showMaterials(const MaterialList &materialList) {
    if (materialList.head == 0) {
        cout << "Inventori material masih kosong.\n";
        return;
    }

    MaterialNode *p = materialList.head;
    while (p != 0) {
        cout << p->name << " x" << p->quantity << "\n";
        p = p->next;
    }
}

void destroyMaterials(MaterialList &materialList) {
    while (materialList.head != 0) {
        MaterialNode *p = materialList.head;
        materialList.head = p->next;
        delete p;
    }
}
