#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 100;
const string BERKAS = "menu_kedai.txt";

struct Menu {
    string nama;
    int harga;
    int stok;
    int terjual;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
char bacaYaTidak(string label);
void tambahMenu(Menu daftar[], int& jumlah);
void lihatMenu(const Menu daftar[], int jumlah);
void cariMenu(const Menu daftar[], int jumlah);
void layaniPembeli(Menu daftar[], int jumlah);
void cetakRekap(const Menu daftar[], int jumlah);
int muatDaftar(Menu daftar[], string nama_berkas);
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas);

int main() {
    Menu daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);

    cout << "=====================================\n";
    cout << "          KASIR KEDAI KOPI\n";
    cout << "=====================================\n";
    cout << "Jumlah menu dimuat: " << jumlah << "\n";

    int pilihan;
    do {
        cout << "\n============= MENU UTAMA =============\n";
        cout << "1. Tambah menu\n";
        cout << "2. Lihat menu\n";
        cout << "3. Layani pembeli dan cetak struk\n";
        cout << "4. Rekap penjualan dan menu terlaris\n";
        cout << "5. Cari menu berdasarkan nama (fitur tambahan)\n";
        cout << "0. Simpan dan keluar\n";

        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tambahMenu(daftar, jumlah);
                break;
            case 2:
                lihatMenu(daftar, jumlah);
                break;
            case 3:
                layaniPembeli(daftar, jumlah);
                break;
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            case 5:
                cariMenu(daftar, jumlah);
                break;
            case 0:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Data berhasil disimpan ke " << BERKAS << ".\n";
                } else {
                    cout << "Data gagal disimpan. Periksa lokasi folder.\n";
                }
                cout << "Program selesai. Terima kasih.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    string baris;
    int nilai;
    while (true) {
        cout << label << " (" << bawah << "-" << atas << "): ";
        getline(cin, baris);
        stringstream ss(baris);
        char sisa;
        if ((ss >> nilai) && !(ss >> sisa) &&
            nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Input tidak valid. Masukkan bilangan bulat "
             << bawah << " sampai " << atas << ".\n";
    }
}

string bacaTeks(string label) {
    string teks;
    do {
        cout << label << ": ";
        getline(cin, teks);
        if (teks.empty()) {
            cout << "Isian tidak boleh kosong.\n";
        } else if (teks.find('|') != string::npos) {
            cout << "Karakter | tidak boleh digunakan.\n";
            teks.clear();
        }
    } while (teks.empty());
    return teks;
}

char bacaYaTidak(string label) {
    string jawaban;
    while (true) {
        cout << label << " (y/n): ";
        getline(cin, jawaban);
        if (jawaban == "y" || jawaban == "Y") return 'y';
        if (jawaban == "n" || jawaban == "N") return 'n';
        cout << "Masukkan y atau n.\n";
    }
}

void tambahMenu(Menu daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Daftar menu sudah penuh.\n";
        return;
    }

    Menu baru;
    cout << "\n--- TAMBAH MENU KEDAI KOPI ---\n";
    baru.nama = bacaTeks("Nama menu");
    baru.harga = bacaBulat("Harga (rupiah)", 1, 100000000);
    baru.stok = bacaBulat("Stok awal", 0, 1000000);
    baru.terjual = 0;

    daftar[jumlah] = baru;
    jumlah++;
    cout << "Menu berhasil ditambahkan.\n";
}

void lihatMenu(const Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada menu. Tambahkan menu terlebih dahulu.\n";
        return;
    }

    cout << "\n================ DAFTAR MENU KEDAI KOPI ================\n";
    cout << left << setw(5) << "No"
         << setw(25) << "Nama Menu"
         << right << setw(14) << "Harga"
         << setw(10) << "Stok"
         << setw(12) << "Terjual" << "\n";
    cout << "---------------------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(5) << i + 1
             << setw(25) << daftar[i].nama
             << right << setw(14) << daftar[i].harga
             << setw(10) << daftar[i].stok
             << setw(12) << daftar[i].terjual << "\n";
    }
}

void cariMenu(const Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada menu yang dapat dicari.\n";
        return;
    }

    string dicari = bacaTeks("Masukkan nama menu yang dicari");
    int posisi = -1;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == dicari) {
            posisi = i;
            break;
        }
    }

    if (posisi == -1) {
        cout << "Menu \"" << dicari << "\" tidak ditemukan.\n";
    } else {
        cout << "\nMenu ditemukan:\n";
        cout << "Nama   : " << daftar[posisi].nama << "\n";
        cout << "Harga  : Rp " << daftar[posisi].harga << "\n";
        cout << "Stok   : " << daftar[posisi].stok << "\n";
        cout << "Terjual: " << daftar[posisi].terjual << "\n";
    }
}

