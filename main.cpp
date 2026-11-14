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
    // Tanggung jawab Anggota 3 (Function & Recursion)
    cout << "\n[Modul Statistik & Perhitungan Rekursif - Anggota 3]\n";
}

void urutkanAwareness() {
    // Tanggung jawab Anggota 4 (Sorting & Searching)
    cout << "\n[Modul Sorting Manual - Anggota 4]\n";
}

void cariResponden() {
    // Tanggung jawab Anggota 4 (Sorting & Searching)
    cout << "\n[Modul Searching Manual - Anggota 4]\n";
}

// Fungsi Rekursif untuk Menghitung Total Skor Awareness
int hitungTotalAwarenessRekursif(int n) {
    if (n <= 0) {
        return 0; // Base Case
    }
    return daftarResponden[n - 1].skorAwareness + hitungTotalAwarenessRekursif(n - 1);
}
