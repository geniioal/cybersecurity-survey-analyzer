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
void tambahResponden() {
    if (jumlahResponden < MAX_RESPONDEN) {
        cout << "\n--- Tambah Data Responden Baru ---\n";
        cout << "Masukkan ID Responden: ";
        cin >> daftarResponden[jumlahResponden].id;
        
        cout << "Skor Password (1-10): ";
        cin >> daftarResponden[jumlahResponden].skorPassword;
        
        int pilihan2FA, pilihanBackup;
        cout << "Gunakan 2FA? (1: Ya, 0: Tidak): ";
        cin >> pilihan2FA;
        daftarResponden[jumlahResponden].status2FA = (pilihan2FA == 1);
        
        cout << "Punya Kebiasaan Backup? (1: Ya, 0: Tidak): ";
        cin >> pilihanBackup;
        daftarResponden[jumlahResponden].statusBackup = (pilihanBackup == 1);
        
        cout << "Skor Awareness Keamanan (1-100): ";
        cin >> daftarResponden[jumlahResponden].skorAwareness;
        
        // Menentukan kategori awareness sederhana pakai IF
        if (daftarResponden[jumlahResponden].skorAwareness >= 80) {
            daftarResponden[jumlahResponden].kategoriAwareness = "High";
        } else if (daftarResponden[jumlahResponden].skorAwareness >= 50) {
            daftarResponden[jumlahResponden].kategoriAwareness = "Medium";
        } else {
            daftarResponden[jumlahResponden].kategoriAwareness = "Low";
        }

        jumlahResponden++;
        cout << "\nData responden berhasil ditambahkan!\n";
    } else {
        cout << "\nKapasitas data sudah penuh!\n";
    }
}

void tampilkanResponden() {
    cout << "\n===================================================================\n";
    cout << "                         DAFTAR RESPONDEN SURVEI                   \n";
    cout << "===================================================================\n";
    if (jumlahResponden == 0) {
        cout << "Belum ada data responden yang dimasukkan.\n";
    } else {
        cout << left << setw(10) << "ID" 
             << setw(15) << "Skor Pass" 
             << setw(10) << "2FA" 
             << setw(10) << "Backup" 
             << setw(10) << "Aware" 
             << setw(15) << "Kategori" << endl;
        cout << "-------------------------------------------------------------------\n";
        for (int i = 0; i < jumlahResponden; i++) {
            cout << left << setw(10) << daftarResponden[i].id
                 << setw(15) << daftarResponden[i].skorPassword
                 << setw(10) << (daftarResponden[i].status2FA ? "Ya" : "Tidak")
                 << setw(10) << (daftarResponden[i].statusBackup ? "Ya" : "Tidak")
                 << setw(10) << daftarResponden[i].skorAwareness
                 << setw(15) << daftarResponden[i].kategoriAwareness << endl;
        }
    }
    cout << "===================================================================\n";
}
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
    // Tanggung jawab Anggota 2 (Data & Core Logic)
    cout << "\n[Modul Tambah Data Responden - Anggota 2]\n";
}

void tampilkanResponden() {
    // Tanggung jawab Anggota 2 (Data & Core Logic)
    cout << "\n[Modul Tampilkan Data Responden - Anggota 2]\n";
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
