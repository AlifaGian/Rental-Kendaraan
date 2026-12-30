#include "../header/rental.h"

void inisialisasiRental(ListParent &L) {
    L.first = nullptr;
}

adrParent buatKategori(string idKategori, string namaKategori) {
    adrParent P = new ElmParent;
    P->info.idKategori = idKategori;
    P->info.namaKategori = namaKategori;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

void tambahKategori(ListParent &L, adrParent P) {
    if (cariKategori(L, P->info.idKategori) != nullptr) {
        cout << "Gagal: ID Kategori sudah ada." << endl;
    } else {
        P->next = L.first;
        L.first = P;
    }
}

adrParent cariKategori(ListParent L, string idKategori) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.idKategori == idKategori) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void hapusKategori(ListParent &L, string idKategori) {
    adrParent P = L.first;
    adrParent Q = nullptr;
    adrChild temp;

    while (P != nullptr && P->info.idKategori != idKategori) {
        Q = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
    } else {
        while (P->firstChild != nullptr) {
            temp = P->firstChild;
            P->firstChild = temp->next;
        }

        if (Q == nullptr) {
            L.first = P->next;
        } else {
            Q->next = P->next;
        }

        cout << "Kategori " << P->info.namaKategori << " berhasil dihapus." << endl;
    }
}

void tampilKategori(ListParent L) {
    adrParent P = L.first;
    if (P == nullptr) {
        cout << "Data kategori kosong." << endl;
    } else {
        while (P != nullptr) {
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
    C->next = nullptr;
    return C;
}


void tambahKendaraan(adrParent P, adrChild C) {
    if (P == nullptr || cariKendaraan(P, C->info.platNomor) != nullptr) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat." << endl;
    } else {
        C->next = P->firstChild;
        P->firstChild = C;
    }
}

adrChild cariKendaraan(adrParent P, string platNomor) {
    if (P == nullptr) {
        return nullptr;
    }
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.platNomor == platNomor) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void hapusKendaraan(adrParent P, string platNomor) {
    adrChild C, Q;

    if (P == nullptr || P->firstChild == nullptr) {
        cout << "Data kendaraan kosong." << endl;
    } else {
        C = P->firstChild;
        Q = nullptr;
        while (C != nullptr && C->info.platNomor != platNomor) {
            Q = C;
            C = C->next;
        }

        if (C == nullptr) {
            cout << "Kendaraan tidak ditemukan." << endl;
        } else {
            if (Q == nullptr) {
                P->firstChild = C->next;
            } else {
                Q->next = C->next;
            }
            cout << "Kendaraan " << C->info.namaKendaraan << " berhasil dihapus." << endl;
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
    if (P == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
    } else {
        C = P->firstChild;
        if (C == nullptr) {
            cout << "   (Belum ada kendaraan)" << endl;
        } else {
            while (C != nullptr) {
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
    if (P == nullptr) {
        cout << "Data rental masih kosong." << endl;
    } else {
        while (P != nullptr) {
            cout << endl << "[" << P->info.idKategori << "] " << P->info.namaKategori << endl;
            tampilKendaraan(P);
            P = P->next;
        }
    }
}

int sewaKendaraan(adrParent P, string platNomor) {
    adrChild C = cariKendaraan(P, platNomor);
    if (C == nullptr) {
        return 0;
    }

    C->info.kondisi = C->info.kondisi - 5;
    if (C->info.kondisi < 41) {
        hapusKendaraan(P, platNomor);
        return 2;
    }
    return 1;
}

void paketSewa(ListParent L, string platDipilih[], int unitValid, int durasi) {
    int totalAwal = 0;

    cout << endl << "=== RINCIAN SIMULASI PAKET SEWA ===" << endl;
    for (int i = 0; i < unitValid; i++) {
        adrParent P = L.first;
        adrChild C = nullptr;
        while (P != nullptr && C == nullptr) {
            C = cariKendaraan(P, platDipilih[i]);
            if (C == nullptr) {
                P = P->next;
            }
        }
        int tarif = hitungHargaSewa(C->info);
        int subtotal = tarif * durasi;
        totalAwal += subtotal;
        cout << "-> [" << P->info.namaKategori << "] " << C->info.namaKendaraan
             << " | Rp" << tarif << "/hari x " << durasi
             << " hari = Rp" << subtotal << endl;
    }

    int diskonDurasi = 0;
    int diskonUnit = 0;

    if (durasi >= 3) {
        diskonDurasi = 10;
    }
    
    if (unitValid >= 2) {
        diskonUnit = 15;
    }

    int totalPersen = diskonDurasi + diskonUnit;
    int potongan = (totalAwal * totalPersen) / 100;
    int totalAkhir = totalAwal - potongan;

    cout << endl << "=== RINGKASAN BIAYA ===" << endl;
    cout << "Total Unit Valid     : " << unitValid << " unit" << endl;
    cout << "Lama Sewa            : " << durasi << " hari" << endl;
    cout << "Total Sebelum Diskon : Rp" << totalAwal << endl;
    cout << "Diskon Durasi (>=3h) : " << diskonDurasi << "%" << endl;
    cout << "Diskon Unit (>=2u)   : " << diskonUnit << "%" << endl;
    cout << "Total Potongan (" << totalPersen << "%) : Rp" << potongan << endl;
    cout << "Total Biaya Akhir    : Rp" << totalAkhir << endl;
}