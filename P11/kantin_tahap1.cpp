
#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int KAPASITAS = 50;

void tampilkanMenu();
void lihatStok(const string nama[], const int stok[],
const int harga[], int jumlah);
void tambahStok(const string nama[], int stok[], int jumlah);
void kurangiStok(const string nama[], int stok[], int jumlah);
void cekStokHampirHabis(const string nama[], const int stok[],
int jumlah);
int cariBarang(const string nama[], int jumlah);
int bacaAngka(string pesan);

int main() {
string nama[KAPASITAS] = {"Ayam Panggang"};
int stok[KAPASITAS] = {30};
int harga[KAPASITAS] = {25000};
int jumlah = 1;
int pilihan;

do {
    tampilkanMenu();
    pilihan = bacaAngka("Pilih menu: ");

    switch (pilihan) {
        case 1:
            lihatStok(nama, stok, harga, jumlah);
            break;
        case 2:
            tambahStok(nama, stok, jumlah);
            break;
        case 3:
            kurangiStok(nama, stok, jumlah);
            break;
        case 4:
            cekStokHampirHabis(nama, stok, jumlah);
            break;
        case 0:
            cout << "Program selesai.\n";
            break;
        default:
            cout << "Pilihan tidak tersedia.\n";
    }
} while (pilihan != 0);

return 0;
}

void tampilkanMenu() {
cout << "\n=== STOK TOKO AYAM PANGGANG ===\n";
cout << "1. Lihat stok\n";
cout << "2. Tambah stok\n";
cout << "3. Kurangi stok\n";
cout << "4. Cek stok hampir habis\n";
cout << "0. Keluar\n";
}

void lihatStok(const string nama[], const int stok[],
const int harga[], int jumlah) {
cout << "\n=== DAFTAR STOK BARANG ===\n";

for (int i = 0; i < jumlah; i++) {
    cout << "Nama barang : " << nama[i] << endl;
    cout << "Stok        : " << stok[i] << " pcs" << endl;
    cout << "Harga       : Rp" << harga[i] << endl;
    cout << "------------------------\n";
}
}

void tambahStok(const string nama[], int stok[], int jumlah) {
int indeks = cariBarang(nama, jumlah);

if (indeks == -1) {
    cout << "Barang tidak ditemukan.\n";
    return;
}

int banyak = bacaAngka("Jumlah stok yang ditambahkan: ");

if (banyak <= 0) {
    cout << "Jumlah harus lebih dari 0.\n";
    return;
}

stok[indeks] += banyak;
cout << "Stok berhasil ditambahkan.\n";
cout << "Stok sekarang: " << stok[indeks] << " pcs\n";
}

void kurangiStok(const string nama[], int stok[], int jumlah) {
int indeks = cariBarang(nama, jumlah);

if (indeks == -1) {
    cout << "Barang tidak ditemukan.\n";
    return;
}

int banyak = bacaAngka("Jumlah stok yang dikurangi: ");

if (banyak <= 0) {
    cout << "Jumlah harus lebih dari 0.\n";
} else if (banyak > stok[indeks]) {
    cout << "Stok tidak mencukupi.\n";
} else {
    stok[indeks] -= banyak;
    cout << "Stok berhasil dikurangi.\n";
    cout << "Sisa stok: " << stok[indeks] << " pcs\n";
}
}

void cekStokHampirHabis(const string nama[], const int stok[],
int jumlah) {
const int BATAS_STOK = 5;
bool ditemukan = false;

cout << "\n=== CEK STOK HAMPIR HABIS ===\n";

for (int i = 0; i < jumlah; i++) {
    if (stok[i] <= BATAS_STOK) {
        cout << nama[i] << " tersisa "
             << stok[i] << " pcs\n";
        ditemukan = true;
    }
}

if (!ditemukan) {
    cout << "Stok barang masih aman.\n";
}
}

int cariBarang(const string nama[], int jumlah) {
cout << "\nPilih barang:\n";

for (int i = 0; i < jumlah; i++) {
    cout << i + 1 << ". " << nama[i] << endl;
}

int pilihan = bacaAngka("Nomor barang: ");

if (pilihan < 1 || pilihan > jumlah) {
    return -1;
}

return pilihan - 1;
}

int bacaAngka(string pesan) {
int angka;
while (true) {
    cout << pesan;

    if (cin >> angka) {
        return angka;
    }
    cout << "Input harus berupa angka!\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
}
