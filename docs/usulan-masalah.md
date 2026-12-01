# Usulan Masalah: Sistem Operator Warnet

## 1. Latar Belakang & Konteks Pengguna

* **Pengguna Utama:** Operator Warnet.
* **Konteks Operasional** Warnet dengan sistem operator manual.

## 2. Rumusan Masalah

Operator warnet sering memantau pc secara langsung dan mengatur waktu unit pc dengan timer fisik, hal ini sangat tidak efisien.

## 3. Solusi yang Diusulkan

Membangun **aplikasi berbasis terminal (CLI)** menggunakan bahasa pemrograman (C) yang ringan, cepat, dan mudah dioperasikan melalui keyboard. Aplikasi ini berfungsi untuk mencatat transaksi pembelian paket, menghitung estimasi waktu selesai, mengurutkan prioritas bilik yang waktunya segera habis, serta mencari status pelanggan atau nomor PC secara instan.

## 4. Batasan Sistem

* Sistem **hanya** melakukan operasi perhitungan dan perkiraan, jadi data yang ada tidak sepenuhnya sesuai dengan keadaan yang sebenarnya.
* Penyimpanan data bersifat sementara di memori utama (*in-memory* menggunakan *Array/Slice of Struct*) selama program berjalan, **tanpa menggunakan database** eksternal maupun koneksi jaringan (*client-server*).

## 5. Rencana Struktur Data & Algoritma

### A. Rencana Atribut `Struct`

| Nama Atribut    | Tipe Data | Keterangan                                                |
|:----------------| :---------| :---------------------------------------------------------|
| `nomorPc`       | `int`     | Nomor identitas bilik komputer (contoh: 1 - 20)           |
| `namaPenyewa`   | `char`    | Nama atau inisial penyewa bilik                           |
| `durasiTotal`   | `int`     | Total durasi paket yang dibeli (dalam satuan menit)       |
| `durasiTerpakai`| `string`  | Durasi yang terpakai dari paket waktu yang dibeli         |
| `totalbiaya`    | `int`     | Total tarif yang harus dibayar berdasarkan paket          |
| `statusAktif`   | `enum`    | Penanda status (KOSONG, AKTIF, HAMPIR  dan WAKTU HABIS)   |

### B. Rencana `Sorting`

1. **Berdasarkan sisa durasi / `durasiTotal - durasiTerpakai` (Ascending):** Membantu operator mengetahui bilik mana yang durasi waktunya mau habis.
2. **Berdasarkan `nomorPC` (Ascending):** Menampilkan daftar seluruh bilik secara berurutan untuk memudahkan pengecekan kondisi fisik komputer.

### C. Rencana `Searching` (Pencarian)

1. **Pencarian Berdasarkan `nomorPC` (Binary Search):** Memungkinkan operator mengecek detail durasi dan biaya pada nomor bilik tertentu secara cepat.
2. **Pencarian Berdasarkan `namaPelanggan` (Sequential Search):** Memudahkan operator saat ada pelanggan yang ingin menambah durasi (*extend* paket) dengan menyebutkan namanya.
