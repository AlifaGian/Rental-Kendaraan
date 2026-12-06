#include "../header/rental.h"

adrParent cariKategori(ListParent L) {
    string idKat;
    cout << "Masukkan ID Kategori: ";
    getline(cin, idKat);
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

    insertChild(k1, createChild("D 1234 ABC", "Toyota Avanza", 350000));
    insertChild(k1, createChild("D 4321 XYZ", "Toyota Innova", 550000));
    insertChild(k2, createChild("D 5511 VSP", "Vespa Sprint 150", 150000));
    insertChild(k2, createChild("D 6622 NMX", "Yamaha NMAX", 120000));
    insertChild(k3, createChild("D 7788 SUV", "Mitsubishi Pajero", 850000));
    insertChild(k3, createChild("D 9900 FRT", "Toyota Fortuner", 800000));

    int pilih, harga;
    string idKat, namaKat, plat, namaKend;
    adrParent P;

    do {
        cout << "\n=== RENTAL KENDARAAN ===\n"
             << "1. Tampilkan Seluruh Data\n"
             << "2. Tampilkan Kategori\n"
             << "3. Tambah Kategori\n"
             << "4. Cari Kategori\n"
             << "5. Hapus Kategori\n"
             << "6. Tambah Kendaraan\n"
             << "7. Tampikan Kendaraan\n"
             << "8. Hapus Kendaraan\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilih;
        cin.ignore();

        if (pilih == 1) {
            printAll(L);
        } else if (pilih == 2) {
            printParent(L);
        } else if (pilih == 3) {
            cout << "ID Kategori   : "; getline(cin, idKat);
            cout << "Nama Kategori : "; getline(cin, namaKat);
            insertParent(L, createParent(idKat, namaKat));
        } else if (pilih == 4) {
            P = cariKategori(L);
            if (P != nullptr) cout << "Ditemukan: [" << P->info.idKategori << "] " << P->info.namaKategori << "\n";
            else cout << "Kategori tidak ditemukan.\n";
        } else if (pilih == 5) {
            cout << "ID Kategori yang dihapus: "; getline(cin, idKat);
            deleteParent(L, idKat);
        } else if (pilih == 6) {
            P = cariKategori(L);
            if (P == nullptr) {
                cout << "Kategori tidak ditemukan.\n";
            } else {
                cout << "Plat Nomor     : "; getline(cin, plat);
                cout << "Nama Kendaraan : "; getline(cin, namaKend);
                cout << "Harga/Hari     : "; cin >> harga; cin.ignore();
                insertChild(P, createChild(plat, namaKend, harga));
            }
        } else if (pilih == 7) {
            printChild(cariKategori(L));
        } else if (pilih == 8) {
            P = cariKategori(L);
            if (P == nullptr) {
                cout << "Kategori tidak ditemukan.\n";
            } else {
                cout << "Plat Nomor yang dihapus: "; getline(cin, plat);
                deleteChild(P, plat);
            }
        }
    } while (pilih != 0);

    return 0;
}