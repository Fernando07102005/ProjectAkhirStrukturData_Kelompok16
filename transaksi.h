#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include "barang.h"

using namespace std;

// ==============================
// CLASS Keranjang
// ==============================
class KeranjangItem {
public:
    Barang barang;
    int jumlah;

    KeranjangItem();
    KeranjangItem(Barang b, int j);
    void tampil();
};

// ======================================
// STRUCT untuk Transaksi
// =====================================
struct Transaksi {
    string kode;
    string namaBarang;
    int jumlah;
    double total;
    string waktu;
};

// ==============================
// CLASS Array Dinamis Transaksi
// ==============================
class ArrayDinamisTransaksi {
private:
    Transaksi* data;
    int kapasitas;
    int jumlah;
    
    void reallocate(int newCapacity);
    
public:
    ArrayDinamisTransaksi();
    ~ArrayDinamisTransaksi();
    
    void tambahTransaksi(const Transaksi& t);
    void hapusTransaksi(int index);
    Transaksi getTransaksi(int index) const;
    int getJumlah() const;
    int getKapasitas() const;
    void tampilkanSemua() const;
    void simpanKeFile(const string& filename) const;
    void bacaDariFile(const string& filename);
    void cariTransaksi(const string& kode) const;
};

// ==============================
// CLASS untuk Array Dinamis Barang Populer
// ==============================
class ArrayDinamisBarangPopuler {
private:
    struct BarangPopuler {
        string kode;
        string nama;
        int terjual;
        double totalPendapatan;
    };
    
    BarangPopuler* data;
    int kapasitas;
    int jumlah;
    
    void reallocate(int newCapacity);
    void sortByTerjual();
    
public:
    ArrayDinamisBarangPopuler();
    ~ArrayDinamisBarangPopuler();
    
    void tambahPenjualan(const string& kode, const string& nama, int jumlahTerjual, double harga);
    void tampilkanTop5() const;
    void tampilkanSemua() const;
    int getJumlah() const;
    int getKapasitas() const;
};

// Deklarasi struktur untuk linked list keranjang
struct NodeKeranjang {
    KeranjangItem data;
    NodeKeranjang* next;
};

// Deklarasi fungsi untuk transaksi
void tambahKeranjang(KeranjangItem ki);
void hapusKeranjang(string kode);
NodeKeranjang* cariKeranjang(string kode);
void hapusSemuaKeranjang();
void lihatAntrianCheckout();
void checkoutFromQueue();
void simpanKeranjang();
void bacaKeranjang();

#endif