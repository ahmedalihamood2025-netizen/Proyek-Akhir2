#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cctype>
using namespace std;

const int MAKS = 100;   // ukuran maksimal array

// Satu barang = satu baris di tabel, walaupun dilaporkan oleh pemilik DAN penemu.
// Status: "Dicari"     -> pemilik sudah lapor, belum ada yang menemukan
//         "Ditemukan"  -> penemu sudah lapor, pemilik belum muncul
//         "Cocok"      -> pemilik dan penemu sudah sama-sama terdata
//         "Diserahkan" -> barang sudah diserahkan ke pemilik
struct Barang {
    string nama;
    string warna;
    string deskripsi;
    string lokasiHilang;     // tempat barang hilang (dari pemilik), "-" jika belum ada
    string lokasiTemu;       // tempat barang ditemukan (dari penemu), "-" jika belum ada
    string kontakPemilik;    // "-" jika belum ada
    string kontakPenemu;     // "-" jika belum ada
    string status;
};

// Mengubah teks menjadi huruf kecil, agar "Dompet" dan "dompet" dianggap sama
string kecil(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// Membaca semua barang dari file ke dalam array saat program dimulai
void muatData(Barang daftar[], int& jumlah) {
    ifstream file("data_barang.txt");
    Barang b;
    while (jumlah < MAKS &&
           getline(file, b.nama) && getline(file, b.warna) &&
           getline(file, b.deskripsi) && getline(file, b.lokasiHilang) &&
           getline(file, b.lokasiTemu) && getline(file, b.kontakPemilik) &&
           getline(file, b.kontakPenemu) && getline(file, b.status)) {
        daftar[jumlah] = b;
        jumlah++;
    }
    file.close();
}

// Menulis ulang seluruh isi array ke file
void simpanSemua(Barang daftar[], int jumlah) {
    ofstream file("data_barang.txt");   // tanpa ios::app, file ditimpa
    for (int i = 0; i < jumlah; i++) {
        file << daftar[i].nama << endl
             << daftar[i].warna << endl
             << daftar[i].deskripsi << endl
             << daftar[i].lokasiHilang << endl
             << daftar[i].lokasiTemu << endl
             << daftar[i].kontakPemilik << endl
             << daftar[i].kontakPenemu << endl
             << daftar[i].status << endl;
    }
    file.close();
}

// REKURSI: mencari barang berdasarkan nama (dan status) mulai dari posisi index
//   status : "Dicari" / "Ditemukan" / "Cocok" / "Diserahkan", atau "" jika status tidak dibatasi
// Mengembalikan posisi barang di array, atau -1 jika tidak ditemukan
int cariRekursif(Barang daftar[], int jumlah, string nama, string status, int index) {
    if (index == jumlah) {                                   // kasus dasar: sudah sampai akhir, tidak ketemu
        return -1;
    }
    bool cocokNama   = kecil(daftar[index].nama) == kecil(nama);
    bool cocokStatus = (status == "" || daftar[index].status == status);
    if (cocokNama && cocokStatus) {                          // kasus dasar: barang ditemukan
        return index;
    }
    return cariRekursif(daftar, jumlah, nama, status, index + 1);   // panggil diri sendiri
}

// Menampilkan barang yang mungkin cocok, lalu menanyakan apakah benar.
// Mengembalikan posisi barang yang dipilih, atau -1 jika tidak ada yang dipilih.
int pilihPasangan(Barang daftar[], int jumlah, string nama, string statusDicari) {
    int mulai = 0;
    int hasil = cariRekursif(daftar, jumlah, nama, statusDicari, mulai);

    while (hasil != -1) {
        Barang* p = &daftar[hasil];   // POINTER ke barang yang mungkin cocok

        cout << "\n*** ADA BARANG YANG MUNGKIN COCOK ***" << endl;
        cout << "Nama barang : " << p->nama << endl;
        cout << "Warna       : " << p->warna << endl;
        cout << "Deskripsi   : " << p->deskripsi << endl;

        char jawab;
        if (statusDicari == "Ditemukan") {
            cout << "Lokasi ditemukan : " << p->lokasiTemu << endl;
            cout << "Kontak penemu    : " << p->kontakPenemu << endl;
            cout << "Apakah ini barang Anda? (y/n): ";
        } else {
            cout << "Lokasi hilang    : " << p->lokasiHilang << endl;
            cout << "Kontak pemilik   : " << p->kontakPemilik << endl;
            cout << "Apakah ini barang yang dicari pemilik tersebut? (y/n): ";
        }
        cin >> jawab;
        cin.ignore();

        if (jawab == 'y' || jawab == 'Y') {
            return hasil;
        }
        mulai = hasil + 1;   // lanjut cari kemungkinan berikutnya
        hasil = cariRekursif(daftar, jumlah, nama, statusDicari, mulai);
    }
    return -1;
}

// Menampilkan tabel semua barang
void tampilkanTabel(Barang daftar[], int jumlah) {
    cout << left
         << setw(4)  << "No"        << "| "
         << setw(12) << "Nama"      << "| "
         << setw(8)  << "Warna"     << "| "
         << setw(13) << "Hilang di" << "| "
         << setw(13) << "Ditemukan"  << "| "
         << setw(13) << "Kontak P."  << "| "
         << setw(13) << "Kontak T."  << "| "
         << "Status" << endl;
    cout << string(100, '-') << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << setw(4)  << i + 1                   << "| "
             << setw(12) << daftar[i].nama          << "| "
             << setw(8)  << daftar[i].warna         << "| "
             << setw(13) << daftar[i].lokasiHilang  << "| "
             << setw(13) << daftar[i].lokasiTemu    << "| "
             << setw(13) << daftar[i].kontakPemilik << "| "
             << setw(13) << daftar[i].kontakPenemu  << "| "
             << daftar[i].status << endl;
    }
    cout << "\nKet: Kontak P. = pemilik, Kontak T. = penemu" << endl;
    cout << "Total barang: " << jumlah << endl;
}

