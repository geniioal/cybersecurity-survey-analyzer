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
    // Tanggung jawab Anggota 2 (Data & Core Logic)
    cout << "\n[Modul Tambah Data Responden - Anggota 2]\n";
}

void tampilkanResponden() {
    // Tanggung jawab Anggota 2 (Data & Core Logic)
    cout << "\n[Modul Tampilkan Data Responden - Anggota 2]\n";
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
    cout << "                ANALISIS STATISTIK WAJIB                \n";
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
