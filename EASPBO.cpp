#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// 1. DEPENDENCY (Ketergantungan)
// Class KalkulatorPajak digunakan sementara oleh class lain (ProdukKopi)
// sebagai parameter method, tanpa memiliki hubungan kepemilikan.

class KalkulatorPajak {
public:
    double hitungPajak(double harga) {
        return harga * 0.11; // Contoh: Pajak PPN 11%
    }
};

// =================================================================
// 2. ASSOCIATION (Asosiasi)
// Class Supplier berdiri sendiri. ProdukKopi "mengetahui" Supplier-nya,
// tapi jika ProdukKopi dihapus, Supplier tetap ada.
// =================================================================
class Supplier {
private:
    string namaSupplier;
public:
    Supplier(string nama) : namaSupplier(nama) {}
    string getNama() { return namaSupplier; }
};

// =================================================================
// 3. INHERITANCE (Pewarisan) - LEVEL 1 (Base Class)
// =================================================================
class ProdukKopi {
protected:
    int id;
    string namaKopi;
    double hargaDasar;
    Supplier* supplier; // Asosiasi dengan Supplier

public:
    ProdukKopi(int id, string nama, double harga, Supplier* supp) 
        : id(id), namaKopi(nama), hargaDasar(harga), supplier(supp) {}

    // Virtual destructor wajib ada jika menggunakan polimorfisme
    virtual ~ProdukKopi() {}

    int getId() { return id; }
    
    // Setter untuk Update Data
    void setNama(string nama) { namaKopi = nama; }
    void setHarga(double harga) { hargaDasar = harga; }

    // Virtual method (Polimorfisme)
    virtual double hitungHargaJual() {
        return hargaDasar;
    }

    // Method menggunakan Dependency
    double hitungHargaDenganPajak(KalkulatorPajak& calc) {
        return hitungHargaJual() + calc.hitungPajak(hitungHargaJual());
    }

    // Virtual method (Polimorfisme)
    virtual void tampilkanInfo() {
        cout << "ID Kopi     : " << id << endl;
        cout << "Tipe        : Kopi Mentah (Green Bean)" << endl;
        cout << "Nama Kopi   : " << namaKopi << endl;
        cout << "Supplier    : " << (supplier != nullptr ? supplier->getNama() : "Tidak Ada") << endl;
        cout << "Harga Dasar : Rp" << fixed << setprecision(0) << hargaDasar << endl;
    }
};

// =================================================================
// INHERITANCE - LEVEL 2
// =================================================================
class KopiRoasting : public ProdukKopi {
protected:
    string levelRoasting;
    double biayaRoasting;

public:
    KopiRoasting(int id, string nama, double harga, Supplier* supp, string level, double biaya) 
        : ProdukKopi(id, nama, harga, supp), levelRoasting(level), biayaRoasting(biaya) {}

    void setLevelRoasting(string level) { levelRoasting = level; }

    double hitungHargaJual() override {
        return ProdukKopi::hitungHargaJual() + biayaRoasting;
    }

    void tampilkanInfo() override {
        cout << "ID Kopi     : " << id << endl;
        cout << "Tipe        : Kopi Roasting" << endl;
        cout << "Nama Kopi   : " << namaKopi << endl;
        cout << "Supplier    : " << (supplier != nullptr ? supplier->getNama() : "Tidak Ada") << endl;
        cout << "Level Roast : " << levelRoasting << endl;
        cout << "Harga Jual  : Rp" << hitungHargaJual() << endl;
    }
};

// =================================================================
// INHERITANCE - LEVEL 3
// =================================================================
class KopiEkspor : public KopiRoasting {
private:
    string negaraTujuan;
    double pajakEkspor;

public:
    KopiEkspor(int id, string nama, double harga, Supplier* supp, string level, double biaya, string negara, double pajak)
        : KopiRoasting(id, nama, harga, supp, level, biaya), negaraTujuan(negara), pajakEkspor(pajak) {}

    void setNegara(string negara) { negaraTujuan = negara; }

    double hitungHargaJual() override {
        return KopiRoasting::hitungHargaJual() + pajakEkspor;
    }

    void tampilkanInfo() override {
        cout << "ID Kopi     : " << id << endl;
        cout << "Tipe        : Kopi Ekspor" << endl;
        cout << "Nama Kopi   : " << namaKopi << endl;
        cout << "Tujuan      : " << negaraTujuan << endl;
        cout << "Harga Total : Rp" << hitungHargaJual() << endl;
    }
};

// =================================================================
// 4. COMPOSITION (Komposisi)
// Class TokoKopi MEMILIKI (owns) objek-objek ProdukKopi.
// TokoKopi bertanggung jawab membuat (Create) dan menghancurkan (Delete) data.
// Jika TokoKopi hancur, semua data ProdukKopi di dalamnya ikut hancur.
// =================================================================
class TokoKopi {
private:
    vector<ProdukKopi*> inventaris; // Polimorfisme: Menyimpan berbagai jenis kopi dalam 1 wadah
    int nextId;
    Supplier* supplierDefault;
    KalkulatorPajak kalkulator; // Digunakan untuk dependency test

public:
    TokoKopi(Supplier* supp) : nextId(1), supplierDefault(supp) {}

