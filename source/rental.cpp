#include "../header/rental.h"

void inisialisasiRental(ListParent &L) {
    L.first = Nil;
}

adrParent buatKategori(string idKategori, string namaKategori) {
    adrParent P = new ElmParent;
    P->info.idKategori = idKategori;
    P->info.namaKategori = namaKategori;
    P->next = Nil;
    P->firstChild = Nil;
    return P;
}

void dealokasiKategori(adrParent P) {
    delete P;
}

void tambahKategori(ListParent &L, adrParent P) {
    if (cariKategori(L, P->info.idKategori) != Nil) {
        cout << "Gagal: ID Kategori sudah ada." << endl;
        dealokasiKategori(P);
    } else {
        P->next = L.first;
        L.first = P;
    }
}

adrParent cariKategori(ListParent L, string idKategori) {
    adrParent P = L.first;
    while (P != Nil) {
        if (P->info.idKategori == idKategori) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

void hapusKategori(ListParent &L, string idKategori) {
    adrParent P = L.first;
    adrParent prev = Nil;
    adrChild temp;

    while (P != Nil && P->info.idKategori != idKategori) {
        prev = P;
        P = P->next;
    }

    if (P == Nil) {
        cout << "Kategori tidak ditemukan." << endl;
    } else {
        while (P->firstChild != Nil) {
            temp = P->firstChild;
            P->firstChild = temp->next;
            dealokasiKendaraan(temp);
        }

        if (prev == Nil) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }

        cout << "Kategori " << P->info.namaKategori << " berhasil dihapus." << endl;
        dealokasiKategori(P);
    }
}

void tampilKategori(ListParent L) {
    adrParent P = L.first;
    if (P == Nil) {
        cout << "Data kategori kosong." << endl;
    } else {
        while (P != Nil) {
            cout << "[" << P->info.idKategori << "] " << P->info.namaKategori << endl;
            P = P->next;
        }
    }
}

adrChild buatKendaraan(string platNomor, string namaKendaraan, int hargaDasar, int kondisi) {
    adrChild C = new ElmChild;
    C->info.platNomor = platNomor;
    C->info.namaKendaraan = namaKendaraan;
    C->info.hargaDasar = hargaDasar;
    C->info.kondisi = kondisi;
    C->next = Nil;
    return C;
}

void dealokasiKendaraan(adrChild C) {
    delete C;
}

void tambahKendaraan(adrParent P, adrChild C) {
    if (P == Nil || cariKendaraan(P, C->info.platNomor) != Nil) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat." << endl;
        dealokasiKendaraan(C);
    } else {
        C->next = P->firstChild;
        P->firstChild = C;
    }
}

adrChild cariKendaraan(adrParent P, string platNomor) {
    if (P == Nil) {
        return Nil;
    }
    adrChild C = P->firstChild;
    while (C != Nil) {
        if (C->info.platNomor == platNomor) {
            return C;
        }
        C = C->next;
    }
    return Nil;
}

void hapusKendaraan(adrParent P, string platNomor) {
    adrChild C, prev;

    if (P == Nil || P->firstChild == Nil) {
        cout << "Data kendaraan kosong." << endl;
    } else {
        C = P->firstChild;
        prev = Nil;
        while (C != Nil && C->info.platNomor != platNomor) {
            prev = C;
            C = C->next;
        }

        if (C == Nil) {
            cout << "Kendaraan tidak ditemukan." << endl;
        } else {
            if (prev == Nil) {
                P->firstChild = C->next;
            } else {
                prev->next = C->next;
            }
            cout << "Kendaraan " << C->info.namaKendaraan << " berhasil dihapus." << endl;
            dealokasiKendaraan(C);
        }
    }
}

int hitungHargaSewa(infotypeKendaraan k) {
    if (k.kondisi >= 80) {
        return k.hargaDasar;
    } else if (k.kondisi >= 50) {
        return (k.hargaDasar * 85) / 100;
    } else {
        return (k.hargaDasar * 70) / 100;
    }
}

void tampilKendaraan(adrParent P) {
    adrChild C;
    if (P == Nil) {
        cout << "Kategori tidak ditemukan." << endl;
    } else {
        C = P->firstChild;
        if (C == Nil) {
            cout << "   (Belum ada kendaraan)" << endl;
        } else {
            while (C != Nil) {
                cout << "   -> " << C->info.platNomor
                     << " | " << C->info.namaKendaraan
                     << " | Rp" << hitungHargaSewa(C->info) << "/hari"
                     << " | Kondisi: " << C->info.kondisi << "/100" << endl;
                C = C->next;
            }
        }
    }
}

void tampilSemuaData(ListParent L) {
    adrParent P = L.first;
    if (P == Nil) {
        cout << "Data rental masih kosong." << endl;
    } else {
        while (P != Nil) {
            cout << endl << "[" << P->info.idKategori << "] " << P->info.namaKategori << endl;
            tampilKendaraan(P);
            P = P->next;
        }
    }
}

int sewaKendaraan(adrParent P, string platNomor) {
    adrChild C = cariKendaraan(P, platNomor);
    if (C == Nil) {
        return 0;
    }

    C->info.kondisi = C->info.kondisi - 5;
    if (C->info.kondisi < 41) {
        hapusKendaraan(P, platNomor);
        return 2;
    }
    return 1;
}

void rekomendasiBudget(ListParent L, int budget) {
    bool ketemu = false;
    adrParent P = L.first;
    adrChild C;
    int tarif;

    cout << endl << "=== REKOMENDASI BUDGET <= Rp" << budget << "/hari ===" << endl;
    while (P != Nil) {
        C = P->firstChild;
        while (C != Nil) {
            tarif = hitungHargaSewa(C->info);
            if (tarif <= budget) {
                cout << "-> [" << P->info.namaKategori << "] "
                     << C->info.platNomor << " | " << C->info.namaKendaraan
                     << " | Rp" << tarif << "/hari"
                     << " | Kondisi: " << C->info.kondisi << "/100" << endl;
                ketemu = true;
            }
            C = C->next;
        }
        P = P->next;
    }

    if (!ketemu) {
        cout << "Tidak ada kendaraan yang sesuai dengan budget tersebut." << endl;
    }
}