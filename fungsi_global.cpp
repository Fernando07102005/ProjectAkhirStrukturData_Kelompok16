#include "fungsi_global.h"

// ==============================
// DEFINISI VARIABEL GLOBAL
// ==============================
ArrayDinamisTransaksi riwayatTransaksi;
ArrayDinamisBarangPopuler barangPopuler;
AVLTreeDiskon avlDiskon;

NodeBarang* head = nullptr;
NodeKeranjang* cartHead = nullptr;
NodeRestock* restockHead = nullptr;
StackNode* topStack = nullptr;
NodeKeranjang* checkoutQueue[MAX_QUEUE];
int frontQueue = 0;
int rearQueue = 0;
Kategori* rootKategori = nullptr;

User* userHead = nullptr;
User* currentUser = nullptr;
bool isLoggedIn = false;

// ==============================
// FUNGSI BANTUAN GLOBAL
// ==============================
string getCurrentTime() {
    return "2024-12-15 10:00";
}