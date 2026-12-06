#include "../header/rental.h"

void createList(ListParent &L) {
    L.first = nullptr;
}

adrParent createParent(string idKategori, string namaKategori) {
    adrParent P = new ElmParent;

    P->info.idKategori = idKategori;
    P->info.namaKategori = namaKategori;
    P->next = nullptr;
    P->firstChild = nullptr;

    return P;
}

void insertParent(ListParent &L, adrParent P) {
    if (findParent(L, P->info.idKategori) != nullptr) {
        cout << "Gagal: ID Kategori sudah ada." << endl;
        delete P;
        return;
    }
    P->next = L.first;
    L.first = P;
}

adrParent findParent(ListParent L, string idKategori) {
    adrParent P = L.first;

    while (P != nullptr) {
        if (P->info.idKategori == idKategori) return P;
        P = P->next;
    }
    return nullptr;
}

void deleteParent(ListParent &L, string idKategori) {
    adrParent P = L.first, prev = nullptr;

    while (P != nullptr && P->info.idKategori != idKategori) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
        return;
    }

    while (P->firstChild != nullptr) {
        adrChild temp = P->firstChild;
        P->firstChild = temp->next;
        delete temp;
    }

    if (prev == nullptr) L.first = P->next;

    else prev->next = P->next;

    cout << "Kategori " << P->info.namaKategori << " berhasil dihapus." << endl;
    delete P;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data kategori kosong." << endl;
        return;
    }
    adrParent P = L.first;

    while (P != nullptr) {
        cout << "[" << P->info.idKategori << "] " << P->info.namaKategori << endl;
        P = P->next;
    }
}

adrChild createChild(string platNomor, string namaKendaraan, int hargaSewa, int kondisi) {
    adrChild C = new ElmChild;

    C->info.platNomor = platNomor;
    C->info.namaKendaraan = namaKendaraan;
    C->info.hargaSewa = hargaSewa;
    C->info.kondisi = kondisi;
    C->next = nullptr;

    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || findChild(P, C->info.platNomor) != nullptr) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat." << endl;
        delete C;
        return;
    }
    C->next = P->firstChild;
    P->firstChild = C;
}

adrChild findChild(adrParent P, string platNomor) {
    if (P == nullptr) return nullptr;
        adrChild C = P->firstChild;

    while (C != nullptr) {
        if (C->info.platNomor == platNomor) return C;
        C = C->next;
    }
    return nullptr;
}

void deleteChild(adrParent P, string platNomor) {
    if (P == nullptr || P->firstChild == nullptr) {
        cout << "Data kendaraan kosong." << endl;
        return;
    }
    adrChild C = P->firstChild, prev = nullptr;

    while (C != nullptr && C->info.platNomor != platNomor) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        cout << "Kendaraan tidak ditemukan." << endl;
        return;
    }

    if (prev == nullptr) P->firstChild = C->next;

    else prev->next = C->next;

    cout << "Kendaraan " << C->info.namaKendaraan << " berhasil dihapus." << endl;
    delete C;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
        return;
    }
    adrChild C = P->firstChild;

    if (C == nullptr) {
        cout << "   (Belum ada kendaraan)" << endl;
        return;
    }
    while (C != nullptr) {
        cout << C->info.platNomor << " | "
             << C->info.namaKendaraan << " | Rp" << C->info.hargaSewa << "/hari" << " | Kondisi: [" << C->info.kondisi << "/100]" << endl;
        C = C->next;
    }
}

int sewaKendaraan(adrParent P, string platNomor) {
    adrChild C = findChild(P, platNomor);

    if (C == nullptr) return 0;
    C->info.kondisi -= 5;

    if (C->info.kondisi <= 40) {
        deleteChild(P, platNomor);
        return 2;
    }
    return 1;
}

int hargaSaatIni(Kendaraan X) {
    return X.hargaSewa * X.kondisi / 100;
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data rental masih kosong." << endl;
        return;
    }
    adrParent P = L.first;
    while (P != nullptr) {
        cout << endl << "[" << P->info.idKategori << "] " << P->info.namaKategori << endl;
        printChild(P);
        P = P->next;
    }
}