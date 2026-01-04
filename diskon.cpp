#include "diskon.h"
#include <algorithm>

// ==============================
// IMPLEMENTASI STRUCT DISKON
// ==============================
Diskon::Diskon() : kode(""), nama(""), minPembelian(0), persenDiskon(0), prioritas(0) {}

Diskon::Diskon(string k, string n, double min, double persen, int p)
    : kode(k), nama(n), minPembelian(min), persenDiskon(persen), prioritas(p) {}

void Diskon::tampil() {
    cout << left << setw(10) << kode
         << setw(20) << nama
         << setw(15) << minPembelian
         << setw(10) << persenDiskon << "%"
         << setw(10) << prioritas << endl;
}

bool Diskon::operator<(const Diskon& other) const {
    return minPembelian < other.minPembelian;
}

bool Diskon::operator>(const Diskon& other) const {
    return minPembelian > other.minPembelian;
}

bool Diskon::operator==(const Diskon& other) const {
    return minPembelian == other.minPembelian;
}

// ==============================
// IMPLEMENTASI AVL TREE NODE
// ==============================
AVLDiskonNode::AVLDiskonNode(Diskon d) : data(d), height(1), left(nullptr), right(nullptr) {}

// ==============================
// IMPLEMENTASI AVL TREE
// ==============================
AVLTreeDiskon::AVLTreeDiskon() : root(nullptr) {}

AVLTreeDiskon::~AVLTreeDiskon() {
    clearRec(root);
}

int AVLTreeDiskon::getHeight(AVLDiskonNode* node) {
    return node ? node->height : 0;
}

