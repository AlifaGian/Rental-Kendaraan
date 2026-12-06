# 🚗 Rental-Kendaraan

> **Tugas Besar Struktur Data 2026** — Sistem Manajemen Armada & Penyewaan Kendaraan berbasis **Multi Linked List (1-to-N)** dalam bahasa C++.

---

## 📖 Deskripsi Aplikasi

**Rental-Knedaraan** adalah aplikasi konsol yang dirancang untuk mengelola data armada rental kendaraan secara terstruktur dan dinamis. Dengan menerapkan struktur data **Multi Linked List (MLL) berelasi 1-to-N**, sistem ini memisahkan pengelompokan armada menjadi dua tingkat hierarki:

* **Parent List (`Kategori`):** Menyimpan jenis atau kategori kendaraan (seperti *Mobil MPV*, *Motor Matic*, dan *Mobil SUV*).
* **Child List (`Kendaraan`):** Menyimpan daftar unit kendaraan spesifik yang terhubung langsung di bawah masing-masing kategori (meliputi *Plat Nomor*, *Nama Kendaraan*, dan *Tarif Sewa*).

Pendekatan ini memastikan proses penambahan, pencarian, penayangan, hingga penghapusan data kategori maupun unit kendaraan berjalan efisien tanpa batasan ukuran array statis.

---

## ⚙️ 9 Fungsi Utama Multi Linked List

Berikut adalah sembilan operasi inti yang menggerakkan struktur data pada aplikasi ini:

### 🟦 Operasi Parent List (Kategori Kendaraan)
1. **`insertParent(L, P)`**
   Menambahkan node kategori kendaraan baru ke dalam *Parent List* setelah memastikan tidak terjadi duplikasi ID Kategori.
2. **`deleteParent(L, idKategori)`**
   Menghapus kategori tertentu dari *Parent List* sekaligus membersihkan seluruh node *child* (unit kendaraan) yang bernaung di bawahnya agar terhindar dari *memory leak*.
3. **`findParent(L, idKategori)`**
   Menelusuri *Parent List* secara sekuensial untuk mencari dan mengembalikan alamat memori kategori berdasarkan `idKategori`.
4. **`printParent(L)`**
   Menampilkan seluruh daftar kategori kendaraan yang saat ini terdaftar di dalam sistem.

### 🟩 Operasi Child List (Unit Kendaraan)
5. **`insertChild(P, C)`**
   Menyambungkan node unit kendaraan baru ke dalam *Child List* milik kategori (`Parent`) tertentu dengan validasi plat nomor unik.
6. **`deleteChild(P, platNomor)`**
   Melepaskan ikatan pointer dan menghapus satu unit kendaraan tertentu berdasarkan plat nomor dari kategori tempatnya terdaftar.
7. **`findChild(P, platNomor)`**
   Menelusuri *Child List* pada suatu kategori untuk menemukan dan mengembalikan alamat node kendaraan berdasarkan `platNomor`.
8. **`printChild(P)`**
   Menampilkan rincian seluruh unit kendaraan (plat nomor, nama unit, dan harga sewa) yang dimiliki oleh satu kategori spesifik.

### 🟨 Operasi Traversal Menyeluruh
9. **`printAll(L)`**
   Melakukan penelusuran bersarang (*nested traversal*) untuk mencetak keseluruhan hierarki data—mulai dari setiap kategori (*Parent*) beserta seluruh daftar unit kendaraan (*Child*) di dalamnya secara lengkap.
