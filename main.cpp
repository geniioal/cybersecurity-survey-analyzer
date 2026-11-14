#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_RESPONDEN = 100;

// Definisi Struct Utama
struct Responden {
    string id;
    int skorPassword;
    bool status2FA;      // true = Ya, false = Tidak
    bool statusBackup;   // true = Ya, false = Tidak
    int skorAwareness;
    string kategoriAwareness;
};

// Variabel Global
Responden daftarResponden[MAX_RESPONDEN];
int jumlahResponden = 0;

// Prototipe Fungsi Modular
// Contoh Implementasi Modul oleh Anggota 2
void tambahResponden();
void tampilkanResponden();
void hitungStatistik();
void urutkanAwareness();
void cariResponden();
int hitungTotalAwarenessRekursif(int n);

int main() {
    int pilihan;

    do {
        cout << "\n=======================================================\n";
        cout << "   STUDENT CYBERSECURITY HABIT SURVEY ANALYZER SYSTEM  \n";
        cout << "=======================================================\n";
        cout << "1. Tambah Data Responden\n";
        cout << "2. Tampilkan Seluruh Data Responden\n";
        cout << "3. Tampilkan Analisis Statistik & Kebiasaan\n";
        cout << "4. Urutkan Responden Berdasarkan Skor Awareness\n";
        cout << "5. Cari Data Responden Berdasarkan ID\n";
        cout << "6. Keluar Program\n";
        cout << "-------------------------------------------------------\n";
        cout << "Pilihan Menu (1-6): ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tambahResponden();
                break;
            case 2:
                tampilkanResponden();
                break;
            case 3:
                hitungStatistik();
                break;
            case 4:
                urutkanAwareness();
                break;
            case 5:
                cariResponden();
                break;
            case 6:
                cout << "\nProgram selesai. Terima kasih.\n";
                break;
            default:
                cout << "\nPilihan tidak valid. Silakan masukkan angka 1-6.\n";
        }
    } while (pilihan != 6);

    return 0;
}

// Integrasi Modul Fungsi (Placeholder Implementasi Anggota 2, 3, dan 4)

void tambahResponden() {
    if (jumlahResponden >= MAX_RESPONDEN) {
        cout << "\nKapasitas penyimpanan data responden sudah penuh!\n";
        return;
    }

    Responden baru;
    char inputBool;

    cout << "\n--- TAMBAH DATA RESPONDEN ---\n";
    cout << "Masukkan ID Responden (NIM)           : ";
    cin >> baru.id;

    // Input & validasi Skor Kebiasaan Password (1-100)
    do {
        cout << "Skor Kebiasaan Password (1-100)       : ";
        cin >> baru.skorPassword;
        if (baru.skorPassword < 1 || baru.skorPassword > 100) {
            cout << "Input tidak valid! Masukkan nilai antara 1 hingga 100.\n";
        }
    } while (baru.skorPassword < 1 || baru.skorPassword > 100);

    // Input Status Penggunaan 2FA
    cout << "Menggunakan 2FA? (y/n)                : ";
    cin >> inputBool;
    baru.status2FA = (inputBool == 'y' || inputBool == 'Y');

    // Input Kebiasaan Backup Data
    cout << "Melakukan Backup Data Berkala? (y/n)  : ";
    cin >> inputBool;
    baru.statusBackup = (inputBool == 'y' || inputBool == 'Y');

    // Input & validasi Skor Awareness Keamanan (1-100)
    do {
        cout << "Skor Awareness Keamanan (1-100)       : ";
        cin >> baru.skorAwareness;
        if (baru.skorAwareness < 1 || baru.skorAwareness > 100) {
            cout << "Input tidak valid! Masukkan nilai antara 1 hingga 100.\n";
        }
    } while (baru.skorAwareness < 1 || baru.skorAwareness > 100);

    // Pengelompokan Tingkat Awareness (IF-ELSE)
    if (baru.skorAwareness < 60) {
        baru.kategoriAwareness = "Low";
    } else if (baru.skorAwareness <= 79) {
        baru.kategoriAwareness = "Medium";
    } else {
        baru.kategoriAwareness = "High";
    }

    // Simpan ke array global dan tambah counter
    daftarResponden[jumlahResponden] = baru;
    jumlahResponden++;

    cout << "\nData responden berhasil ditambahkan!\n";
}

// Modul Tampilkan Data Responden (Tugas 2)
void tampilkanResponden() {
    if (jumlahResponden == 0) {
        cout << "\nBelum ada data responden yang tersimpan.\n";
        return;
    }

    cout << "\n=========================================================================================\n";
    cout << "                              DAFTAR DATA SURVEI RESPONDEN                               \n";
    cout << "=========================================================================================\n";
    cout << left << setw(5)  << "No"
         << setw(15) << "ID (NIM)"
         << setw(16) << "Skor Password"
         << setw(12) << "Status 2FA"
         << setw(15) << "Backup Data"
         << setw(16) << "Skor Awareness"
         << setw(10) << "Kategori" << "\n";
    cout << "-----------------------------------------------------------------------------------------\n";

    for (int i = 0; i < jumlahResponden; i++) {
        cout << left << setw(5)  << (i + 1)
             << setw(15) << daftarResponden[i].id
             << setw(16) << daftarResponden[i].skorPassword
             << setw(12) << (daftarResponden[i].status2FA ? "Ya" : "Tidak")
             << setw(15) << (daftarResponden[i].statusBackup ? "Ya" : "Tidak")
             << setw(16) << daftarResponden[i].skorAwareness
             << setw(10) << daftarResponden[i].kategoriAwareness << "\n";
    }
    cout << "=========================================================================================\n";
}

