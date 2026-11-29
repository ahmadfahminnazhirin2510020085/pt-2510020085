// UTS Praktikum Paket C: Sewa Sepeda Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./sepeda < contoh_masukan.txt
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int TARIF_AWAL_BIASA = 3000;
    const int TARIF_LANJUT_BIASA = 2000;
    const int MAKS_BIASA = 15000;
    const int TARIF_AWAL_LISTRIK = 8000;
    const int TARIF_LANJUT_LISTRIK = 5000;
    const int MAKS_LISTRIK = 40000;

    int jumlah = 0;
    cout << "=== Sewa Sepeda Kampus ===\n";
    cout << "Jumlah penyewaan: ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah penyewaan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total = 0;
    int banyak_biasa = 0;
    int banyak_listrik = 0;

    // TODO 5a: Menyimpan biaya tertinggi dan nama
    int tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah; i++) {
        string nama;
        char jenis = ' ';
        int durasi = 0;

        cout << "\n--- Penyewaan ke-" << i << " dari " << jumlah << " ---\n";

        // TODO 1: Baca nama, validasi, dan ubah ke huruf besar
        cout << "Nama penyewa : ";
        getline(cin, nama);

        while (nama.empty() ||
               nama.find_first_not_of(" \t") == string::npos) {
            cout << "Nama tidak boleh kosong.\n";
            cout << "Nama penyewa : ";
            getline(cin, nama);
        }

        for (int j = 0; j < nama.length(); j++) {
            nama[j] = toupper(static_cast<unsigned char>(nama[j]));
        }

        // TODO 2: Baca jenis, ubah kapital, dan validasi B/L
        cout << "Jenis (B/L): ";
        cin >> jenis;
        jenis = toupper(static_cast<unsigned char>(jenis));

        while (jenis != 'B' && jenis != 'L') {
            cout << "Hanya B (biasa) atau L (listrik). Jenis (B/L): ";
            cin >> jenis;
            jenis = toupper(static_cast<unsigned char>(jenis));
        }

        // TODO 3: Baca durasi dengan validasi 1-12
        cout << "Durasi (jam, 1-12): ";
        cin >> durasi;

        while (cin.fail() || durasi < 1 || durasi > 12) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat 1 sampai 12. Durasi (jam): ";
            cin >> durasi;
        }
        cin.ignore(1000, '\n');

        // TODO 4: Hitung biaya, batas maksimum, dan jenis sepeda
        int biaya = 0;
        string nama_jenis;

        if (jenis == 'B') {
            biaya = TARIF_AWAL_BIASA +
                    (durasi - 1) * TARIF_LANJUT_BIASA;

            if (biaya > MAKS_BIASA)
                biaya = MAKS_BIASA;

            nama_jenis = "Biasa";
            banyak_biasa++;
        } else {
            biaya = TARIF_AWAL_LISTRIK +
                    (durasi - 1) * TARIF_LANJUT_LISTRIK;

            if (biaya > MAKS_LISTRIK)
                biaya = MAKS_LISTRIK;

            nama_jenis = "Listrik";
            banyak_listrik++;
        }

        cout << "  " << left << setw(16) << nama
             << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam"
             << setw(9) << biaya << "\n";

        total += biaya;

        // TODO 5b: Memperbarui biaya tertinggi
        if (biaya > tertinggi) {
            tertinggi = biaya;
            nama_tertinggi = nama;
        }
    }

    // Rekap
    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah penyewaan : " << jumlah << "\n";
    cout << "Sepeda biasa     : " << banyak_biasa << "\n";
    cout << "Sepeda listrik   : " << banyak_listrik << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : " << static_cast<double>(total) / jumlah << "\n";

    // TODO 5c: Cetak nama dan biaya tertinggi
    cout << "Tertinggi        : " << nama_tertinggi
         << " (" << tertinggi << ")\n";

    // TODO 6: Membuat sebaran menggunakan perulangan bersarang
    cout << "\nSebaran jenis:\n";

    for (int i = 0; i < 2; i++) {
        string label;
        int nilai;

        if (i == 0) {
            label = "Biasa";
            nilai = banyak_biasa;
        } else {
            label = "Listrik";
            nilai = banyak_listrik;
        }

        cout << left << setw(8) << label << "| ";

        for (int j = 0; j < nilai; j++) {
            cout << "#";
        }

        cout << " " << nilai << "\n";
    }

    return 0;
}