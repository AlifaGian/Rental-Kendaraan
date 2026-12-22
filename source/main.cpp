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
    int pilih, harga, kondisi, budget, bayar, kondisiSesudah, s;
    string idKat, namaKat, plat, namaKend, nama;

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
             << "11. Rekomendasi Berdasarkan Budget" << endl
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
                if (P != Nil) {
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
                if (P == Nil) {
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
                if (P == Nil) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang dicari: ";
                    cin >> plat;
                    C = cariKendaraan(P, plat);
                    if (C != Nil) {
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
                if (P == Nil) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang dihapus: ";
                    cin >> plat;
                    hapusKendaraan(P, plat);
                }
                break;

            case 10:
                P = pilihKategori(L);
                if (P == Nil) {
                    cout << "Kategori tidak ditemukan." << endl;
                } else {
                    cout << "Plat Nomor yang disewa: ";
                    cin >> plat;
                    C = cariKendaraan(P, plat);
                    if (C == Nil) {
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
                cout << "Masukkan budget maksimal/hari: Rp";
                cin >> budget;
                rekomendasiBudget(L, budget);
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