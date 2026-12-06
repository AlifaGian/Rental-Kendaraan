#include "../header/rental.h"

adrParent cariKategori(ListParent L) {
    string idKat;
    cout << "Masukkan ID Kategori: ";
    cin >> idKat;
    return findParent(L, idKat);
}

int main() {
    ListParent L;
    createList(L);

    adrParent k1 = createParent("K01", "Mobil MPV");
    adrParent k2 = createParent("K02", "Motor Matic");
    adrParent k3 = createParent("K03", "Mobil SUV");

    insertParent(L, k1);
    insertParent(L, k2);
    insertParent(L, k3);

    insertChild(k1, createChild("D_1234_ABC", "Toyota_Avanza", 350000, 90));
    insertChild(k1, createChild("D_4321_XYZ", "Toyota_Innova", 550000, 75));
    insertChild(k2, createChild("D_5511_VSP", "Vespa_Sprint_150", 150000, 60));
    insertChild(k2, createChild("D_6622_NMX", "Yamaha_NMAX", 120000, 85));
    insertChild(k3, createChild("D_7788_SUV", "Mitsubishi_Pajero", 850000, 95));
    insertChild(k3, createChild("D_9900_FRT", "Toyota_Fortuner", 800000, 45));

    int pilih, harga, kondisi;
    string idKat, namaKat, plat, namaKend;
    adrParent P;

    do {
        cout << endl << "=== RENTAL KENDARAAN ===" << endl
             << "1. Tampilkan Seluruh Data" << endl
             << "2. Tampilkan Kategori" << endl
             << "3. Tambah Kategori" << endl
             << "4. Cari Kategori" << endl
             << "5. Hapus Kategori" << endl
             << "6. Tambah Kendaraan" << endl
             << "7. Tampikan Kendaraan" << endl
             << "8. Hapus Kendaraan" << endl
             << "9. Sewa Kendaraan" << endl
             << "0. Keluar" << endl
             << "Pilih: ";

        cin >> pilih;

        if (pilih == 1) {
            printAll(L);

        } else if (pilih == 2) {
            printParent(L);

        } else if (pilih == 3) {
            cout << "ID Kategori   : "; cin >> idKat;
            cout << "Nama Kategori : "; cin >> namaKat;

            insertParent(L, createParent(idKat, namaKat));

        } else if (pilih == 4) {
            P = cariKategori(L);

            if (P != nullptr) 
                cout << "Ditemukan: [" << P->info.idKategori << "] " << P->info.namaKategori << endl;
            else 
                cout << "Kategori tidak ditemukan." << endl;

        } else if (pilih == 5) {
            cout << "ID Kategori yang dihapus: "; 
            cin >> idKat;

            deleteParent(L, idKat);

        } else if (pilih == 6) {
            P = cariKategori(L);

            if (P == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;

            } else {
                cout << "Plat Nomor     : "; cin >> plat;
                cout << "Nama Kendaraan : "; cin >> namaKend;
                cout << "Harga Dasar/Hari : "; cin >> harga;
                cout << "Kondisi (41-100) : "; cin >> kondisi;
                if (kondisi <= 40 || kondisi > 100)
                    cout << "Kondisi harus 41-100." << endl;
                else
                    insertChild(P, createChild(plat, namaKend, harga, kondisi));
            }

        } else if (pilih == 7) {
            printChild(cariKategori(L));

        } else if (pilih == 8) {
            P = cariKategori(L);

            if (P == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;
            } else {
                cout << "Plat Nomor yang dihapus: "; cin >> plat;
                deleteChild(P, plat);
            }

        } else if (pilih == 9) {
            P = cariKategori(L);

            if (P == nullptr) {
                cout << "Kategori tidak ditemukan." << endl;

            } else {
                cout << "Plat Nomor yang disewa: "; cin >> plat;
                adrChild C = findChild(P, plat);
                if (C == nullptr) {
                    cout << "Kendaraan tidak ditemukan." << endl;

                } else {
                    string nama = C->info.namaKendaraan;

                    int bayar = hargaSaatIni(C->info);
                    int kondisiSesudah = C->info.kondisi - 5;
                    cout << endl;
                    int s = sewaKendaraan(P, plat);
                    
                    cout << nama << " disewa." << endl; 
                    cout << "Tarif: Rp" << bayar << "/hari" << endl;
                    cout << endl << "kondisi [" << kondisiSesudah << "/100]" << endl;
                    if (s == 2) cout << endl << nama << " tidak layak disewakan lagi karena kondisi dibawah 41, dikeluarkan dari daftar." << endl;
                }
            }
        }
    } while (pilih != 0);

    return 0;
}