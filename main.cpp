#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cctype>
using namespace std;

const int MAKS = 500;   // ukuran maksimal array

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
    string foto;             // "1" = ada foto (diupload penemu), "-" = tidak ada
    string status;
};

// Mengubah teks menjadi huruf kecil, agar "Dompet" dan "dompet" dianggap sama
string kecil(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// Memotong teks yang terlalu panjang agar tabel tidak berantakan
string potong(string s, int lebar) {
    if ((int)s.size() > lebar - 1) {
        return s.substr(0, lebar - 3) + "..";
    }
    return s;
}

// Mengubah kode foto menjadi teks untuk ditampilkan
string teksFoto(const Barang& b) {
    return (b.foto == "1") ? "Ada" : "Tidak ada";
}

// Membaca semua barang dari file ke dalam array saat program dimulai
void muatData(Barang daftar[], int& jumlah) {
    ifstream file("data_barang.txt");
    Barang b;
    while (jumlah < MAKS &&
           getline(file, b.nama) && getline(file, b.warna) &&
           getline(file, b.deskripsi) && getline(file, b.lokasiHilang) &&
           getline(file, b.lokasiTemu) && getline(file, b.kontakPemilik) &&
           getline(file, b.kontakPenemu) && getline(file, b.foto) &&
           getline(file, b.status)) {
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
             << daftar[i].foto << endl
             << daftar[i].status << endl;
    }
    file.close();
}

// REKURSI: mencari barang mulai dari posisi index
//   nama   : cocok jika salah satu nama mengandung yang lain (huruf besar/kecil tidak berpengaruh)
//   warna  : harus sama persis, atau "" jika warna tidak dibatasi
//   status : "Dicari" / "Ditemukan" / "Cocok" / "Diserahkan", atau "" jika tidak dibatasi
// Mengembalikan posisi barang di array, atau -1 jika tidak ditemukan
int cariRekursif(Barang daftar[], int jumlah, string nama, string warna, string status, int index) {
    if (index == jumlah || nama == "") {     // kasus dasar: sudah sampai akhir / nama kosong
        return -1;
    }
    string a = kecil(daftar[index].nama);
    string b = kecil(nama);

    bool cocokNama   = (a.find(b) != string::npos || b.find(a) != string::npos);
    bool cocokWarna  = (warna == "" || kecil(daftar[index].warna) == kecil(warna));
    bool cocokStatus = (status == "" || daftar[index].status == status);

    if (cocokNama && cocokWarna && cocokStatus) {   // kasus dasar: barang ditemukan
        return index;
    }
    return cariRekursif(daftar, jumlah, nama, warna, status, index + 1);   // panggil diri sendiri
}

// Menampilkan barang yang mungkin cocok (nama dan warna sama), lalu menanyakan apakah benar.
// Mengembalikan posisi barang yang dipilih, atau -1 jika tidak ada yang dipilih.
int pilihPasangan(Barang daftar[], int jumlah, string nama, string warna, string statusDicari) {
    int mulai = 0;
    int hasil = cariRekursif(daftar, jumlah, nama, warna, statusDicari, mulai);

    while (hasil != -1) {
        Barang* p = &daftar[hasil];   // POINTER ke barang yang mungkin cocok

        cout << "\n*** ADA BARANG YANG MUNGKIN COCOK ***" << endl;
        cout << "Nama barang : " << p->nama << endl;
        cout << "Warna       : " << p->warna << endl;
        cout << "Deskripsi   : " << p->deskripsi << endl;
        cout << "Foto        : " << teksFoto(*p) << endl;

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
        hasil = cariRekursif(daftar, jumlah, nama, warna, statusDicari, mulai);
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
         << setw(13) << "Ditemukan" << "| "
         << setw(13) << "Kontak P." << "| "
         << setw(13) << "Kontak T." << "| "
         << setw(5)  << "Foto"      << "| "
         << "Status" << endl;
    cout << string(107, '-') << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << setw(4)  << i + 1                                  << "| "
             << setw(12) << potong(daftar[i].nama, 12)             << "| "
             << setw(8)  << potong(daftar[i].warna, 8)             << "| "
             << setw(13) << potong(daftar[i].lokasiHilang, 13)     << "| "
             << setw(13) << potong(daftar[i].lokasiTemu, 13)       << "| "
             << setw(13) << potong(daftar[i].kontakPemilik, 13)    << "| "
             << setw(13) << potong(daftar[i].kontakPenemu, 13)     << "| "
             << setw(5)  << daftar[i].foto                         << "| "
             << daftar[i].status << endl;
    }
    cout << "\nKet: Kontak P. = pemilik, Kontak T. = penemu, Foto: 1 = ada foto, - = tidak ada" << endl;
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
                Barang b;

                if (pemilik) cout << "\n--- Laporkan Barang Hilang ---" << endl;
                else         cout << "\n--- Laporkan Barang Temuan ---" << endl;

                // Formulir selalu diisi lengkap lebih dulu
                string lokasi, kontak;
                cout << "Nama barang        : "; getline(cin, b.nama);
                if (b.nama == "") {
                    cout << "\nNama barang tidak boleh kosong." << endl;
                    break;
                }
                if (pemilik) cout << "Lokasi kehilangan  : ";
                else         cout << "Lokasi ditemukan   : ";
                getline(cin, lokasi);
                cout << "Warna              : "; getline(cin, b.warna);
                cout << "Deskripsi          : "; getline(cin, b.deskripsi);
                cout << "Nomor kontak       : "; getline(cin, kontak);

                // FOTO: wajib untuk penemu (1 = upload, 0 = batal). Pemilik tidak ditanya.
                b.foto = "-";
                if (!pemilik) {
                    string jawabFoto;
                    while (true) {
                        cout << "Upload foto (ketik 1 untuk upload, 0 untuk batal): ";
                        getline(cin, jawabFoto);
                        if (jawabFoto == "1" || jawabFoto == "0") break;
                        cout << "Foto wajib diisi. Ketik 1 untuk upload atau 0 untuk batal." << endl;
                    }
                    if (jawabFoto == "0") {
                        cout << "\nPelaporan dibatalkan." << endl;
                        break;
                    }
                    b.foto = "1";
                }

                // Setelah formulir terisi, cari barang pasangan (nama dan warna sama):
                // pemilik mencari yang sudah "Ditemukan", penemu mencari yang masih "Dicari"
                string statusDicari = pemilik ? "Ditemukan" : "Dicari";
                int pasangan = pilihPasangan(daftarBarang, jumlah, b.nama, b.warna, statusDicari);

                if (pasangan != -1) {
                    // Cocok: data digabung ke baris yang sudah ada (tidak ada baris baru)
                    Barang* p = &daftarBarang[pasangan];

                    if (pemilik) {
                        p->lokasiHilang  = lokasi;
                        p->kontakPemilik = kontak;
                    } else {
                        p->lokasiTemu    = lokasi;
                        p->kontakPenemu  = kontak;
                        p->foto          = "1";   // foto dari penemu ikut tercatat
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
                    b.lokasiHilang  = "-";
                    b.lokasiTemu    = "-";
                    b.kontakPemilik = "-";
                    b.kontakPenemu  = "-";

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
                int hasil = cariRekursif(daftarBarang, jumlah, nama, "", "", mulai);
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
                    cout << "Foto             : " << teksFoto(*p) << endl;
                    cout << "Status           : " << p->status << endl;

                    mulai = hasil + 1;
                    hasil = cariRekursif(daftarBarang, jumlah, nama, "", "", mulai);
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
