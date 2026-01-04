#include "transaksi.h"
#include "fungsi_global.h"
#include <fstream>
#include <sstream>

// ==============================
// IMPLEMENTASI CLASS KERANJANG ITEM
// ==============================
KeranjangItem::KeranjangItem() {
    jumlah = 0;
}

KeranjangItem::KeranjangItem(Barang b, int j) {
    barang = b;
    jumlah = j;
}

void KeranjangItem::tampil() {
    cout << left << setw(10) << barang.kode
         << setw(24) << barang.nama
         << setw(10) << jumlah
         << setw(10) << barang.harga
         << setw(10) << jumlah * barang.harga
         << endl;
}

// ==============================
// IMPLEMENTASI ARRAY DINAMIS TRANSAKSI
// ==============================
void ArrayDinamisTransaksi::reallocate(int newCapacity) {
    Transaksi* newData = new Transaksi[newCapacity];
    
    for (int i = 0; i < jumlah; i++) {
        newData[i] = data[i];
    }
    
    delete[] data;
    data = newData;
    kapasitas = newCapacity;
}

ArrayDinamisTransaksi::ArrayDinamisTransaksi() {
    kapasitas = 2;
    jumlah = 0;
    data = new Transaksi[kapasitas];
}

ArrayDinamisTransaksi::~ArrayDinamisTransaksi() {
    delete[] data;
}

void ArrayDinamisTransaksi::tambahTransaksi(const Transaksi& t) {
    if (jumlah == kapasitas) {
        reallocate(kapasitas * 2);
    }
    
    data[jumlah] = t;
    jumlah++;
}

void ArrayDinamisTransaksi::hapusTransaksi(int index) {
    if (index < 0 || index >= jumlah) {
        cout << "Indeks tidak valid!" << endl;
        return;
    }
    
    for (int i = index; i < jumlah - 1; i++) {
        data[i] = data[i + 1];
    }
    jumlah--;
    
    if (jumlah < kapasitas / 4 && kapasitas > 4) {
        reallocate(kapasitas / 2);
    }
}

Transaksi ArrayDinamisTransaksi::getTransaksi(int index) const {
    if (index < 0 || index >= jumlah) {
        return Transaksi();
    }
    return data[index];
}

int ArrayDinamisTransaksi::getJumlah() const {
    return jumlah;
}

int ArrayDinamisTransaksi::getKapasitas() const {
    return kapasitas;
}

void ArrayDinamisTransaksi::tampilkanSemua() const {
    if (jumlah == 0) {
        cout << "Belum ada transaksi." << endl;
        return;
    }
    
    cout << "=======================================================================\n";
    cout << "| No | KODE     | NAMA BARANG            | JUMLAH | TOTAL      | WAKTU |\n";
    cout << "=======================================================================\n";
    
    for (int i = 0; i < jumlah; i++) {
        cout << "| " << setw(2) << right << i+1 << " | "
             << left << setw(8) << data[i].kode << " | "
             << setw(22) << data[i].namaBarang << " | "
             << setw(6) << data[i].jumlah << " | "
             << setw(10) << fixed << setprecision(2) << data[i].total << " | "
             << setw(10) << data[i].waktu << " |\n";
    }
    cout << "=======================================================================\n";
    cout << "Total transaksi: " << jumlah << " | Kapasitas array: " << kapasitas << endl;
}

void ArrayDinamisTransaksi::simpanKeFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Gagal membuka file " << filename << endl;
        return;
    }
    
    for (int i = 0; i < jumlah; i++) {
        file << data[i].kode << ","
             << data[i].namaBarang << ","
             << data[i].jumlah << ","
             << data[i].total << ","
             << data[i].waktu << "\n";
    }
    
    file.close();
    cout << "Data transaksi tersimpan ke " << filename << endl;
}

void ArrayDinamisTransaksi::bacaDariFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File " << filename << " tidak ditemukan." << endl;
        return;
    }
    
    string line;
    while (getline(file, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);
        size_t pos4 = line.find(',', pos3 + 1);
        
        if (pos1 != string::npos && pos2 != string::npos && 
            pos3 != string::npos && pos4 != string::npos) {
            
            Transaksi t;
            t.kode = line.substr(0, pos1);
            t.namaBarang = line.substr(pos1 + 1, pos2 - pos1 - 1);
            t.jumlah = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
            t.total = stod(line.substr(pos3 + 1, pos4 - pos3 - 1));
            t.waktu = line.substr(pos4 + 1);
            
            tambahTransaksi(t);
        }
    }
    
    file.close();
    cout << "Data transaksi dibaca dari " << filename << endl;
}

