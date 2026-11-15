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

// Modul 4: Pengurutan Data (Bubble Sort Manual)
void urutkanAwareness() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Belum ada data responden untuk diurutkan.\n";
        return;
    }

    for (int i = 0; i < jumlahResponden - 1; i++) {
        for (int j = 0; j < jumlahResponden - i - 1; j++) {
            if (daftarResponden[j].skorAwareness > daftarResponden[j + 1].skorAwareness) {
                Responden temp = daftarResponden[j];
                daftarResponden[j] = daftarResponden[j + 1];
                daftarResponden[j + 1] = temp;
            }
        }
    }
    cout << "\n[v] Data responden berhasil diurutkan berdasarkan Skor Awareness secara ascending!\n";
    cout << "    (Silakan pilih menu 2 untuk melihat data yang sudah rapi).\n";
}

// Modul 5: Pencarian Data (Linear Search Manual)
void cariResponden() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Belum ada data responden di dalam sistem.\n";
        return;
    }

    string targetID;
    cout << "\n=======================================================\n";
    cout << "                  CARI DATA RESPONDEN                  \n";
    cout << "=======================================================\n";
    cout << "Masukkan ID Responden yang dicari: ";
    cin >> targetID;

    bool ditemukan = false;

    for (int i = 0; i < jumlahResponden; i++) {
        if (daftarResponden[i].id == targetID) {
            cout << "\n[v] Data Responden Ditemukan (Urutan ke-" << (i + 1) << ")!\n";
            cout << "-------------------------------------------------------\n";
            cout << "ID Responden         : " << daftarResponden[i].id << "\n";
            cout << "Skor Kebiasaan PW    : " << daftarResponden[i].skorPassword << "\n";
            cout << "Menggunakan 2FA      : " << (daftarResponden[i].status2FA ? "Ya" : "Tidak") << "\n";
            cout << "Kebiasaan Backup     : " << (daftarResponden[i].statusBackup ? "Ya" : "Tidak") << "\n";
            cout << "Skor Awareness       : " << daftarResponden[i].skorAwareness << "\n";
            cout << "Kategori Awareness   : " << daftarResponden[i].kategoriAwareness << "\n";
            cout << "-------------------------------------------------------\n";
            ditemukan = true;
            break; 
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
