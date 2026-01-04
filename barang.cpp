#include "barang.h"
#include "fungsi_global.h"
#include <fstream>

// ==============================
// IMPLEMENTASI CLASS BARANG
// ==============================
Barang::Barang() {
    kode = "";
    nama = "";
    kategori = "";
    stok = 0;
    harga = 0.0;
}

Barang::Barang(string k, string n, string cat, int s, double h) {
    kode = k;
    nama = n;
    kategori = cat;
    stok = s;
    harga = h;
}

void Barang::tampil() {
    cout << left << setw(10) << kode
         << setw(24) << nama
         << setw(15) << kategori
         << setw(10) << harga
         << setw(5) << stok << endl;
}

// ==============================
// FUNGSI CIRCULAR LINKED LIST BARANG
// ==============================
extern NodeBarang* head; // Deklarasi di fungsi_global.h

void tambahBarang(Barang b) {
    NodeBarang* baru = new NodeBarang;
    baru->data = b;
    
    if (!head) {
        head = baru;
        baru->next = head;
    } else {
        NodeBarang* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = baru;
        baru->next = head;
    }
}

void hapusBarang(string kode) {
    if (!head) {
        cout << "Belum ada barang.\n";
        return;
    }
    
    NodeBarang* curr = head;
    NodeBarang* prev = nullptr;
    
    do {
        if (curr->data.kode == kode) break;
        prev = curr;
        curr = curr->next;
    } while (curr != head);
    
    if (curr->data.kode != kode) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }
    
    if (curr->next == head && prev == nullptr) {
        delete head;
        head = nullptr;
    } 
    else if (curr == head) {
        NodeBarang* last = head;
        while (last->next != head) {
            last = last->next;
        }
        head = head->next;
        last->next = head;
        delete curr;
    }
    else {
        prev->next = curr->next;
        delete curr;
    }
    
    cout << "Barang berhasil dihapus.\n";
}

NodeBarang* cariBarangRec(NodeBarang* start, NodeBarang* current, string kode) {
    if (!current) return nullptr;
    if (current->data.kode == kode) return current;
    if (current->next == start) return nullptr;
    return cariBarangRec(start, current->next, kode);
}

NodeBarang* cariBarang(string kode) {
    return cariBarangRec(head, head, kode);
}

void daftarBarang() {
    if (!head) {
        cout << "Belum ada barang.\n";
        return;
    }

    cout << "================================================================================\n";
    cout << "| KODE     | NAMA BARANG            | KATEGORI       | HARGA     | STOK |\n";
    cout << "================================================================================\n";

    NodeBarang* temp = head;
    do {
        cout << "| " << left << setw(8) << temp->data.kode
             << "| " << setw(24) << temp->data.nama
             << "| " << setw(15) << temp->data.kategori
             << "| " << setw(10) << temp->data.harga
             << "| " << setw(5) << temp->data.stok
             << "|\n";
        temp = temp->next;
    } while (temp != head);

    cout << "================================================================================\n";
}

void hapusSemuaBarang() {
    if (!head) return;
    
    NodeBarang* temp = head;
    NodeBarang* nextNode;
    
    do {
        nextNode = temp->next;
        delete temp;
        temp = nextNode;
    } while (temp != head);
    
    head = nullptr;
}

void simpanBarang() {
    ofstream file("barang.txt");
    if (!head) {
        file.close();
        return;
    }
    
    NodeBarang* temp = head;
    do {
        file << temp->data.kode << ","
             << temp->data.nama << ","
             << temp->data.kategori << ","
             << temp->data.stok << ","
             << temp->data.harga << "\n";
        temp = temp->next;
    } while (temp != head);
    
    file.close();
    cout << "Data barang tersimpan ke barang.txt\n";
}

void bacaBarang() {
    ifstream file("barang.txt");
    if (!file.is_open()) return;

    string kode, nama, kategori, stokStr, hargaStr;
    while (getline(file, kode, ',')) {
        getline(file, nama, ',');
        getline(file, kategori, ',');
        getline(file, stokStr, ',');
        getline(file, hargaStr);

        Barang b(kode, nama, kategori, stoi(stokStr), stod(hargaStr));
        tambahBarang(b);
    }
    file.close();
}

void editBarang() {
    if (!head) {
        cout << "Belum ada barang.\n";
        return;
    }

    string kode;
    cout << "Masukkan kode barang yang akan diedit: ";
    getline(cin, kode);

    NodeBarang* barang = cariBarang(kode);
    if (!barang) {
        cout << "Barang tidak ditemukan.\n";
        return;
    }

    cout << "Barang ditemukan:\n";
    cout << "+---------+----------------------+----------------+-------+-------+\n";
    cout << "| KODE    | NAMA                 | KATEGORI       | STOK  | HARGA |\n";
    cout << "+---------+----------------------+----------------+-------+-------+\n";
    cout << "| " << left << setw(8) << barang->data.kode
         << "| " << setw(21) << barang->data.nama
         << "| " << setw(16) << barang->data.kategori
         << "| " << setw(6) << barang->data.stok
         << "| " << setw(5) << barang->data.harga
         << "|\n";
    cout << "+---------+----------------------+----------------+-------+-------+\n";

    cout << "Masukkan data baru (tekan Enter untuk tidak diubah):\n";
    
    string nama, kategori;
    int stok;
    double harga;

    cout << "Nama        : "; getline(cin, nama);
    if (!nama.empty()) barang->data.nama = nama;

    cout << "Kategori    : "; getline(cin, kategori);
    if (!kategori.empty()) barang->data.kategori = kategori;

    cout << "Stok        : "; 
    string stokStr;
    getline(cin, stokStr);
    if (!stokStr.empty()) {
        stok = stoi(stokStr);
        barang->data.stok = stok;
    }

    cout << "Harga       : "; 
    string hargaStr;
    getline(cin, hargaStr);
    if (!hargaStr.empty()) {
        harga = stod(hargaStr);
        barang->data.harga = harga;
    }

    cout << "\nBarang berhasil diupdate!\n";
}

const int MAX_PRELOAD = 3;
Barang preload[MAX_PRELOAD] = {
    Barang("AT001","Buku Tulis","Alat Tulis",50,12000),
    Barang("AT002","Pensil","Alat Tulis",60,3000),
    Barang("AT003","Pulpen","Alat Tulis",100,7000)
};

void loadPreloadBarang() {
    for(int i=0;i<MAX_PRELOAD;i++){
        tambahBarang(preload[i]);
    }
}