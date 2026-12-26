# Sistem Pengelolaan Keuangan Pribadi

Aplikasi pengelolaan keuangan pribadi berbasis **Command Line Interface (CLI)** yang dibuat menggunakan C++. Program ini membantu mencatat pemasukan dan pengeluaran, mengelola aset, mengelompokkan transaksi berdasarkan kategori, menjadwalkan transaksi, serta mencatat transfer antar aset.

Proyek ini menggunakan berbagai konsep struktur data dan algoritma sebagai contoh implementasi pada pemrograman C++.

## Fitur

- Menambah, melihat, menghapus, dan membatalkan transaksi
- Menavigasi transaksi aktif ke transaksi berikutnya atau sebelumnya
- Menambah, melihat, memilih, dan menghapus aset
- Menghitung saldo per aset dan total saldo seluruh aset
- Mengelompokkan transaksi berdasarkan kategori
- Mencari transaksi berdasarkan kategori
- Menjadwalkan transaksi untuk diproses secara manual
- Menampilkan transaksi berdasarkan urutan ID
- Menampilkan dan mencari transaksi berdasarkan tanggal
- Melakukan transfer antar aset
- Melihat riwayat transfer dalam bentuk graph

## Struktur Data yang Digunakan

| Struktur Data | Implementasi |
|---|---|
| Doubly Circular Linked List | Penyimpanan dan navigasi transaksi serta aset |
| Queue | Penyimpanan transaksi terjadwal |
| Stack | Pembatalan transaksi terakhir |
| Hash Table | Penyimpanan dan pencarian kategori dengan collision handling |
| Binary Search Tree (BST) | Pengurutan dan pencarian transaksi berdasarkan tanggal |
| Graph | Riwayat transfer antar aset |
| Rekursi | Penghitungan total saldo seluruh aset |
| Bubble Sort | Pengurutan transaksi berdasarkan ID |

## Struktur Aset dan Transaksi

Program menyediakan aset default bernama `Tunai`. Setiap transaksi memiliki:

- ID
- Deskripsi
- Jumlah
- Tipe (`income` atau `expense`)
- Tanggal dengan format `YYYY-MM-DD`
- Kategori
- Aset yang terkait

Pada transfer, kategori transaksi otomatis dibuat dengan nama `Transfer to <nama aset tujuan>`.

> Data hanya tersimpan selama program berjalan. Menutup aplikasi akan menghapus seluruh data yang belum disimpan ke file.

## Persyaratan

- Sistem operasi Linux
- Compiler C++ dengan dukungan C++17
- `g++`

Pada beberapa distribusi, `g++` dapat dipasang dengan:

```bash
sudo apt install g++
```

## Cara Build

Masuk ke direktori proyek, lalu jalankan:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o main.out
```

## Cara Menjalankan

Setelah berhasil dibuild:

```bash
./main.out
```

Aplikasi hanya membersihkan layar melalui perintah `clear`, sehingga dijalankan paling baik pada terminal Linux.

## Menu Utama

| Nomor | Menu |
|---|---|
| 0 | Undo transaksi terakhir |
| 1 | Tambah transaksi |
| 2 | Lihat transaksi aktif |
| 3 | Hapus transaksi aktif |
| 4 | Pindah transaksi aktif |
| 5 | Tambah aset |
| 6 | Lihat aset aktif |
| 7 | Lihat semua aset dan saldo |
| 8 | Hapus aset aktif beserta transaksinya |
| 9 | Pindah aset aktif |
| 10 | Cari transaksi berdasarkan kategori |
| 11 | Jadwalkan transaksi |
| 12 | Selesaikan transaksi terjadwal paling awal |
| 13 | Tampilkan isi hash table kategori |
| 14 | Tampilkan seluruh transaksi berdasarkan ID |
| 15 | Tampilkan seluruh transaksi berdasarkan tanggal |
| 16 | Cari transaksi berdasarkan tanggal |
| 17 | Transfer antar aset |
| 18 | Tampilkan riwayat transfer |
| 19 | Keluar |

## Contoh Alur Penggunaan

1. Jalankan program.
2. Gunakan menu `5` untuk menambah aset, misalnya `Bank`.
3. Gunakan menu `9` untuk memilih aset aktif.
4. Gunakan menu `1` untuk menambah transaksi:
   - Pilih tipe pemasukan atau pengeluaran
   - Masukkan deskripsi
   - Masukkan jumlah
   - Masukkan nama kategori
   - Masukkan tanggal dengan format `YYYY-MM-DD`
5. Gunakan menu `7` untuk melihat saldo semua aset.
6. Gunakan menu `17` untuk mentransfer uang dari aset aktif ke aset tujuan.

## Build dengan VS Code

Konfigurasi task VS Code sudah tersedia pada [`.vscode/tasks.json`](.vscode/tasks.json). Tekan:

- `Ctrl + Shift + B` untuk menjalankan build default
- Pilih task `C/C++: g++-13 build active file` jika tersedia compiler `g++-13`


## Catatan Pengembangan

- Tidak terdapat penyimpanan permanen atau database.
- Input berupa integer untuk pemilihan menu dan string untuk nama/kategori/tanggal.
- Tanggal sebaiknya menggunakan format `YYYY-MM-DD` agar pencarian dan pengurutan BST bekerja konsisten.
- Program menggunakan pointer secara manual, sehingga penambahan atau penghapusan node perlu menjaga relasi linked list, BST, dan graph.
