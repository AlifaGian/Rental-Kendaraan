#ifndef RENTAL_H
#define RENTAL_H

#include <iostream>
#include <string>
using namespace std;

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;

struct Kendaraan {
    string platNomor;
    string namaKendaraan;
    int hargaSewa;
    int kondisi;
};

struct ElmChild {
    Kendaraan info;
    adrChild next;
};

struct Kategori {
    string idKategori;
    string namaKategori;
};

struct ElmParent {
    Kategori info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

void createList(ListParent &L);
adrParent createParent(string idKategori, string namaKategori);
void insertParent(ListParent &L, adrParent P);
adrParent findParent(ListParent L, string idKategori);
void deleteParent(ListParent &L, string idKategori);
void printParent(ListParent L);

adrChild createChild(string platNomor, string namaKendaraan, int hargaSewa, int kondisi);
void insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string platNomor);
void deleteChild(adrParent P, string platNomor);
void printChild(adrParent P);

int hargaSaatIni(Kendaraan X);
int sewaKendaraan(adrParent P, string platNomor);
int hargaSaatIni(Kendaraan X);

void printAll(ListParent L);

#endif