void hitungStatistik() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Data responden masih kosong. Silakan tambah data terlebih dahulu.\n";
        return;
    }
    // Menghitung Total Skor menggunakan Fungsi Rekursif
    int totalAwareness = hitungTotalAwarenessRekursif(jumlahResponden);

    // Menghitung Rata-Rata Skor Awareness
    double rataRataAwareness = static_cast<double>(totalAwareness) / jumlahResponden;

    // Menghitung Nilai Minimum, Maksimum, dan Frekuensi Kebiasaan
    int minAwareness = daftarResponden[0].skorAwareness;
    int maxAwareness = daftarResponden[0].skorAwareness;
    int jumlah2FA = 0;
    int jumlahBackup = 0;

    for (int i = 0; i < jumlahResponden; i++) {
        if (daftarResponden[i].skorAwareness < minAwareness) {
            minAwareness = daftarResponden[i].skorAwareness;
        }
        if (daftarResponden[i].skorAwareness > maxAwareness) {
            maxAwareness = daftarResponden[i].skorAwareness;
        }
        if (daftarResponden[i].status2FA) {
            jumlah2FA++;
        }
        if (daftarResponden[i].statusBackup) {
            jumlahBackup++;
        }
    }

    // Output Ringkasan Statistik Wajib
    cout << "\n=======================================================\n";
    cout << "           ANALISIS STATISTIK WAJIB (ANGGOTA 3)        \n";
    cout << "=======================================================\n";
    cout << " Total Responden                 : " << jumlahResponden << " orang\n";
    cout << " Total Skor Awareness (Rekursif) : " << totalAwareness << " poin\n";
    cout << " Rata-rata Skor Awareness        : " << fixed << setprecision(2) << rataRataAwareness << endl;
    cout << " Skor Awareness Minimum          : " << minAwareness << endl;
    cout << " Skor Awareness Maksimum         : " << maxAwareness << endl;
    cout << "-------------------------------------------------------\n";
    cout << " FREKUENSI KEBIASAAN DIGITAL:\n";
    cout << " - Pengguna Autentikasi 2FA      : " << jumlah2FA << " responden\n";
    cout << " - Melakukan Backup Data Rutin    : " << jumlahBackup << " responden\n";
    cout << "=======================================================\n";

}

void urutkanAwareness() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Belum ada data responden untuk diurutkan.\n";
        return;
    }

    // Menggunakan Bubble Sort Manual untuk mengurutkan skorAwareness (Ascending)
    for (int i = 0; i < jumlahResponden - 1; i++) {
        for (int j = 0; j < jumlahResponden - i - 1; j++) {
            if (daftarResponden[j].skorAwareness > daftarResponden[j + 1].skorAwareness) {
                // Proses penukaran elemen struct secara manual
                Responden temp = daftarResponden[j];
                daftarResponden[j] = daftarResponden[j + 1];
                daftarResponden[j + 1] = temp;
            }
        }
    }
    cout << "\n[v] Data responden berhasil diurutkan berdasarkan Skor Awareness secara ascending!\n";
    cout << "    (Silakan pilih menu 2 untuk melihat data yang sudah rapi).\n";
}

void cariResponden() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Belum ada data responden di dalam sistem.\n";
        return;
    }

    string targetID;
    cout << "\n=== CARI DATA RESPONDEN BARU ===";
    cout << "\nMasukkan ID Responden yang dicari: ";
    cin >> targetID;

    bool ditemukan = false;

    // Menggunakan Linear Search Manual untuk memeriksa ID satu per satu
    for (int i = 0; i < jumlahResponden; i++) {
        if (daftarResponden[i].id == targetID) {
            cout << "\n[v] Data Responden Ditemukan pada indeks ke-" << i << "!\n";
            cout << "-------------------------------------------------------\n";
            cout << "ID Responden         : " << daftarResponden[i].id << "\n";
            cout << "Skor Kebiasaan PW    : " << daftarResponden[i].skorPassword << "\n";
            cout << "Menggunakan 2FA      : " << (daftarResponden[i].status2FA ? "Ya" : "Tidak") << "\n";
            cout << "Kebiasaan Backup     : " << (daftarResponden[i].statusBackup ? "Ya" : "Tidak") << "\n";
            cout << "Skor Awareness       : " << daftarResponden[i].skorAwareness << "\n";
            cout << "Kategori Awareness   : " << daftarResponden[i].kategoriAwareness << "\n";
            cout << "-------------------------------------------------------\n";
            ditemukan = true;
            break; // Keluar dari loop karena ID unik sudah ditemukan
        }
    }

    if (!ditemukan) {
        cout << "\n[X] Responden dengan ID \"" << targetID << "\" tidak ditemukan.\n";
    }
}


// Fungsi Rekursif untuk Menghitung Total Skor Awareness
int hitungTotalAwarenessRekursif(int n) {
    if (n <= 0) {
        return 0; // Base Case
    }
    return daftarResponden[n - 1].skorAwareness + hitungTotalAwarenessRekursif(n - 1);
}
