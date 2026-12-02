#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

const int MAKS = 100;   // ukuran maksimal array

struct Barang {
    string jenis;       // "Hilang" (dilaporkan pemilik) atau "Temuan" (dilaporkan penemu)
    string nama;
    string lokasi;
    string deskripsi;
    string warna;
    string kontak;
    string status;      // "Menunggu" atau "Diserahkan" (sudah diserahkan ke pemilik)
};

// Membaca semua barang dari file ke dalam array saat program dimulai
void muatData(Barang daftar[], int& jumlah) {
    ifstream file("data_barang.txt");
    Barang b;
    while (jumlah < MAKS &&
           getline(file, b.jenis) && getline(file, b.nama) &&
           getline(file, b.lokasi) && getline(file, b.deskripsi) &&
           getline(file, b.warna) && getline(file, b.kontak) &&
           getline(file, b.status)) {
        daftar[jumlah] = b;
        jumlah++;
    }
    file.close();
}

// Menulis ulang seluruh isi array ke file (dipakai setelah status barang berubah)
void simpanSemua(Barang daftar[], int jumlah) {
    ofstream file("data_barang.txt");   // tanpa ios::app, file ditimpa
    for (int i = 0; i < jumlah; i++) {
        file << daftar[i].jenis << endl
             << daftar[i].nama << endl
             << daftar[i].lokasi << endl
             << daftar[i].deskripsi << endl
             << daftar[i].warna << endl
             << daftar[i].kontak << endl
             << daftar[i].status << endl;
    }
    file.close();
}

// Menambahkan satu barang di akhir file
void simpanBarang(const Barang& b) {
    ofstream file("data_barang.txt", ios::app);
    file << b.jenis << endl
         << b.nama << endl
         << b.lokasi << endl
         << b.deskripsi << endl
         << b.warna << endl
         << b.kontak << endl
         << b.status << endl;
    file.close();
}

// REKURSI: mencari barang berdasarkan nama
// Mengembalikan posisi barang di array, atau -1 jika tidak ditemukan
int cariRekursif(Barang daftar[], int jumlah, string nama, int index) {
    if (index == jumlah) {               // kasus dasar: sudah sampai akhir, tidak ketemu
        return -1;
    }
    if (daftar[index].nama == nama) {    // kasus dasar: barang ditemukan
        return index;
    }
    return cariRekursif(daftar, jumlah, nama, index + 1);   // panggil diri sendiri
}

// Menampilkan tabel semua barang
void tampilkanTabel(Barang daftar[], int jumlah) {
    cout << left
         << setw(4)  << "No"     << "| "
         << setw(8)  << "Jenis"  << "| "
         << setw(12) << "Nama"   << "| "
         << setw(15) << "Lokasi" << "| "
         << setw(8)  << "Warna"  << "| "
         << setw(14) << "Kontak" << "| "
         << setw(12) << "Status" << "| "
         << "Deskripsi" << endl;
    cout << string(105, '-') << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << setw(4)  << i + 1             << "| "
             << setw(8)  << daftar[i].jenis   << "| "
             << setw(12) << daftar[i].nama    << "| "
             << setw(15) << daftar[i].lokasi  << "| "
             << setw(8)  << daftar[i].warna   << "| "
             << setw(14) << daftar[i].kontak  << "| "
             << setw(12) << daftar[i].status  << "| "
             << daftar[i].deskripsi << endl;
    }
    cout << "\nTotal barang: " << jumlah << endl;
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
                if (jumlah >= MAKS) {
                    cout << "\nPenyimpanan penuh." << endl;
                    break;
                }
                Barang b;
                b.status = "Menunggu";   // barang baru belum diserahkan
                if (pilihan == 1) {
                    b.jenis = "Hilang";
                    cout << "\n--- Laporkan Barang Hilang ---" << endl;
                } else {
                    b.jenis = "Temuan";
                    cout << "\n--- Laporkan Barang Temuan ---" << endl;
                }
                cout << "Nama barang        : "; getline(cin, b.nama);
                if (pilihan == 1) cout << "Lokasi kehilangan  : ";
                else              cout << "Lokasi ditemukan   : ";
                getline(cin, b.lokasi);
                cout << "Deskripsi          : "; getline(cin, b.deskripsi);
                cout << "Warna              : "; getline(cin, b.warna);
                cout << "Nomor kontak       : "; getline(cin, b.kontak);

                daftarBarang[jumlah] = b;
                jumlah++;
                simpanBarang(b);
                cout << "\nBarang \"" << b.nama << "\" berhasil dilaporkan." << endl;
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

                // REKURSI: cari posisi barang, mulai dari index 0
                int hasil = cariRekursif(daftarBarang, jumlah, nama, 0);

                if (hasil == -1) {
                    cout << "\nBarang \"" << nama << "\" tidak ditemukan." << endl;
                } else {
                    // POINTER: p menyimpan alamat barang yang kita temukan
                    Barang* p = &daftarBarang[hasil];

                    cout << "\nBarang ditemukan!" << endl;
                    cout << "Jenis            : " << p->jenis << endl;
                    cout << "Nama barang      : " << p->nama << endl;
                    cout << "Lokasi           : " << p->lokasi << endl;
                    cout << "Deskripsi        : " << p->deskripsi << endl;
                    cout << "Warna            : " << p->warna << endl;
                    cout << "Nomor kontak     : " << p->kontak << endl;
                    cout << "Status           : " << p->status << endl;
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