void layaniPembeli(Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada menu untuk dijual.\n";
        return;
    }

    int jumlahItem[MAKS] = {};
    bool adaPesanan = false;
    char lanjut = 'y';

    cout << "\n--- TRANSAKSI PEMBELI ---\n";
    while (lanjut == 'y') {
        lihatMenu(daftar, jumlah);
        int nomor = bacaBulat("Pilih nomor menu", 1, jumlah);
        int indeks = nomor - 1;

        if (daftar[indeks].stok == 0) {
            cout << "Stok menu tersebut habis. Silakan pilih menu lain.\n";
        } else {
            int sisaPesanan = daftar[indeks].stok - jumlahItem[indeks];
            if (sisaPesanan <= 0) {
                cout << "Jumlah pesanan sudah mencapai stok tersedia.\n";
            } else {
                int qty = bacaBulat("Jumlah pesanan", 1, sisaPesanan);
                jumlahItem[indeks] += qty;
                adaPesanan = true;
                cout << qty << " " << daftar[indeks].nama
                     << " masuk ke pesanan.\n";
            }
        }

        lanjut = bacaYaTidak("Tambah item lain?");
    }

    if (!adaPesanan) {
        cout << "Transaksi dibatalkan karena belum ada item.\n";
        return;
    }

    long long total = 0;
    cout << "\n";
    cout << "============================================\n";
    cout << "              STRUK KEDAI KOPI\n";
    cout << "============================================\n";
    cout << left << setw(22) << "Menu"
         << right << setw(5) << "Qty"
         << setw(13) << "Harga"
         << setw(14) << "Subtotal" << "\n";
    cout << "--------------------------------------------\n";

    for (int i = 0; i < jumlah; i++) {
        if (jumlahItem[i] > 0) {
            long long subtotal =
                static_cast<long long>(daftar[i].harga) * jumlahItem[i];
            total += subtotal;
            cout << left << setw(22) << daftar[i].nama
                 << right << setw(5) << jumlahItem[i]
                 << setw(13) << daftar[i].harga
                 << setw(14) << subtotal << "\n";
        }
    }

    cout << "--------------------------------------------\n";
    cout << left << setw(40) << "TOTAL BAYAR"
         << right << setw(14) << total << "\n";
    cout << "============================================\n";
    cout << "Terima kasih sudah berkunjung!\n";

    for (int i = 0; i < jumlah; i++) {
        daftar[i].stok -= jumlahItem[i];
        daftar[i].terjual += jumlahItem[i];
    }
}

void cetakRekap(const Menu daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data menu untuk direkap.\n";
        return;
    }

    long long pendapatan = 0;
    int totalTerjual = 0;
    int indeksTerlaris = 0;

    for (int i = 0; i < jumlah; i++) {
        pendapatan += static_cast<long long>(daftar[i].harga) * daftar[i].terjual;
        totalTerjual += daftar[i].terjual;
        if (daftar[i].terjual > daftar[indeksTerlaris].terjual) {
            indeksTerlaris = i;
        }
    }

    cout << "\n========== REKAP PENJUALAN KEDAI KOPI ==========\n";
    cout << "Jumlah jenis menu : " << jumlah << "\n";
    cout << "Total item terjual: " << totalTerjual << "\n";
    cout << "Total pendapatan  : Rp " << pendapatan << "\n";

    if (totalTerjual == 0) {
        cout << "Menu terlaris     : Belum ada penjualan.\n";
    } else {
        cout << "Menu terlaris     : " << daftar[indeksTerlaris].nama
             << " (" << daftar[indeksTerlaris].terjual << " terjual)\n";
    }

    cout << "\nRincian terjual:\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "- " << daftar[i].nama << ": "
             << daftar[i].terjual << " terjual, stok tersisa "
             << daftar[i].stok << "\n";
    }
}

int muatDaftar(Menu daftar[], string nama_berkas) {
    ifstream file(nama_berkas);
    if (!file.is_open()) {
        return 0; // Berkas belum ada: mulai dengan daftar kosong.
    }

    int jumlah = 0;
    string baris;

    while (getline(file, baris) && jumlah < MAKS) {
        stringstream ss(baris);
        string hargaTeks, stokTeks, terjualTeks;
        Menu item;

        if (!getline(ss, item.nama, '|')) continue;
        if (!getline(ss, hargaTeks, '|')) continue;
        if (!getline(ss, stokTeks, '|')) continue;
        if (!getline(ss, terjualTeks)) continue;

        try {
            size_t p1, p2, p3;
            item.harga = stoi(hargaTeks, &p1);
            item.stok = stoi(stokTeks, &p2);
            item.terjual = stoi(terjualTeks, &p3);
            if (p1 != hargaTeks.size() || p2 != stokTeks.size() ||
                p3 != terjualTeks.size()) continue;
        } catch (...) {
            continue;
        }

        if (item.nama.empty() || item.harga < 1 ||
            item.stok < 0 || item.terjual < 0) continue;

        daftar[jumlah] = item;
        jumlah++;
    }

    file.close();
    return jumlah;
}

bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas) {
    ofstream file(nama_berkas);
    if (!file.is_open()) return false;

    for (int i = 0; i < jumlah; i++) {
        file << daftar[i].nama << '|'
             << daftar[i].harga << '|'
             << daftar[i].stok << '|'
             << daftar[i].terjual << '\n';
    }

    bool berhasil = file.good();
    file.close();
    return berhasil;
}
