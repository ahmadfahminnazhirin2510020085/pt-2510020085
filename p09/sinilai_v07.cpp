// SiNilai v0.7: v0.6 yang dipecah menjadi fungsi. Perilakunya HARUS sama persis dengan v0.6
// (uji dengan contoh_masukan.txt yang sama). Fungsi main dan semua prototipe sudah jadi; tiga fungsi
// sudah diisi sebagai contoh. Enam TODO adalah memindahkan potongan v0.6 milikmu ke dalam fungsi.
// Sampai semua TODO selesai, baseline kelas memberi warning unused parameter; itu wajar.

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Konstanta bobot nilai
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Prototipe fungsi
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);

void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas);

double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);

string hurufMutu(double nilai_akhir);

void cetakBaris(string nama, double nilai_akhir,
                string huruf, bool lulus);

void perbaruiPenghitung(char huruf, int& a, int& b,
                        int& c, int& d, int& e);

void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi utama
int main() {
    cout << "=== SiNilai v0.7 ===\n";

    int jumlah_mahasiswa = bacaJumlah();

    cout << fixed << setprecision(2);

    double total_nilai = 0;
    int jumlah_lulus = 0;

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    double nilai_tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah_mahasiswa; i++) {
        string nama;
        string npm;

        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i
             << " dari " << jumlah_mahasiswa << " ---\n";

        bacaData(nama, npm, kehadiran, mingguan, uts, uas);

        double nilai_akhir = hitungNilaiAkhir(
            kehadiran, mingguan, uts, uas
        );

        string huruf = hurufMutu(nilai_akhir);
        bool lulus = nilai_akhir >= 60;

        cetakBaris(nama, nilai_akhir, huruf, lulus);

        total_nilai += nilai_akhir;

        if (lulus) {
            jumlah_lulus++;
        }

        perbaruiPenghitung(
            huruf[0],
            jumlah_a, jumlah_b, jumlah_c,
            jumlah_d, jumlah_e
        );

        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    // Laporan kelas
    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << total_nilai / jumlah_mahasiswa << "\n";
    cout << "Tertinggi        : " << nama_tertinggi
         << " (" << nilai_tertinggi << ")\n";

    cetakSebaran(
        jumlah_a, jumlah_b, jumlah_c,
        jumlah_d, jumlah_e
    );

    return 0;
}

// Membaca jumlah mahasiswa
int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (paling sedikit 1): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat paling sedikit 1. Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');

    return jumlah;
}

// Membaca dan merapikan nama mahasiswa
string bacaNama() {
    string nama;

    cout << "Nama          : ";

    bool nama_valid = false;

    do {
        getline(cin, nama);

        bool ada_huruf = false;
        bool ada_angka = false;

        for (int j = 0; j < nama.length(); j++) {
            if (nama[j] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(nama[j])) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            nama_valid = true;
        }

    } while (!nama_valid);

    bool awal_kata = true;

    for (int j = 0; j < nama.length(); j++) {
        nama[j] = tolower(nama[j]);

        if (nama[j] != ' ' && awal_kata) {
            nama[j] = toupper(nama[j]);
            awal_kata = false;
        } else if (nama[j] == ' ') {
            awal_kata = true;
        }
    }

    return nama;
}

// Membaca komponen nilai dengan validasi
double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. "
             << label << ": ";

        cin >> nilai;
    }

    return nilai;
}

// Membaca seluruh data mahasiswa
void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {

    nama = bacaNama();

    cout << "NPM           : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    cin.ignore(1000, '\n');
}

// Menghitung nilai akhir
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {

    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

// Menentukan huruf mutu
string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 85) {
        return "A";
    } else if (nilai_akhir >= 80) {
        return "B+";
    } else if (nilai_akhir >= 75) {
        return "B";
    } else if (nilai_akhir >= 70) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 50) {
        return "D";
    } else {
        return "E";
    }
}

// Mencetak hasil nilai mahasiswa
void cetakBaris(string nama, double nilai_akhir,
                string huruf, bool lulus) {

    cout << "  " << left << setw(20) << nama
         << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf;

    if (lulus) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

// Memperbarui penghitung huruf mutu
void perbaruiPenghitung(char huruf, int& a, int& b,
                        int& c, int& d, int& e) {

    switch (huruf) {
        case 'A':
            a++;
            break;

        case 'B':
            b++;
            break;

        case 'C':
            c++;
            break;

        case 'D':
            d++;
            break;

        default:
            e++;
            break;
    }
}

// Menampilkan sebaran huruf mutu
void cetakSebaran(int a, int b, int c, int d, int e) {

    cout << "\n=== Sebaran Nilai ===\n";

    cout << "A : ";
    for (int i = 0; i < a; i++) {
        cout << "#";
    }
    cout << " (" << a << ")\n";

    cout << "B : ";
    for (int i = 0; i < b; i++) {
        cout << "#";
    }
    cout << " (" << b << ")\n";

    cout << "C : ";
    for (int i = 0; i < c; i++) {
        cout << "#";
    }
    cout << " (" << c << ")\n";

    cout << "D : ";
    for (int i = 0; i < d; i++) {
        cout << "#";
    }
    cout << " (" << d << ")\n";

    cout << "E : ";
    for (int i = 0; i < e; i++) {
        cout << "#";
    }
    cout << " (" << e << ")\n";
}