void ArrayDinamisTransaksi::cariTransaksi(const string& kode) const {
    bool ditemukan = false;
    
    cout << "Hasil pencarian untuk kode: " << kode << endl;
    cout << "=======================================================================\n";
    cout << "| No | KODE     | NAMA BARANG            | JUMLAH | TOTAL      | WAKTU |\n";
    cout << "=======================================================================\n";
    
    for (int i = 0; i < jumlah; i++) {
        if (data[i].kode == kode) {
            cout << "| " << setw(2) << right << i+1 << " | "
                 << left << setw(8) << data[i].kode << " | "
                 << setw(22) << data[i].namaBarang << " | "
                 << setw(6) << data[i].jumlah << " | "
                 << setw(10) << fixed << setprecision(2) << data[i].total << " | "
                 << setw(10) << data[i].waktu << " |\n";
            ditemukan = true;
        }
    }
    
    if (!ditemukan) {
        cout << "|                      TRANSAKSI TIDAK DITEMUKAN                      |\n";
    }
    cout << "=======================================================================\n";
}

// ==============================
// IMPLEMENTASI ARRAY DINAMIS BARANG POPULER
// ==============================
void ArrayDinamisBarangPopuler::reallocate(int newCapacity) {
    BarangPopuler* newData = new BarangPopuler[newCapacity];
    
    for (int i = 0; i < jumlah; i++) {
        newData[i] = data[i];
    }
    
    delete[] data;
    data = newData;
    kapasitas = newCapacity;
}

void ArrayDinamisBarangPopuler::sortByTerjual() {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (data[j].terjual < data[j + 1].terjual) {
                BarangPopuler temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

ArrayDinamisBarangPopuler::ArrayDinamisBarangPopuler() {
    kapasitas = 5;
    jumlah = 0;
    data = new BarangPopuler[kapasitas];
}

ArrayDinamisBarangPopuler::~ArrayDinamisBarangPopuler() {
    delete[] data;
}

void ArrayDinamisBarangPopuler::tambahPenjualan(const string& kode, const string& nama, int jumlahTerjual, double harga) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].kode == kode) {
            data[i].terjual += jumlahTerjual;
            data[i].totalPendapatan += (jumlahTerjual * harga);
            sortByTerjual();
            return;
        }
    }
    
    if (jumlah == kapasitas) {
        reallocate(kapasitas * 2);
    }
    
    data[jumlah].kode = kode;
    data[jumlah].nama = nama;
    data[jumlah].terjual = jumlahTerjual;
    data[jumlah].totalPendapatan = jumlahTerjual * harga;
    jumlah++;
    
    sortByTerjual();
}

void ArrayDinamisBarangPopuler::tampilkanTop5() const {
    if (jumlah == 0) {
        cout << "Belum ada data penjualan." << endl;
        return;
    }
    
    int limit = (jumlah < 5) ? jumlah : 5;
    
    cout << "============================================================\n";
    cout << "|                  5 BARANG TERPOPULER                    |\n";
    cout << "============================================================\n";
    cout << "| Peringkat | KODE     | NAMA BARANG            | TERJUAL  |\n";
    cout << "============================================================\n";
    
    for (int i = 0; i < limit; i++) {
        cout << "| " << setw(9) << right << i+1 << " | "
             << left << setw(8) << data[i].kode << " | "
             << setw(22) << data[i].nama << " | "
             << setw(8) << data[i].terjual << " |\n";
    }
    cout << "============================================================\n";
}

void ArrayDinamisBarangPopuler::tampilkanSemua() const {
    if (jumlah == 0) {
        cout << "Belum ada data penjualan." << endl;
        return;
    }
    
    cout << "================================================================================\n";
    cout << "|                      DAFTAR BARANG POPULER                                 |\n";
    cout << "================================================================================\n";
    cout << "| KODE     | NAMA BARANG            | TERJUAL | TOTAL PENDAPATAN |\n";
    cout << "================================================================================\n";
    
    for (int i = 0; i < jumlah; i++) {
        cout << "| " << left << setw(8) << data[i].kode << " | "
             << setw(22) << data[i].nama << " | "
             << setw(7) << data[i].terjual << " | "
             << setw(16) << fixed << setprecision(2) << data[i].totalPendapatan << " |\n";
    }
    cout << "================================================================================\n";
    cout << "Total barang: " << jumlah << " | Kapasitas array: " << kapasitas << endl;
}

