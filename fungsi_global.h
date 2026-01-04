#ifndef FUNGSI_GLOBAL_H
#define FUNGSI_GLOBAL_H

#include <iostream>
#include <string>
#include <iomanip>
#include "barang.h"
#include "transaksi.h"
#include "diskon.h"
#include "user.h"

using namespace std;

// ==============================
// DEKLARASI VARIABEL GLOBAL
// ==============================
extern ArrayDinamisTransaksi riwayatTransaksi;
extern ArrayDinamisBarangPopuler barangPopuler;
extern AVLTreeDiskon avlDiskon;

// Circular Linked List untuk Barang
extern NodeBarang* head;

// Circular Linked List untuk Keranjang
extern NodeKeranjang* cartHead;

// Circular Doubly Linked List untuk Restock
struct RestockItem {
    Barang barang;
    int prioritas;
};

struct NodeRestock {
    RestockItem data;
    NodeRestock* next;
    NodeRestock* prev;
};
extern NodeRestock* restockHead;

// Circular Stack untuk undo
struct StackNode {
    NodeKeranjang* cartSnapshot;
    StackNode* next;
};
extern StackNode* topStack;

// Circular Queue
const int MAX_QUEUE = 100;
extern NodeKeranjang* checkoutQueue[MAX_QUEUE];
extern int frontQueue;
extern int rearQueue;

// Tree untuk Kategori
extern Kategori* rootKategori;

// User management
extern User* userHead;
extern User* currentUser;
extern bool isLoggedIn;

// ==============================
// FUNGSI BANTUAN GLOBAL
// ==============================
string getCurrentTime();

#endif