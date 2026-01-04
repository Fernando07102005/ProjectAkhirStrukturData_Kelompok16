#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <string>

using namespace std;

// ==============================
// STRUCT untuk Kategori (Tree)
// ==============================
struct Kategori {
    string nama;
    Kategori* left;
    Kategori* right;
    Kategori* child;

    Kategori(string n);
};

// Deklarasi fungsi untuk Tree Kategori
Kategori* tambahKategori(Kategori* node, string namaParent, string namaBaru);
Kategori* cariKategori(Kategori* node, string nama);
bool hapusKategori(Kategori*& node, string nama);
void tampilKategori(Kategori* node, int level);

#endif