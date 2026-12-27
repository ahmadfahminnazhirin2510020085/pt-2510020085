# Rancangan Top-Down: Stok Toko Ayam Panggang

**Nama:** Ahad Fahmin Nazhirin  
**NPM:** 2510020085  
**Kelas:** 3A SI NRBJB  
**Mata Kuliah:** Pemrograman Terstruktur  
**Pertemuan:** 11  
**Tema:** Stok Toko Ayam Panggang

## 1. Masalah dan Pengguna

Pemilik toko membutuhkan program untuk membantu mengelola persediaan barang agar jumlah stok dapat diketahui dengan mudah. Pencatatan stok secara manual dapat menyebabkan kesalahan dalam menghitung persediaan barang.

Program Stok Toko Ayam Panggang digunakan untuk menyimpan nama barang, harga, dan jumlah stok. Pengguna dapat melihat stok barang, menambah stok, mengurangi stok ketika barang terjual, serta memeriksa barang yang hampir habis.

Pengguna program adalah pemilik atau penjaga toko yang menggunakan satu komputer melalui terminal.

## 2. Data yang Disimpan (Larik Sejajar)

Kapasitas maksimal penyimpanan adalah 50 barang. Setiap larik menggunakan indeks yang sama untuk menunjukkan data barang yang sama.

 **nama[KAPASITAS]** bertipe `string`, digunakan untuk menyimpan nama barang. Data tidak berubah selama program berjalan.
 **stok[KAPASITAS]** bertipe `int`, digunakan untuk menyimpan jumlah persediaan barang. Data dapat bertambah atau berkurang.
 **harga[KAPASITAS]** bertipe `int`, digunakan untuk menyimpan harga barang dalam rupiah. Data tidak berubah selama program berjalan.
 **jumlah** bertipe `int`, digunakan untuk menyimpan jumlah barang yang tersimpan.

**Data awal:**
 Nama barang: Ayam Panggang
 Stok awal: 30 pcs
 Harga: Rp25.000
 Kapasitas: 50 barang

## 3. Bagan Hierarki

```text
main
├── tampilkanMenu
├── bacaAngka
├── lihatStok
├── tambahStok
│   ├── cariBarang
│   └── bacaAngka
├── kurangiStok
│   ├── cariBarang
│   └── bacaAngka
└── cekStokHampirHabis
```

## 4. Fungsi dan Tugas

**main()**
- Tugas: Mengatur menu utama dan pemanggilan fungsi sesuai pilihan pengguna.
- Parameter: Larik nama, stok, harga, dan jumlah.
- Mengembalikan: `int`.
- Tahap: 1.

**tampilkanMenu()**
- Tugas: Menampilkan pilihan menu program.
- Parameter: Tidak ada.
- Mengembalikan: `void`.
- Tahap: 2.

**bacaAngka(pesan)**
- Tugas: Membaca input bilangan bulat dan menangani input yang salah.
- Parameter: `string pesan`.
- Mengembalikan: `int`.
- Tahap: 2.

**lihatStok(nama, stok, harga, jumlah)**
- Tugas: Menampilkan daftar nama barang, stok, dan harga.
- Parameter: Nama, stok, harga, dan jumlah; larik hanya dibaca (`const`).
- Mengembalikan: `void`.
- Tahap: 2.

**tambahStok(nama, stok, jumlah)**
- Tugas: Menambahkan jumlah persediaan barang.
- Parameter: Nama (`const`), stok, dan jumlah.
- Mengembalikan: `void`.
- Tahap: 3.

**kurangiStok(nama, stok, jumlah)**
- Tugas: Mengurangi jumlah persediaan barang.
- Parameter: Nama (`const`), stok, dan jumlah.
- Mengembalikan: `void`.
- Tahap: 3.

**cariBarang(nama, jumlah)**
- Tugas: Mencari posisi barang berdasarkan nomor pilihan.
- Parameter: Nama (`const`) dan jumlah.
- Mengembalikan: `int` indeks.
- Tahap: 3.

**cekStokHampirHabis(nama, stok, jumlah)**
- Tugas: Menampilkan barang yang memiliki stok lima pcs atau kurang.
- Parameter: Nama dan stok (`const`), serta jumlah.
- Mengembalikan: `void`.
- Tahap: 4.

## 5. Rencana Tahap

**Tahap 1 (Kerangka):** Membuat konstanta kapasitas, larik data, prototipe fungsi, `main()`, dan menu berulang. Program dibangun dan dijalankan dengan fungsi sementara.

**Tahap 2 (Menampilkan data dan input):** Merinci fungsi `tampilkanMenu()`, `bacaAngka()`, dan `lihatStok()`. Menu dan tampilan stok mulai bekerja.

**Tahap 3 (Pengelolaan stok):** Merinci fungsi `cariBarang()`, `tambahStok()`, dan `kurangiStok()`. Pengguna dapat mengubah jumlah persediaan.

**Tahap 4 (Pemeriksaan stok):** Merinci fungsi `cekStokHampirHabis()`, kemudian melakukan pengujian seluruh menu.

## 6. Uji yang Direncanakan

1. **Melihat stok Ayam Panggang:** Program menampilkan nama Ayam Panggang, stok 30 pcs, dan harga Rp25.000.
2. **Menambah stok sebanyak 10 pcs:** Stok berubah dari 30 menjadi 40 pcs.
3. **Mengurangi stok sebanyak 5 pcs:** Stok berubah dari 40 menjadi 35 pcs.
4. **Mengurangi stok melebihi persediaan:** Program menolak pengurangan dan menampilkan pesan bahwa stok tidak mencukupi.