int main() {
    Barang daftarBarang[MAKS];   // ARRAY untuk menyimpan semua barang
    int jumlah = 0;              // jumlah barang yang tersimpan saat ini
    int pilihan;

    muatData(daftarBarang, jumlah);

    do {
        cout << "\n===== SISTEM INFORMASI BARANG HILANG DAN TEMUAN =====" << endl;
        cout << "1. [Pemilik] Laporkan barang hilang" << endl;
        cout << "2. [Penemu]  Laporkan barang temuan" << endl;
        cout << "3. Lihat daftar barang" << endl;
        cout << "4. Cari barang" << endl;
        cout << "5. Tandai barang sudah diserahkan ke pemilik" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1:
            case 2: {
                bool pemilik = (pilihan == 1);
                string nama, lokasi, kontak;

                if (pemilik) cout << "\n--- Laporkan Barang Hilang ---" << endl;
                else         cout << "\n--- Laporkan Barang Temuan ---" << endl;

                cout << "Nama barang        : ";
                getline(cin, nama);

                // Pemilik mencari barang yang sudah "Ditemukan", penemu mencari yang masih "Dicari"
                string statusDicari = pemilik ? "Ditemukan" : "Dicari";
                int pasangan = pilihPasangan(daftarBarang, jumlah, nama, statusDicari);

                if (pasangan != -1) {
                    // Sudah ada barang yang cocok: digabung ke baris yang sama (tidak ada baris baru)
                    Barang* p = &daftarBarang[pasangan];

                    if (pemilik) cout << "Lokasi kehilangan  : ";
                    else         cout << "Lokasi ditemukan   : ";
                    getline(cin, lokasi);
                    cout << "Nomor kontak Anda  : ";
                    getline(cin, kontak);

                    if (pemilik) {
                        p->lokasiHilang  = lokasi;
                        p->kontakPemilik = kontak;
                    } else {
                        p->lokasiTemu    = lokasi;
                        p->kontakPenemu  = kontak;
                    }
                    p->status = "Cocok";
                    simpanSemua(daftarBarang, jumlah);

                    cout << "\nData digabung dengan barang nomor " << pasangan + 1 << ". Status: Cocok." << endl;
                    if (pemilik) cout << "Silakan hubungi penemu: " << p->kontakPenemu << endl;
                    else         cout << "Silakan hubungi pemilik: " << p->kontakPemilik << endl;
                } else {
                    // Tidak ada yang cocok: buat baris baru
                    if (jumlah >= MAKS) {
                        cout << "\nPenyimpanan penuh." << endl;
                        break;
                    }
                    Barang b;
                    b.nama          = nama;
                    b.lokasiHilang  = "-";
                    b.lokasiTemu    = "-";
                    b.kontakPemilik = "-";
                    b.kontakPenemu  = "-";

                    if (pemilik) cout << "Lokasi kehilangan  : ";
                    else         cout << "Lokasi ditemukan   : ";
                    getline(cin, lokasi);
                    cout << "Warna              : "; getline(cin, b.warna);
                    cout << "Deskripsi          : "; getline(cin, b.deskripsi);
                    cout << "Nomor kontak       : "; getline(cin, kontak);

                    if (pemilik) {
                        b.lokasiHilang  = lokasi;
                        b.kontakPemilik = kontak;
                        b.status = "Dicari";
                    } else {
                        b.lokasiTemu    = lokasi;
                        b.kontakPenemu  = kontak;
                        b.status = "Ditemukan";
                    }

                    daftarBarang[jumlah] = b;
                    jumlah++;
                    simpanSemua(daftarBarang, jumlah);
                    cout << "\nBarang \"" << b.nama << "\" berhasil dilaporkan (status: " << b.status << ")." << endl;
                }
                break;
            }
            case 3:
                if (jumlah == 0) {
                    cout << "\nBelum ada barang yang dilaporkan." << endl;
                } else {
                    cout << "\n--- Daftar Barang ---" << endl;
                    tampilkanTabel(daftarBarang, jumlah);
                }
                break;
            case 4: {
                string nama;
                cout << "\n--- Cari Barang ---" << endl;
                cout << "Nama barang yang dicari: ";
                getline(cin, nama);

                int mulai = 0;
                int ditemukan = 0;

                // Panggil rekursi berulang kali, setiap kali mulai setelah hasil sebelumnya
                int hasil = cariRekursif(daftarBarang, jumlah, nama, "", mulai);
                while (hasil != -1) {
                    // POINTER: p menyimpan alamat barang yang kita temukan
                    Barang* p = &daftarBarang[hasil];
                    ditemukan++;

                    cout << "\nHasil " << ditemukan << ":" << endl;
                    cout << "Nama barang      : " << p->nama << endl;
                    cout << "Warna            : " << p->warna << endl;
                    cout << "Deskripsi        : " << p->deskripsi << endl;
                    cout << "Lokasi hilang    : " << p->lokasiHilang << endl;
                    cout << "Lokasi ditemukan : " << p->lokasiTemu << endl;
                    cout << "Kontak pemilik   : " << p->kontakPemilik << endl;
                    cout << "Kontak penemu    : " << p->kontakPenemu << endl;
                    cout << "Status           : " << p->status << endl;

                    mulai = hasil + 1;
                    hasil = cariRekursif(daftarBarang, jumlah, nama, "", mulai);
                }

                if (ditemukan == 0) {
                    cout << "\nBarang \"" << nama << "\" tidak ditemukan." << endl;
                }
                break;
            }
            case 5: {
                if (jumlah == 0) {
                    cout << "\nBelum ada barang yang dilaporkan." << endl;
                    break;
                }
                cout << "\n--- Tandai Barang Sudah Diserahkan ke Pemilik ---" << endl;
                tampilkanTabel(daftarBarang, jumlah);

                int nomor;
                cout << "\nPilih nomor barang yang sudah diserahkan: ";
                cin >> nomor;
                cin.ignore();

                if (nomor < 1 || nomor > jumlah) {
                    cout << "\nNomor tidak valid." << endl;
                    break;
                }

                // POINTER: p menunjuk ke barang yang dipilih, sehingga kita bisa mengubah statusnya langsung
                Barang* p = &daftarBarang[nomor - 1];

                if (p->status == "Diserahkan") {
                    cout << "\nBarang ini sudah ditandai diserahkan." << endl;
                    break;
                }
                if (p->status == "Dicari") {
                    cout << "\nBarang ini belum ditemukan siapa pun, belum bisa diserahkan." << endl;
                    break;
                }

                char yakin;
                cout << "Barang \"" << p->nama << "\" sudah diserahkan ke pemilik? (y/n): ";
                cin >> yakin;
                cin.ignore();

                if (yakin == 'y' || yakin == 'Y') {
                    p->status = "Diserahkan";
                    simpanSemua(daftarBarang, jumlah);   // tulis ulang file agar status tersimpan
                    cout << "\nStatus barang diubah menjadi Diserahkan." << endl;
                } else {
                    cout << "\nDibatalkan." << endl;
                }
                break;
            }
            case 0:
                break;
            default:
                cout << "\nPilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
