#ifndef RENTAL_H_INCLUDED
#define RENTAL_H_INCLUDED

#include <iostream>
#define Nil NULL

using namespace std;

struct Kendaraan {
    string platNomor;
    string namaKendaraan;
    int hargaDasar;
    int kondisi;
};

struct Kategori {
    string idKategori;
    string namaKategori;
};

typedef Kategori infotypeKategori;
typedef Kendaraan infotypeKendaraan;

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;

struct ElmChild {
    infotypeKendaraan info;
    adrChild next;
};

struct ElmParent {
    infotypeKategori info;
    adrParent next;
    adrChild firstChild;
};

struct ListParent {
    adrParent first;
};

void inisialisasiRental(ListParent &L);

adrParent buatKategori(string idKategori, string namaKategori);
void dealokasiKategori(adrParent P);
void tambahKategori(ListParent &L, adrParent P);
adrParent cariKategori(ListParent L, string idKategori);
void hapusKategori(ListParent &L, string idKategori);
void tampilKategori(ListParent L);

adrChild buatKendaraan(string platNomor, string namaKendaraan, int hargaDasar, int kondisi);
void dealokasiKendaraan(adrChild C);
void tambahKendaraan(adrParent P, adrChild C);
adrChild cariKendaraan(adrParent P, string platNomor);
void hapusKendaraan(adrParent P, string platNomor);
void tampilKendaraan(adrParent P);

void tampilSemuaData(ListParent L);

int hitungHargaSewa(infotypeKendaraan k);
int sewaKendaraan(adrParent P, string platNomor);
void rekomendasiBudget(ListParent L, int budget);

#endif // RENTAL_H_INCLUDED