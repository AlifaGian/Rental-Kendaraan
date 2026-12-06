#include "../header/rental.h"

void createList(ListParent &L) {
    L.first = NIL;
}

adrParent createParent(string idKategori, string namaKategori) {
    adrParent P = new ElmParent;
    P->info.idKategori = idKategori;
    P->info.namaKategori = namaKategori;
    P->next = NIL;
    P->firstChild = NIL;
    return P;
}

void insertParent(ListParent &L, adrParent P) {
    if (findParent(L, P->info.idKategori) != NIL) {
        cout << "Gagal: ID Kategori sudah ada.\n";
        delete P;
        return;
    }
    P->next = L.first;
    L.first = P;
}

adrParent findParent(ListParent L, string idKategori) {
    adrParent P = L.first;
    while (P != NIL) {
        if (P->info.idKategori == idKategori) return P;
        P = P->next;
    }
    return NIL;
}

void deleteParent(ListParent &L, string idKategori) {
    adrParent P = L.first, prev = NIL;
    while (P != NIL && P->info.idKategori != idKategori) {
        prev = P;
        P = P->next;
    }
    if (P == NIL) {
        cout << "Kategori tidak ditemukan.\n";
        return;
    }

    while (P->firstChild != NIL) {
        adrChild temp = P->firstChild;
        P->firstChild = temp->next;
        delete temp;
    }

    if (prev == NIL) L.first = P->next;
    else prev->next = P->next;

    cout << "Kategori " << P->info.namaKategori << " berhasil dihapus.\n";
    delete P;
}

void printParent(ListParent L) {
    if (L.first == NIL) {
        cout << "Data kategori kosong.\n";
        return;
    }
    adrParent P = L.first;
    while (P != NIL) {
        cout << "[" << P->info.idKategori << "] " << P->info.namaKategori << "\n";
        P = P->next;
    }
}

adrChild createChild(string platNomor, string namaKendaraan, int hargaSewa) {
    adrChild C = new ElmChild;
    C->info.platNomor = platNomor;
    C->info.namaKendaraan = namaKendaraan;
    C->info.hargaSewa = hargaSewa;
    C->next = NIL;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == NIL || findChild(P, C->info.platNomor) != NIL) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat.\n";
        delete C;
        return;
    }
    C->next = P->firstChild;
    P->firstChild = C;
}

adrChild findChild(adrParent P, string platNomor) {
    if (P == NIL) return NIL;
    adrChild C = P->firstChild;
    while (C != NIL) {
        if (C->info.platNomor == platNomor) return C;
        C = C->next;
    }
    return NIL;
}

void deleteChild(adrParent P, string platNomor) {
    if (P == NIL || P->firstChild == NIL) {
        cout << "Data kendaraan kosong.\n";
        return;
    }
    adrChild C = P->firstChild, prev = NIL;
    while (C != NIL && C->info.platNomor != platNomor) {
        prev = C;
        C = C->next;
    }
    if (C == NIL) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }

    if (prev == NIL) P->firstChild = C->next;
    else prev->next = C->next;

    cout << "Kendaraan " << C->info.namaKendaraan << " berhasil dihapus.\n";
    delete C;
}

void printChild(adrParent P) {
    if (P == NIL) {
        cout << "Kategori tidak ditemukan.\n";
        return;
    }
    adrChild C = P->firstChild;
    if (C == NIL) {
        cout << "   (Belum ada kendaraan)\n";
        return;
    }
    while (C != NIL) {
        cout << "   -> " << C->info.platNomor << " | "
             << C->info.namaKendaraan << " | Rp" << C->info.hargaSewa << "/hari\n";
        C = C->next;
    }
}

void printAll(ListParent L) {
    if (L.first == NIL) {
        cout << "Data rental masih kosong.\n";
        return;
    }
    adrParent P = L.first;
    while (P != NIL) {
        cout << "\n[" << P->info.idKategori << "] " << P->info.namaKategori << "\n";
        printChild(P);
        P = P->next;
    }
}