    // Destructor: Menghapus semua memori yang dialokasikan (Sifat Composition)
    ~TokoKopi() {
        for (auto kopi : inventaris) {
            delete kopi;
        }
        inventaris.clear();
    }

    // --- CREATE ---
    void tambahData() {
        int pilihan;
        cout << "\nPilih Jenis Kopi:\n1. Green Bean\n2. Roasting\n3. Ekspor\nPilihan: ";
        cin >> pilihan;
        cin.ignore(); // Membersihkan buffer input

        string nama, level, negara;
        double harga, biaya, pajak;

        cout << "Masukkan Nama Kopi: ";
        getline(cin, nama);
        cout << "Masukkan Harga Dasar: ";
        cin >> harga;

        if (pilihan == 1) {
            inventaris.push_back(new ProdukKopi(nextId++, nama, harga, supplierDefault));
            cout << "Data Green Bean berhasil ditambahkan!\n";
        } else if (pilihan == 2) {
            cin.ignore();
            cout << "Masukkan Level Roasting (e.g., Medium): ";
            getline(cin, level);
            cout << "Masukkan Biaya Roasting: ";
            cin >> biaya;
            inventaris.push_back(new KopiRoasting(nextId++, nama, harga, supplierDefault, level, biaya));
            cout << "Data Kopi Roasting berhasil ditambahkan!\n";
        } else if (pilihan == 3) {
            cin.ignore();
            cout << "Masukkan Level Roasting: ";
            getline(cin, level);
            cout << "Masukkan Biaya Roasting: ";
            cin >> biaya;
            cin.ignore();
            cout << "Masukkan Negara Tujuan: ";
            getline(cin, negara);
            cout << "Masukkan Pajak Ekspor: ";
            cin >> pajak;
            inventaris.push_back(new KopiEkspor(nextId++, nama, harga, supplierDefault, level, biaya, negara, pajak));
            cout << "Data Kopi Ekspor berhasil ditambahkan!\n";
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    }

    // --- READ --- (Menerapkan Polimorfisme)
    void lihatData() {
        if (inventaris.empty()) {
            cout << "\n[ Inventaris Kosong ]\n";
            return;
        }
        cout << "\n=== DAFTAR INVENTARIS KOPI ===\n";
        for (auto kopi : inventaris) {
            cout << "------------------------------\n";
            kopi->tampilkanInfo(); // Call Polimorfik
            // Contoh implementasi Dependency di sini:
            cout << "Harga + PPN (11%) : Rp" << kopi->hitungHargaDenganPajak(kalkulator) << endl;
        }
        cout << "------------------------------\n";
    }

    // --- UPDATE ---
    void updateData() {
        int targetId;
        cout << "\nMasukkan ID Kopi yang ingin diupdate: ";
        cin >> targetId;

        for (auto kopi : inventaris) {
            if (kopi->getId() == targetId) {
                string namaBaru;
                double hargaBaru;
                
                cin.ignore();
                cout << "Masukkan Nama Kopi Baru: ";
                getline(cin, namaBaru);
                cout << "Masukkan Harga Dasar Baru: ";
                cin >> hargaBaru;

                kopi->setNama(namaBaru);
                kopi->setHarga(hargaBaru);
                cout << "Data berhasil diupdate!\n";
                return;
            }
        }
        cout << "Kopi dengan ID " << targetId << " tidak ditemukan!\n";
    }

    // --- DELETE ---
    void hapusData() {
        int targetId;
        cout << "\nMasukkan ID Kopi yang ingin dihapus: ";
        cin >> targetId;

        for (auto it = inventaris.begin(); it != inventaris.end(); ++it) {
            if ((*it)->getId() == targetId) {
                delete *it; // Hapus dari memori heap (mencegah memory leak)
                inventaris.erase(it); // Hapus dari vector
                cout << "Data berhasil dihapus!\n";
                return;
            }
        }
        cout << "Kopi dengan ID " << targetId << " tidak ditemukan!\n";
    }
};

// =================================================================
// MAIN FUNCTION (Entry Point)
// =================================================================
int main() {
    // Membuat objek Supplier (Asosiasi: Supplier hidup independen di luar ProdukKopi)
    Supplier supp("PT Petani Makmur");
    
    // Membuat objek TokoKopi yang dikelola secara Komposisi
    TokoKopi toko(&supp);
    
    int menu;
    do {
        cout << "\n=== SISTEM MANAJEMEN TOKO KOPI ===" << endl;
        cout << "1. Tambah Produk (Create)" << endl;
        cout << "2. Lihat Produk (Read)" << endl;
        cout << "3. Update Produk (Update)" << endl;
        cout << "4. Hapus Produk (Delete)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> menu;

        switch (menu) {
            case 1: toko.tambahData(); break;
            case 2: toko.lihatData(); break;
            case 3: toko.updateData(); break;
            case 4: toko.hapusData(); break;
            case 0: cout << "Keluar dari program. Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (menu != 0);

    return 0;
}