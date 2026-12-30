#include <iostream>
#include "../header/rental.h"

using namespace std;

adrParent pilihKategori(ListParent L) {
    string idKat;
    cout << "Masukkan ID Kategori: ";
    cin >> idKat;
    return cariKategori(L, idKat);
}

int main() {
    ListParent L;
    adrParent k1, k2, k3, P;
    adrChild C;
    int pilih, harga, kondisi, bayar, kondisiSesudah, s;
    string idKat, namaKat, plat, namaKend, nama;
    int jumlahUnit, durasi, totalKendaraan, unitValid, percobaan;
    string platDipilih[100];
    bool sudahDipilih, valid;

    inisialisasiRental(L);

    k1 = buatKategori("K01", "Mobil_MPV");
    k2 = buatKategori("K02", "Motor_Matic");
    k3 = buatKategori("K03", "Mobil_SUV");

    tambahKategori(L, k1);
    tambahKategori(L, k2);
    tambahKategori(L, k3);

    tambahKendaraan(k1, buatKendaraan("D_1234_ABC", "Toyota_Avanza", 350000, 90));
    tambahKendaraan(k1, buatKendaraan("D_4321_XYZ", "Toyota_Innova", 550000, 75));
    tambahKendaraan(k2, buatKendaraan("D_5511_VSP", "Vespa_Sprint_150", 150000, 60));
    tambahKendaraan(k2, buatKendaraan("D_6622_NMX", "Yamaha_NMAX", 120000, 85));
    tambahKendaraan(k3, buatKendaraan("D_7788_SUV", "Mitsubishi_Pajero", 850000, 95));
    tambahKendaraan(k3, buatKendaraan("D_9900_FRT", "Toyota_Fortuner", 800000, 45));

    do {
        cout << endl << "=== RENTAL KENDARAAN ===" << endl
             << "1.  Tampilkan Seluruh Data" << endl
             << "2.  Tampilkan Kategori" << endl
             << "3.  Tambah Kategori" << endl
             << "4.  Cari Kategori" << endl
             << "5.  Hapus Kategori" << endl
             << "6.  Tambah Kendaraan" << endl
             << "7.  Tampilkan Kendaraan" << endl
             << "8.  Cari Kendaraan" << endl
             << "9.  Hapus Kendaraan" << endl
             << "10. Sewa Kendaraan" << endl
             << "11. Paket Sewa" << endl
             << "0.  Keluar" << endl
             << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                tampilSemuaData(L);
                break;

            case 2:
                tampilKategori(L);
                break;

            case 3:
                cout << "ID Kategori   : ";
                cin >> idKat;
                cout << "Nama Kategori : ";
                cin >> namaKat;
                tambahKategori(L, buatKategori(idKat, namaKat));
                break;

            case 4:
                P = pilihKategori(L);
                if (P != nullptr) {
                    cout << "Ditemukan: [" << P->info.idKategori << "] " << P->info.namaKategori << endl;
                } else {
                    cout << "Kategori tidak ditemukan." << endl;
                }
                break;

            case 5:
                cout << "ID Kategori yang dihapus: ";
                cin >> idKat;
                hapusKategori(L, idKat);
                break;

            case 6:
                P = pilihKategori(L);
                if (P == nullptr) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor       : ";
                    cin >> plat;
                    cout << "Nama Kendaraan   : ";
                    cin >> namaKend;
                    cout << "Harga Dasar/Hari : ";
                    cin >> harga;
                    cout << "Kondisi (41-100) : ";
                    cin >> kondisi;
                    if (kondisi <= 40 || kondisi > 100) {
                        cout << "Kondisi harus 41-100." << endl;
                    } else {
                        tambahKendaraan(P, buatKendaraan(plat, namaKend, harga, kondisi));
                    }
                }
                break;

            case 7:
                tampilKendaraan(pilihKategori(L));
                break;

            case 8:
                P = pilihKategori(L);
                if (P == nullptr) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang dicari: ";
                    cin >> plat;
                    C = cariKendaraan(P, plat);
                    if (C != nullptr) {
                        cout << "Ditemukan: " << C->info.platNomor
                             << " | " << C->info.namaKendaraan
                             << " | Rp" << hitungHargaSewa(C->info) << "/hari"
                             << " | Kondisi: " << C->info.kondisi << "/100" << endl;
                    } else {
                        cout << "Kendaraan tidak ditemukan." << endl;
                    }
                }
                break;

            case 9:
                P = pilihKategori(L);
                if (P == nullptr) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang dihapus: ";
                    cin >> plat;
                    hapusKendaraan(P, plat);
                }
                break;

            case 10:
                P = pilihKategori(L);
                if (P == nullptr) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang disewa: ";
                    cin >> plat;
                    C = cariKendaraan(P, plat);
                    if (C == nullptr) {
                        cout << "Kendaraan tidak ditemukan." << endl;
                    } else {
                        nama = C->info.namaKendaraan;
                        bayar = hitungHargaSewa(C->info);
                        kondisiSesudah = C->info.kondisi - 5;
                        cout << endl;
                        s = sewaKendaraan(P, plat);

                        cout << nama << " disewa." << endl;
                        cout << "Tarif: Rp" << bayar << "/hari" << endl;
                        cout << endl << "kondisi [" << kondisiSesudah << "/100]" << endl;
                        if (s == 2) {
                            cout << endl << nama << " tidak layak disewakan lagi karena kondisi dibawah 41, dikeluarkan dari daftar." << endl;
                        }
                    }
                }
                break;

            case 11:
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
                        unitValid = 0;
                        for (int i = 1; i <= jumlahUnit; i++) {
                            percobaan = 0;
                            valid = false;

                            while (percobaan < 3 && !valid) {
                                if (percobaan == 0) {
                                    cout << "Plat Nomor unit ke-" << i << " : ";
                                } else {
                                    cout << "Masukkan ulang Plat Nomor unit ke-" << i << " (percobaan " << percobaan + 1 << "/3) : ";
                                }
                                cin >> plat;

                                sudahDipilih = false;
                                for (int j = 0; j < unitValid; j++) {
                                    if (platDipilih[j] == plat) {
                                        sudahDipilih = true;
                                    }
                                }

                                if (sudahDipilih) {
                                    percobaan++;
                                    cout << "-> Plat " << plat << " sudah dipilih sebelumnya. ";
                                    if (percobaan < 3) {
                                        cout << "Silakan masukkan plat lain." << endl;
                                    } else {
                                        cout << "Gagal 3 kali, unit dilewati." << endl;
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
                                        cout << "-> Plat " << plat << " tidak ditemukan. ";
                                        if (percobaan < 3) {
                                            cout << "Silakan coba lagi." << endl;
                                        } else {
                                            cout << "Gagal 3 kali, unit dilewati." << endl;
                                        }
                                    } else {
                                        valid = true;
                                    }
                                }
                            }

                            if (valid) {
                                platDipilih[unitValid] = plat;
                                unitValid++;
                            }
                        }

                        if (unitValid == 0) {
                            cout << endl << "Tidak ada kendaraan valid yang dipilih." << endl;
                        } else {
                            paketSewa(L, platDipilih, unitValid, durasi);
                        }
                    }
                }
                break;

            case 0:
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
                break;
        }
    } while (pilih != 0);

    return 0;
}