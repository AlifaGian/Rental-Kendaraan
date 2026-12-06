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
        cout << "Gagal: ID Kategori sudah ada.\n";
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
        cout << "Kategori tidak ditemukan.\n";
        return;
    }

    while (P->firstChild != nullptr) {
        adrChild temp = P->firstChild;
        P->firstChild = temp->next;
        delete temp;
    }

    if (prev == nullptr) L.first = P->next;
    else prev->next = P->next;

    cout << "Kategori " << P->info.namaKategori << " berhasil dihapus.\n";
    delete P;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data kategori kosong.\n";
        return;
    }
    adrParent P = L.first;
    while (P != nullptr) {
        cout << "[" << P->info.idKategori << "] " << P->info.namaKategori << "\n";
        P = P->next;
    }
}

adrChild createChild(string platNomor, string namaKendaraan, int hargaSewa) {
    adrChild C = new ElmChild;
    C->info.platNomor = platNomor;
    C->info.namaKendaraan = namaKendaraan;
    C->info.hargaSewa = hargaSewa;
    C->next = nullptr;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || findChild(P, C->info.platNomor) != nullptr) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat.\n";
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
        cout << "Data kendaraan kosong.\n";
        return;
    }
    adrChild C = P->firstChild, prev = nullptr;
    while (C != nullptr && C->info.platNomor != platNomor) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }

    if (prev == nullptr) P->firstChild = C->next;
    else prev->next = C->next;

    cout << "Kendaraan " << C->info.namaKendaraan << " berhasil dihapus.\n";
    delete C;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "Kategori tidak ditemukan.\n";
        return;
    }
    adrChild C = P->firstChild;
    if (C == nullptr) {
        cout << "   (Belum ada kendaraan)\n";
        return;
    }
    while (C != nullptr) {
        cout << "   -> " << C->info.platNomor << " | "
             << C->info.namaKendaraan << " | Rp" << C->info.hargaSewa << "/hari\n";
        C = C->next;
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "Data rental masih kosong.\n";
        return;
    }
    adrParent P = L.first;
    while (P != nullptr) {
        cout << "\n[" << P->info.idKategori << "] " << P->info.namaKategori << "\n";
        printChild(P);
        P = P->next;
    }
}