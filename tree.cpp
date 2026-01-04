#include "tree.h"

// ==============================
// IMPLEMENTASI KATEGORI
// ==============================
Kategori::Kategori(string n) {
    nama = n;
    left = right = child = nullptr;
}

Kategori* tambahKategori(Kategori* node, string namaParent, string namaBaru) {
    if (!node) return nullptr;

    if (node->nama == namaParent) {
        if (!node->child) {
            node->child = new Kategori(namaBaru);
        } else {
            Kategori* temp = node->child;
            while (temp->right) temp = temp->right;
            temp->right = new Kategori(namaBaru);
        }
        return node;
    }

    tambahKategori(node->child, namaParent, namaBaru);
    tambahKategori(node->right, namaParent, namaBaru);
    return node;
}

Kategori* cariKategori(Kategori* node, string nama) {
    if (!node) return nullptr;
    if (node->nama == nama) return node;

    Kategori* hasil = cariKategori(node->child, nama);
    if (hasil) return hasil;

    return cariKategori(node->right, nama);
}

bool hapusKategori(Kategori*& node, string nama) {
    if (!node) return false;
    if (node->nama == nama) {
        if (node->child) {
            Kategori* temp = node->child;
            while (temp->right) temp = temp->right;
            temp->right = node->right;
            node = node->child;
        } else {
            node = node->right;
        }
        return true;
    }

    if (hapusKategori(node->child, nama)) return true;
    return hapusKategori(node->right, nama);
}

void tampilKategori(Kategori* node, int level) {
    if (!node) return;
    cout << string(level*4, '-') << node->nama << endl;
    tampilKategori(node->child, level+1);
    tampilKategori(node->right, level);
}