int AVLTreeDiskon::getBalance(AVLDiskonNode* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

int AVLTreeDiskon::max(int a, int b) {
    return (a > b) ? a : b;
}

AVLDiskonNode* AVLTreeDiskon::rightRotate(AVLDiskonNode* y) {
    AVLDiskonNode* x = y->left;
    AVLDiskonNode* T2 = x->right;
    
    // Lakukan rotasi
    x->right = y;
    y->left = T2;
    
    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    
    return x;
}

AVLDiskonNode* AVLTreeDiskon::leftRotate(AVLDiskonNode* x) {
    AVLDiskonNode* y = x->right;
    AVLDiskonNode* T2 = y->left;
    
    // Lakukan rotasi
    y->left = x;
    x->right = T2;
    
    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    
    return y;
}

AVLDiskonNode* AVLTreeDiskon::insertRec(AVLDiskonNode* node, Diskon diskon) {
    // 1. BST insert biasa
    if (!node) return new AVLDiskonNode(diskon);
    
    if (diskon < node->data) {
        node->left = insertRec(node->left, diskon);
    } else if (diskon > node->data) {
        node->right = insertRec(node->right, diskon);
    } else {
        return node; // Duplikat tidak diizinkan
    }
    
    // 2. Update height
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    
    // 3. Dapatkan balance factor
    int balance = getBalance(node);
    
    // 4. Lakukan rotasi jika perlu
    
    // Left Left Case
    if (balance > 1 && diskon < node->left->data) {
        return rightRotate(node);
    }
    
    // Right Right Case
    if (balance < -1 && diskon > node->right->data) {
        return leftRotate(node);
    }
    
    // Left Right Case
    if (balance > 1 && diskon > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // Right Left Case
    if (balance < -1 && diskon < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;
}

AVLDiskonNode* AVLTreeDiskon::cariDiskonRec(AVLDiskonNode* node, double total) {
    if (!node) return nullptr;
    
    AVLDiskonNode* result = nullptr;
    
    if (total >= node->data.minPembelian) {
        // Diskon ini berlaku, simpan sebagai candidate
        result = node;
        
        // Coba cari diskon dengan threshold lebih besar
        AVLDiskonNode* rightResult = cariDiskonRec(node->right, total);
        if (rightResult) {
            result = rightResult;
        }
    } else {
        // Cari diskon dengan threshold lebih kecil
        result = cariDiskonRec(node->left, total);
    }
    
    return result;
}

void AVLTreeDiskon::inorderRec(AVLDiskonNode* node) {
    if (!node) return;
    
    inorderRec(node->left);
    cout << "| " << left << setw(10) << node->data.kode
         << "| " << setw(20) << node->data.nama
         << "| Rp " << setw(12) << fixed << setprecision(2) << node->data.minPembelian
         << "| " << setw(8) << node->data.persenDiskon << "%"
         << "| " << setw(9) << node->data.prioritas
         << "| h:" << setw(2) << node->height 
         << ", b:" << setw(2) << getBalance(node) << " |" << endl;
    inorderRec(node->right);
}

int AVLTreeDiskon::countNodesRec(AVLDiskonNode* node) {
    if (!node) return 0;
    return 1 + countNodesRec(node->left) + countNodesRec(node->right);
}

void AVLTreeDiskon::printTreeRec(AVLDiskonNode* node, int space) {
    const int SPACING = 8;
    
    if (!node) return;
    
    space += SPACING;
    
    // Process right child first
    printTreeRec(node->right, space);
    
    // Print current node
    cout << endl;
    for (int i = SPACING; i < space; i++) {
        cout << " ";
    }
    cout << "Rp " << node->data.minPembelian << " (" << node->data.persenDiskon << "%)" 
         << " [h:" << node->height << ",b:" << getBalance(node) << "]" << endl;
    
    // Process left child
    printTreeRec(node->left, space);
}

void AVLTreeDiskon::clearRec(AVLDiskonNode* node) {
    if (!node) return;
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

bool AVLTreeDiskon::checkBalanced(AVLDiskonNode* node) {
    if (!node) return true;
    
    int balance = getBalance(node);
    if (balance < -1 || balance > 1) return false;
    
    return checkBalanced(node->left) && checkBalanced(node->right);
}

void AVLTreeDiskon::tambahDiskon(Diskon diskon) {
    root = insertRec(root, diskon);
}

Diskon* AVLTreeDiskon::cariDiskonValid(double totalBelanja) {
    AVLDiskonNode* result = cariDiskonRec(root, totalBelanja);
    return result ? &result->data : nullptr;
}

double AVLTreeDiskon::hitungDiskon(double totalBelanja) {
    Diskon* diskon = cariDiskonValid(totalBelanja);
    if (diskon) {
        return totalBelanja * (diskon->persenDiskon / 100);
    }
    return 0;
}

void AVLTreeDiskon::tampilkanSemuaDiskon() {
    if (!root) {
        cout << "Belum ada aturan diskon.\n";
        return;
    }
    
    cout << "\n-------------------------------------------------------------------------------------------\n";
    cout << "               DAFTAR DISKON (AVL TREE - TERURUT BERDASARKAN MINIMAL PEMBELIAN)\n";
    cout << "\n===========================================================================================\n";
    cout << "| KODE      | NAMA DISKON          | MINIMAL PEMBELIAN | DISKON   | PRIORITAS |  AVL INFO  |\n";
    cout << "\n===========================================================================================\n";
    inorderRec(root);
    cout << "=============================================================================================\n";
    cout << "Total aturan diskon: " << countNodes() << endl;
    cout << "Tinggi AVL Tree: " << getHeight() << endl;
}

void AVLTreeDiskon::tampilkanStrukturAVL() {
    if (!root) {
        cout << "AVL Tree kosong.\n";
        return;
    }
    
    cout << "\n---------------------------------------------\n";
    cout << "           STRUKTUR AVL TREE DISKON\n";
    cout << "\n---------------------------------------------\n";
    cout << "Legenda: [h: height, b: balance factor]\n";
    cout << "\n---------------------------------------------\n";
    
    printTreeRec(root);
    
    cout << "\n---------------------------------------------\n";
    cout << "Informasi AVL Tree:\n";
    cout << "Total node: " << countNodes() << endl;
    cout << "Tinggi tree: " << getHeight() << endl;
    cout << "Apakah seimbang: " << (isBalanced() ? "YA" : "TIDAK") << endl;
}

int AVLTreeDiskon::countNodes() {
    return countNodesRec(root);
}

int AVLTreeDiskon::getHeight() {
    return getHeight(root);
}

bool AVLTreeDiskon::isBalanced() {
    return checkBalanced(root);
}

void AVLTreeDiskon::loadDiskonDefault() {
    clearRec(root);
    root = nullptr;
    
    // Tambah diskon default
    tambahDiskon(Diskon("D001", "Diskon Awal", 100000, 5, 1));
    tambahDiskon(Diskon("D002", "Diskon Silver", 250000, 10, 2));
    tambahDiskon(Diskon("D003", "Diskon Gold", 500000, 15, 3));
    tambahDiskon(Diskon("D004", "Diskon Platinum", 1000000, 20, 4));
    tambahDiskon(Diskon("D005", "Diskon Spesial", 3000000, 25, 5));
}