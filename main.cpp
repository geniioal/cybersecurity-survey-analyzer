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

void tambahResponden();
void tampilkanResponden();
void hitungStatistik();
void urutkanAwareness();
void cariResponden();
int hitungTotalAwarenessRekursif(int n);

string tentukanKategoriAwareness(int skor);
void tampilkanPersentaseKebiasaan(int jumlah2FA, int jumlahBackup, int jumlahKeduanya);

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

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = 0; // Arahkan ke default switch
        }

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

// Modul 1: Input & Validasi Data Responden
void tambahResponden() {
    if (jumlahResponden >= MAX_RESPONDEN) {
        cout << "\n[!] Kapasitas penyimpanan data responden sudah penuh!\n";
        return;
    }

    Responden baru;

    cout << "\n=======================================================\n";
    cout << "                 TAMBAH DATA RESPONDEN                 \n";
    cout << "=======================================================\n";
    cout << "Masukkan ID Responden (NIM)           : ";
    cin >> baru.id;

    for (int i = 0; i < jumlahResponden; i++) {
        if (daftarResponden[i].id == baru.id) {
            cout << "\n[!] Gagal: ID Responden \"" << baru.id << "\" sudah terdaftar!\n";
            return;
        }
    }

    while (true) {
        cout << "Skor Kebiasaan Password (1-100)       : ";
        cin >> baru.skorPassword;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[!] Input harus berupa angka!\n";
        } else if (baru.skorPassword < 1 || baru.skorPassword > 100) {
            cout << "[!] Input tidak valid! Masukkan nilai antara 1 hingga 100.\n";
        } else {
            break;
        }
    }

    string inputPilihan;
    while (true) {
        cout << "Menggunakan 2FA? (y/n)                : ";
        cin >> inputPilihan;
        if (inputPilihan == "y" || inputPilihan == "Y") {
            baru.status2FA = true;
            break;
        } else if (inputPilihan == "n" || inputPilihan == "N") {
            baru.status2FA = false;
            break;
        } else {
            cout << "[!] Input tidak valid! Ketik 'y' untuk Ya atau 'n' untuk Tidak.\n";
        }
    }

    while (true) {
        cout << "Melakukan Backup Data Berkala? (y/n)  : ";
        cin >> inputPilihan;
        if (inputPilihan == "y" || inputPilihan == "Y") {
            baru.statusBackup = true;
            break;
        } else if (inputPilihan == "n" || inputPilihan == "N") {
            baru.statusBackup = false;
            break;
        } else {
            cout << "[!] Input tidak valid! Ketik 'y' untuk Ya atau 'n' untuk Tidak.\n";
        }
    }

    while (true) {
        cout << "Skor Awareness Keamanan (1-100)       : ";
        cin >> baru.skorAwareness;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[!] Input harus berupa angka!\n";
        } else if (baru.skorAwareness < 1 || baru.skorAwareness > 100) {
            cout << "[!] Input tidak valid! Masukkan nilai antara 1 hingga 100.\n";
        } else {
            break;
        }
    }

    baru.kategoriAwareness = tentukanKategoriAwareness(baru.skorAwareness);

    daftarResponden[jumlahResponden] = baru;
    jumlahResponden++;

    cout << "\n[v] Data responden berhasil ditambahkan!\n";
}

// Modul 2: Tampilkan Seluruh Data Responden
void tampilkanResponden() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Belum ada data responden yang tersimpan.\n";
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
