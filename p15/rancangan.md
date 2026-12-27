# Rancangan Top-Down: Program Kasir Kedai Kopi

**Nama / NPM:** [Isi nama dan NPM sendiri]  
**Tema:** Kasir Kedai Kopi

## 1. Masalah dan pengguna
Program Kasir Kedai Kopi membantu kasir mengelola daftar menu dan transaksi pembeli. Setiap menu memiliki nama, harga, stok, dan jumlah terjual. Kasir dapat menambah menu, melihat menu, melayani pembeli dengan struk, melihat rekap penjualan dan menu terlaris, serta mencari menu berdasarkan nama. Program selesai saat kasir memilih 0 dan data disimpan.

## 2. Data yang disimpan
Satu data disimpan dalam `struct Menu` dan dikumpulkan pada `daftar[MAKS]`, dengan jumlah data aktif pada `jumlah`.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama` | `string` | Nama menu | Tidak setelah ditambahkan |
| `harga` | `int` | Harga dalam rupiah | Tidak setelah ditambahkan |
| `stok` | `int` | Stok tersedia | Ya, berkurang saat transaksi |
| `terjual` | `int` | Jumlah item terjual | Ya, bertambah saat transaksi |

Format satu baris di `menu_kedai.txt`: `nama|harga|stok|terjual`  
Contoh: `Kopi Susu|18000|25|0`. Tanda `|` menjadi pemisah data dan tidak boleh digunakan pada nama menu.

## 3. Bagan hierarki
```text
main
  |- muatDaftar
  |- bacaBulat
  |- tambahMenu
  |    |- bacaTeks
  |    |- bacaBulat
  |- lihatMenu
  |- layaniPembeli
  |    |- lihatMenu
  |    |- bacaBulat
  |    |- bacaYaTidak
  |- cetakRekap
  |- cariMenu
  |    |- bacaTeks
  |- simpanDaftar
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menampilkan menu berulang dan mengatur alur program | - | `int` | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang dan mengulang jika salah | `label`, `bawah`, `atas` | `int` | 1 |
| `bacaTeks` | Membaca teks yang tidak kosong dan tidak mengandung pemisah berkas | `label` | `string` | 2 |
| `bacaYaTidak` | Memvalidasi jawaban y/n | `label` | `char` | 2 |
| `tambahMenu` | Menambah menu beserta harga dan stok awal | `daftar[]`, `jumlah` (referensi) | `void` | 2 |
| `lihatMenu` | Menampilkan nama, harga, stok, dan jumlah terjual | `const daftar[]`, `jumlah` | `void` | 2 |
| `layaniPembeli` | Mencatat pesanan, memeriksa stok, mencetak struk, dan memperbarui stok serta terjual | `daftar[]`, `jumlah` | `void` | 2 |
| `cetakRekap` | Menghitung pendapatan, item terjual, dan menu terlaris | `const daftar[]`, `jumlah` | `void` | 2 |
| `cariMenu` | Mencari dan menampilkan data menu berdasarkan nama | `const daftar[]`, `jumlah` | `void` | 3 |
| `muatDaftar` | Memuat data dari berkas saat program dibuka | `daftar[]`, `nama_berkas` | `int` | 3 |
| `simpanDaftar` | Menyimpan data menu ke berkas teks | `const daftar[]`, `jumlah`, `nama_berkas` | `bool` | 3 |

## 5. Rencana tahap
1. **Tahap 1 (Pertemuan 15, kerangka):** Membuat `struct Menu`, konstanta, prototipe fungsi, dan menu utama.
2. **Tahap 2 (Pertemuan 15, fitur inti):** Membuat tambah menu, lihat menu, transaksi dengan struk, validasi stok, dan rekap penjualan.
3. **Tahap 3 (Pertemuan 16):** Membuat muat/simpan berkas dan fitur tambahan pencarian menu berdasarkan nama.

## 6. Uji yang direncanakan
- **Jalan normal:** Tambah menu, layani pembeli, periksa struk dan rekap. Total harus benar, stok berkurang, terjual bertambah.
- **Salah tipe:** Masukkan `abc` pada pilihan, harga, atau jumlah. Masukan harus ditolak dan ditanya ulang.
- **Batas:** Uji daftar kosong, stok nol, pesanan melebihi stok, dan daftar penuh. Program harus menolak operasi yang tidak valid.
- **Berkas:** Tambah menu dan transaksi, pilih 0, lalu buka kembali. Stok dan jumlah terjual harus tetap tersimpan.
- **Fitur tambahan:** Cari nama menu yang ada dan yang tidak ada. Program harus menampilkan data atau pesan tidak ditemukan.
