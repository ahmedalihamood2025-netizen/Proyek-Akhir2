#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;

struct Barang {
    string nama;
    string lokasi;
    string deskripsi;
    string warna;
    string kontak;
};

// Membaca semua data yang tersimpan dari file saat program dimulai.
void muatData(vector<Barang>& daftar) {
    ifstream file("data_barang.txt");
    Barang b;
    while (getline(file, b.nama) && getline(file, b.lokasi) &&
           getline(file, b.deskripsi) && getline(file, b.warna) &&
           getline(file, b.kontak)) {
        daftar.push_back(b);
    }
    file.close();
}

// Menambahkan satu data di akhir file.
void simpanBarang(const Barang& b) {
    ofstream file("data_barang.txt", ios::app);
    file << b.nama << endl
         << b.lokasi << endl
         << b.deskripsi << endl
         << b.warna << endl
         << b.kontak << endl;
    file.close();
}

int main() {
    vector<Barang> daftarBarang;
    int pilihan;

    muatData(daftarBarang);

    do {
        cout << "\n===== SISTEM INFORMASI BARANG HILANG DAN TEMUAN =====" << endl;
        cout << "1. [Penemu]  Laporkan barang temuan" << endl;
        cout << "2. [Pemilik] Lihat daftar barang hilang" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                Barang b;
                cout << "\n--- Laporkan Barang Temuan ---" << endl;
                cout << "Nama barang        : "; getline(cin, b.nama);
                cout << "Lokasi ditemukan   : "; getline(cin, b.lokasi);
                cout << "Deskripsi          : "; getline(cin, b.deskripsi);
                cout << "Warna              : "; getline(cin, b.warna);
                cout << "Nomor kontak       : "; getline(cin, b.kontak);

                daftarBarang.push_back(b);
                simpanBarang(b);
                cout << "\nBarang \"" << b.nama << "\" berhasil dilaporkan." << endl;
                break;
            }
            case 2:
                if (daftarBarang.empty()) {
                    cout << "\nBelum ada barang yang dilaporkan." << endl;
                } else {
                    cout << "\n--- Daftar Barang Hilang ---" << endl;
                    cout << left
                         << setw(4)  << "No"     << "| "
                         << setw(12) << "Nama"   << "| "
                         << setw(15) << "Lokasi" << "| "
                         << setw(8)  << "Warna"  << "| "
                         << setw(14) << "Kontak" << "| "
                         << "Deskripsi" << endl;
                    cout << string(80, '-') << endl;

                    for (int i = 0; i < daftarBarang.size(); i++) {
                        cout << setw(4)  << i + 1                  << "| "
                             << setw(12) << daftarBarang[i].nama   << "| "
                             << setw(15) << daftarBarang[i].lokasi << "| "
                             << setw(8)  << daftarBarang[i].warna  << "| "
                             << setw(14) << daftarBarang[i].kontak << "| "
                             << daftarBarang[i].deskripsi << endl;
                    }
                    cout << "\nTotal barang: " << daftarBarang.size() << endl;
                }
                break;
            case 0:
                cout << "\nTerima kasih. Program selesai." << endl;
                break;
            default:
                cout << "\nPilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