int ArrayDinamisBarangPopuler::getJumlah() const {
    return jumlah;
}

int ArrayDinamisBarangPopuler::getKapasitas() const {
    return kapasitas;
}

// ==============================
// FUNGSI CIRCULAR LINKED LIST KERANJANG
// ==============================
extern NodeKeranjang* cartHead; // Deklarasi di fungsi_global.h

void tambahKeranjang(KeranjangItem ki) {
    NodeKeranjang* baru = new NodeKeranjang;
    baru->data = ki;

    if (!cartHead) {
        cartHead = baru;
        baru->next = cartHead;
    } else {
        NodeKeranjang* temp = cartHead;
        while (temp->next != cartHead)
            temp = temp->next;
        temp->next = baru;
        baru->next = cartHead;
    }

    // enqueueCart(baru); // Fungsi ini didefinisikan di file lain
    cout << "Barang berhasil ditambahkan ke keranjang!\n";
}

void hapusKeranjang(string kode) {
    if (!cartHead) {
        cout << "Keranjang kosong.\n";
        return;
    }

    NodeKeranjang* curr = cartHead;
    NodeKeranjang* prev = nullptr;

    do {
        if (curr->data.barang.kode == kode) {
            if (!prev) {
                if (cartHead->next == cartHead) {
                    delete cartHead;
                    cartHead = nullptr;
                } else {
                    NodeKeranjang* last = cartHead;
                    while (last->next != cartHead) last = last->next;
                    cartHead = cartHead->next;
                    last->next = cartHead;
                    delete curr;
                }
            } else {
                prev->next = curr->next;
                delete curr;
            }
            cout << "Barang berhasil dihapus dari keranjang.\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    } while (curr != cartHead);

    cout << "Barang tidak ditemukan di keranjang.\n";
}

NodeKeranjang* cariKeranjangRec(NodeKeranjang* start, NodeKeranjang* current, string kode) {
    if (!current) return nullptr;
    if (current->data.barang.kode == kode) return current;
    if (current->next == start) return nullptr;
    return cariKeranjangRec(start, current->next, kode);
}

NodeKeranjang* cariKeranjang(string kode) {
    return cariKeranjangRec(cartHead, cartHead, kode);
}

void hapusSemuaKeranjang() {
    if (!cartHead) return;
    
    NodeKeranjang* temp = cartHead;
    NodeKeranjang* nextNode;
    
    do {
        nextNode = temp->next;
        delete temp;
        temp = nextNode;
    } while (temp != cartHead);
    
    cartHead = nullptr;
}

void lihatAntrianCheckout() {
    // Fungsi ini membutuhkan queue dari fungsi_global.h
    cout << "Fungsi lihatAntrianCheckout membutuhkan queue.\n";
}

void checkoutFromQueue() {
    // Fungsi ini membutuhkan queue dari fungsi_global.h
    cout << "Fungsi checkoutFromQueue membutuhkan queue.\n";
}

void simpanKeranjang() {
    ofstream file("keranjang.txt");
    if (!cartHead) return;

    NodeKeranjang* temp = cartHead;
    do {
        file << temp->data.barang.kode << ","
             << temp->data.barang.nama << ","
             << temp->data.jumlah << ","
             << temp->data.barang.harga << "\n";
        temp = temp->next;
    } while (temp != cartHead);
    file.close();
    cout << "Keranjang tersimpan ke keranjang.txt\n";
}

void bacaKeranjang() {
    ifstream file("keranjang.txt");
    if (!file.is_open()) return;

    string kode, nama, jumlahStr, hargaStr;
    while (getline(file, kode, ',')) {
        getline(file, nama, ',');
        getline(file, jumlahStr, ',');
        getline(file, hargaStr);

        Barang b(kode, nama, "", stoi(jumlahStr), stod(hargaStr));
        KeranjangItem ki(b, stoi(jumlahStr));
        tambahKeranjang(ki);
    }
    file.close();
}