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

void dealokasiKategori(adrParent P) {
    delete P;
}

void tambahKategori(ListParent &L, adrParent P) {
    if (cariKategori(L, P->info.idKategori) != nullptr) {
        cout << "Gagal: ID Kategori sudah ada." << endl;
        dealokasiKategori(P);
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
    adrParent prev = nullptr;
    adrChild temp;

    while (P != nullptr && P->info.idKategori != idKategori) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
    } else {
        while (P->firstChild != nullptr) {
            temp = P->firstChild;
            P->firstChild = temp->next;
            dealokasiKendaraan(temp);
        }

        if (prev == nullptr) {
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

void dealokasiKendaraan(adrChild C) {
    delete C;
}

void tambahKendaraan(adrParent P, adrChild C) {
    if (P == nullptr || cariKendaraan(P, C->info.platNomor) != nullptr) {
        cout << "Gagal: Kategori tidak ada atau plat nomor duplikat." << endl;
        dealokasiKendaraan(C);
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
    adrChild C, prev;

    if (P == nullptr || P->firstChild == nullptr) {
        cout << "Data kendaraan kosong." << endl;
    } else {
        C = P->firstChild;
        prev = nullptr;
        while (C != nullptr && C->info.platNomor != platNomor) {
            prev = C;
            C = C->next;
        }

        if (C == nullptr) {
            cout << "Kendaraan tidak ditemukan." << endl;
        } else {
            if (prev == nullptr) {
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

void paketSewa(ListParent L) {
    int jumlahUnit, durasi, i, j, percobaan, tarif, subtotal, totalAwal, unitValid, totalKendaraan;
    int diskonDurasi, diskonUnit, totalPersen, potongan, totalAkhir;
    string plat;
    string platDipilih[100];
    bool sudahDipilih, valid;
    adrParent P;
    adrChild C;

    totalKendaraan = 0;
    P = L.first;
    while (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            totalKendaraan++;
            C = C->next;
        }
        P = P->next;
    }

    if (L.first == nullptr || totalKendaraan == 0) {
        cout << "Data rental masih kosong." << endl;
    } else {
        cout << "Jumlah unit yang ingin disewa : ";
        cin >> jumlahUnit;
        cout << "Lama sewa (hari)              : ";
        cin >> durasi;

        if (jumlahUnit <= 0 || durasi <= 0) {
            cout << "Jumlah unit dan lama sewa harus lebih dari 0." << endl;
        } else if (jumlahUnit > totalKendaraan) {
            cout << "Jumlah unit melebihi total kendaraan yang tersedia (" << totalKendaraan << " unit)." << endl;
        } else {
            totalAwal = 0;
            unitValid = 0;

            cout << endl << "=== RINCIAN SIMULASI PAKET SEWA ===" << endl;
            for (i = 1; i <= jumlahUnit; i++) {
                percobaan = 0;
                valid = false;
                C = nullptr;

                while (percobaan < 3 && !valid) {
                    if (percobaan == 0) {
                        cout << "Plat Nomor unit ke-" << i << " : ";
                    } else {
                        cout << "Masukkan ulang Plat Nomor unit ke-" << i << " (percobaan " << percobaan + 1 << "/3) : ";
                    }
                    cin >> plat;

                    sudahDipilih = false;
                    for (j = 0; j < unitValid; j++) {
                        if (platDipilih[j] == plat) {
                            sudahDipilih = true;
                        }
                    }

                    if (sudahDipilih) {
                        percobaan++;
                        if (percobaan < 3) {
                            cout << "-> Plat " << plat << " sudah dipilih sebelumnya. Silakan masukkan plat lain." << endl;
                        } else {
                            cout << "-> Input tidak valid 3 kali. Unit ke-" << i << " tidak dimasukkan ke paket." << endl;
                        }
                    } else {
                        P = L.first;
                        C = nullptr;
                        while (P != nullptr && C == nullptr) {
                            C = cariKendaraan(P, plat);
                            if (C == nullptr) {
                                P = P->next;
                            }
                        }

                        if (C == nullptr) {
                            percobaan++;
                            if (percobaan < 3) {
                                cout << "-> Plat " << plat << " tidak ditemukan. Silakan coba lagi." << endl;
                            } else {
                                cout << "-> Input tidak valid 3 kali. Unit ke-" << i << " tidak dimasukkan ke paket." << endl;
                            }
                        } else {
                            valid = true;
                        }
                    }
                }

                if (valid) {
                    platDipilih[unitValid] = plat;
                    tarif = hitungHargaSewa(C->info);
                    subtotal = tarif * durasi;
                    totalAwal = totalAwal + subtotal;
                    unitValid++;
                    cout << "-> [" << P->info.namaKategori << "] " << C->info.namaKendaraan
                         << " | Rp" << tarif << "/hari x " << durasi
                         << " hari = Rp" << subtotal << endl;
                }
            }

            if (unitValid == 0) {
                cout << endl << "Tidak ada kendaraan valid yang dipilih." << endl;
            } else {
                diskonDurasi = 0;
                diskonUnit = 0;

                if (durasi >= 3) {
                    diskonDurasi = 10;
                }
                if (unitValid >= 2) {
                    diskonUnit = 15;
                }

                totalPersen = diskonDurasi + diskonUnit;
                potongan = (totalAwal * totalPersen) / 100;
                totalAkhir = totalAwal - potongan;

                cout << endl << "=== RINGKASAN BIAYA ===" << endl;
                cout << "Total Unit Valid     : " << unitValid << " unit" << endl;
                cout << "Lama Sewa            : " << durasi << " hari" << endl;
                cout << "Total Sebelum Diskon : Rp" << totalAwal << endl;
                cout << "Diskon Durasi (>=3h) : " << diskonDurasi << "%" << endl;
                cout << "Diskon Unit (>=2u)   : " << diskonUnit << "%" << endl;
                cout << "Total Potongan (" << totalPersen << "%) : Rp" << potongan << endl;
                cout << "Total Biaya Akhir    : Rp" << totalAkhir << endl;
            }
        }
    }
}