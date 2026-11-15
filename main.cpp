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

string tentukanKategoriAwareness(int skor) {
    if (skor < 60) {
        return "Low";
    } else if (skor <= 79) {
        return "Medium";
    } else {
        return "High";
    }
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

// Modul 3: Perhitungan Statistik, Rekursi, & Persentase Kebiasaan
void hitungStatistik() {
    if (jumlahResponden == 0) {
        cout << "\n[!] Data responden masih kosong. Silakan tambah data terlebih dahulu.\n";
        return;
    }
    int totalAwareness = hitungTotalAwarenessRekursif(jumlahResponden);
    double rataRataAwareness = (totalAwareness * 1.0) / jumlahResponden;

    int minAwareness = daftarResponden[0].skorAwareness;
    int maxAwareness = daftarResponden[0].skorAwareness;
    int jumlah2FA = 0;
    int jumlahBackup = 0;
    int jumlahKeduanya = 0;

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
        if (daftarResponden[i].status2FA && daftarResponden[i].statusBackup) {
            jumlahKeduanya++;
        }
    }

    cout << "\n=======================================================\n";
    cout << "         ANALISIS STATISTIK & KEBIASAAN DIGITAL        \n";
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
    tampilkanPersentaseKebiasaan(jumlah2FA, jumlahBackup, jumlahKeduanya);
    cout << "=======================================================\n";
}

void tampilkanPersentaseKebiasaan(int jumlah2FA, int jumlahBackup, int jumlahKeduanya) {
    double persen2FA = (jumlah2FA * 100.0) / jumlahResponden;
    double persenBackup = (jumlahBackup * 100.0) / jumlahResponden;
    double persenKeduanya = (jumlahKeduanya * 100.0) / jumlahResponden;

    cout << "-------------------------------------------------------\n";
    cout << " PERSENTASE KEBIASAAN DIGITAL:\n";
    cout << " - Persentase Pengguna 2FA       : " << fixed << setprecision(2) << persen2FA << "%\n";
    cout << " - Persentase Backup Rutin       : " << fixed << setprecision(2) << persenBackup << "%\n";
    cout << " - Pengguna 2FA & Backup Rutin   : " << fixed << setprecision(2) << persenKeduanya << "%\n";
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
