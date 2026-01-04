#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

// ==============================
// CLASS BARANG
// ==============================
class Barang {
public:
    string kode;
    string nama;
    string kategori;
    int stok;
    double harga;

    Barang() {
        kode = "";
        nama = "";
        kategori = "";
        stok = 0;
        harga = 0.0;
    }

    Barang(string k, string n, string cat, int s, double h) {
        kode = k;
        nama = n;
        kategori = cat;
        stok = s;
        harga = h;
    }

    void tampil() {
        cout << left << setw(10) << kode
             << setw(24) << nama
             << setw(15) << kategori
             << setw(10) << harga
             << setw(5) << stok << endl;
    }
};

// ==============================
// CLASS Keranjang
// ==============================
class KeranjangItem {
public:
    Barang barang;
    int jumlah;

    KeranjangItem() {
        jumlah = 0;
    }

    KeranjangItem(Barang b, int j) {
        barang = b;
        jumlah = j;
    }

    void tampil() {
        cout << left << setw(10) << barang.kode
             << setw(24) << barang.nama
             << setw(10) << jumlah
             << setw(10) << barang.harga
             << setw(10) << jumlah * barang.harga
             << endl;
    }
};

// ======================================
// STRUCT untuk Transaksi (array dinamis)
// =====================================
struct Transaksi {
    string kode;
    string namaBarang;
    int jumlah;
    double total;
    string waktu;
};

// ==============================
// CLASS Transaksi
// ==============================
class ArrayDinamisTransaksi {
private:
    Transaksi* data;
    int kapasitas;
    int jumlah;
    
    void reallocate(int newCapacity) {
        Transaksi* newData = new Transaksi[newCapacity];
        
        for (int i = 0; i < jumlah; i++) {
            newData[i] = data[i];
        }
        
        delete[] data;
        data = newData;
        kapasitas = newCapacity;
    }
    
public:
    ArrayDinamisTransaksi() {
        kapasitas = 2;
        jumlah = 0;
        data = new Transaksi[kapasitas];
    }
    
    ~ArrayDinamisTransaksi() {
        delete[] data;
    }
    
    void tambahTransaksi(const Transaksi& t) {
        if (jumlah == kapasitas) {
            reallocate(kapasitas * 2);
        }
        
        data[jumlah] = t;
        jumlah++;
    }
    
    void hapusTransaksi(int index) {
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
    
    Transaksi getTransaksi(int index) const {
        if (index < 0 || index >= jumlah) {
            return Transaksi();
        }
        return data[index];
    }
    
    int getJumlah() const {
        return jumlah;
    }
    
    int getKapasitas() const {
        return kapasitas;
    }
    
    void tampilkanSemua() const {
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
    
    void simpanKeFile(const string& filename) const {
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
    
    void bacaDariFile(const string& filename) {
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
    
    void cariTransaksi(const string& kode) const {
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
    
    void reallocate(int newCapacity) {
        BarangPopuler* newData = new BarangPopuler[newCapacity];
        
        for (int i = 0; i < jumlah; i++) {
            newData[i] = data[i];
        }
        
        delete[] data;
        data = newData;
        kapasitas = newCapacity;
    }
    
    void sortByTerjual() {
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
    
public:
    ArrayDinamisBarangPopuler() {
        kapasitas = 5;
        jumlah = 0;
        data = new BarangPopuler[kapasitas];
    }
    
    ~ArrayDinamisBarangPopuler() {
        delete[] data;
    }
    
    void tambahPenjualan(const string& kode, const string& nama, int jumlahTerjual, double harga) {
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
    
    void tampilkanTop5() const {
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
    
    void tampilkanSemua() const {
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
    
    int getJumlah() const {
        return jumlah;
    }
    
    int getKapasitas() const {
        return kapasitas;
    }
};

// ==============================
// STRUCT DISKON untuk AVL TREE
// ==============================
struct Diskon {
    string kode;
    string nama;
    double minPembelian;    
    double persenDiskon;
    int prioritas;
    
    Diskon() : kode(""), nama(""), minPembelian(0), persenDiskon(0), prioritas(0) {}
    
    Diskon(string k, string n, double min, double persen, int p)
        : kode(k), nama(n), minPembelian(min), persenDiskon(persen), prioritas(p) {}
    
    void tampil() {
        cout << left << setw(10) << kode
             << setw(20) << nama
             << setw(15) << minPembelian
             << setw(10) << persenDiskon << "%"
             << setw(10) << prioritas << endl;
    }
    
    // Untuk perbandingan di AVL Tree
    bool operator<(const Diskon& other) const {
        return minPembelian < other.minPembelian;
    }
    
    bool operator>(const Diskon& other) const {
        return minPembelian > other.minPembelian;
    }
    
    bool operator==(const Diskon& other) const {
        return minPembelian == other.minPembelian;
    }
};

// ==============================
// AVL TREE NODE untuk DISKON
// ==============================
struct AVLDiskonNode {
    Diskon data;
    int height;
    AVLDiskonNode* left;
    AVLDiskonNode* right;
    
    AVLDiskonNode(Diskon d) : data(d), height(1), left(nullptr), right(nullptr) {}
};

// ==============================
// CLASS AVL TREE untuk DISKON
// ==============================
class AVLTreeDiskon {
private:
    AVLDiskonNode* root;
    
    // Helper functions
    int getHeight(AVLDiskonNode* node) {
        return node ? node->height : 0;
    }
    
    int getBalance(AVLDiskonNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }
    
    int max(int a, int b) {
        return (a > b) ? a : b;
    }
    
    // Rotasi kanan
    AVLDiskonNode* rightRotate(AVLDiskonNode* y) {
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
    
    // Rotasi kiri
    AVLDiskonNode* leftRotate(AVLDiskonNode* x) {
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
    
    // Insert rekursif dengan balancing
    AVLDiskonNode* insertRec(AVLDiskonNode* node, Diskon diskon) {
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
    
    // Cari diskon yang berlaku untuk total tertentu
    AVLDiskonNode* cariDiskonRec(AVLDiskonNode* node, double total) {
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
    
    // Traversal inorder untuk menampilkan semua diskon
    void inorderRec(AVLDiskonNode* node) {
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
    
    // Hitung total node
    int countNodesRec(AVLDiskonNode* node) {
        if (!node) return 0;
        return 1 + countNodesRec(node->left) + countNodesRec(node->right);
    }
    
    // Print tree visual
    void printTreeRec(AVLDiskonNode* node, int space = 0) {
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
    
    // Hapus semua node (destructor helper)
    void clearRec(AVLDiskonNode* node) {
        if (!node) return;
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }
    
public:
    AVLTreeDiskon() : root(nullptr) {}
    
    ~AVLTreeDiskon() {
        clearRec(root);
    }
    
    // Public methods
    void tambahDiskon(Diskon diskon) {
        root = insertRec(root, diskon);
    }
    
    Diskon* cariDiskonValid(double totalBelanja) {
        AVLDiskonNode* result = cariDiskonRec(root, totalBelanja);
        return result ? &result->data : nullptr;
    }
    
    double hitungDiskon(double totalBelanja) {
        Diskon* diskon = cariDiskonValid(totalBelanja);
        if (diskon) {
            return totalBelanja * (diskon->persenDiskon / 100);
        }
        return 0;
    }
    
    void tampilkanSemuaDiskon() {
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
    
    void tampilkanStrukturAVL() {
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
    
    // Utility methods
    int countNodes() {
        return countNodesRec(root);
    }
    
    int getHeight() {
        return getHeight(root);
    }
    
    bool isBalanced() {
        return checkBalanced(root);
    }
    
    bool checkBalanced(AVLDiskonNode* node) {
        if (!node) return true;
        
        int balance = getBalance(node);
        if (balance < -1 || balance > 1) return false;
        
        return checkBalanced(node->left) && checkBalanced(node->right);
    }
    
    // Demo: Tambah beberapa diskon default
    void loadDiskonDefault() {
        clearRec(root);
        root = nullptr;
        
        // Tambah diskon default
        tambahDiskon(Diskon("D001", "Diskon Awal", 100000, 5, 1));
        tambahDiskon(Diskon("D002", "Diskon Silver", 250000, 10, 2));
        tambahDiskon(Diskon("D003", "Diskon Gold", 500000, 15, 3));
        tambahDiskon(Diskon("D004", "Diskon Platinum", 1000000, 20, 4));
        tambahDiskon(Diskon("D005", "Diskon Spesial", 3000000, 25, 5));
    }
};

// ==============================
// STRUCT HUFFMAN NODE untuk Circular Linked List
// ==============================
struct HuffmanNode {
    char karakter;
    int frekuensi;
    HuffmanNode* left;
    HuffmanNode* right;
    
    HuffmanNode(char ch, int freq) : karakter(ch), frekuensi(freq), left(nullptr), right(nullptr) {}
};

// ==============================
// CIRCULAR LINKED LIST PRIORITY QUEUE untuk Huffman
// ==============================
struct MinHeapNode {
    HuffmanNode* huffmanNode;
    MinHeapNode* next;
    
    MinHeapNode(HuffmanNode* node) : huffmanNode(node), next(nullptr) {}
};

class CircularPriorityQueue {
private:
    MinHeapNode* head;
    int size;
    
public:
    CircularPriorityQueue() : head(nullptr), size(0) {}
    
    void push(HuffmanNode* newNode) {
        MinHeapNode* newMinNode = new MinHeapNode(newNode);
        
        if (!head) {
            head = newMinNode;
            newMinNode->next = head;
        } 
        else if (newNode->frekuensi < head->huffmanNode->frekuensi) {
            MinHeapNode* last = head;
            while (last->next != head) {
                last = last->next;
            }
            
            newMinNode->next = head;
            head = newMinNode;
            last->next = head;
        } 
        else {
            MinHeapNode* current = head;
            MinHeapNode* prev = nullptr;
            
            do {
                if (newNode->frekuensi < current->huffmanNode->frekuensi) {
                    break;
                }
                prev = current;
                current = current->next;
            } while (current != head);
            
            newMinNode->next = current;
            if (prev) prev->next = newMinNode;
        }
        size++;
    }
    
    HuffmanNode* pop() {
        if (!head) return nullptr;
        
        HuffmanNode* node = head->huffmanNode;
        
        if (head->next == head) {
            delete head;
            head = nullptr;
        } else {
            MinHeapNode* last = head;
            while (last->next != head) {
                last = last->next;
            }
            
            MinHeapNode* toDelete = head;
            head = head->next;
            last->next = head;
            delete toDelete;
        }
        
        size--;
        return node;
    }
    
    int getSize() {
        return size;
    }
    
    bool isEmpty() {
        return size == 0;
    }
};

// ==============================
// CLASS HUFFMAN TREE dengan Circular Linked List
// ==============================
class HuffmanTree {
private:
    HuffmanNode* root;
    
    struct CodeNode {
        char karakter;
        string kode;
        CodeNode* next;
        
        CodeNode(char ch, string c) : karakter(ch), kode(c), next(nullptr) {}
    };
    
    CodeNode* codeHead;
    
    void generateCodes(HuffmanNode* node, string code) {
        if (!node) return;
        
        if (!node->left && !node->right) {
            CodeNode* newNode = new CodeNode(node->karakter, code);
            
            if (!codeHead) {
                codeHead = newNode;
                newNode->next = codeHead;
            } else {
                CodeNode* temp = codeHead;
                while (temp->next != codeHead) {
                    temp = temp->next;
                }
                temp->next = newNode;
                newNode->next = codeHead;
            }
        }
        
        generateCodes(node->left, code + "0");
        generateCodes(node->right, code + "1");
    }
    
    void printTree(HuffmanNode* node, int level = 0) {
        if (!node) return;
        
        printTree(node->right, level + 1);
        
        for (int i = 0; i < level * 4; i++) {
            cout << " ";
        }
        
        if (node->karakter == '\0') {
            cout << "[F:" << node->frekuensi << "]" << endl;
        } else if (node->karakter == ' ') {
            cout << "[SPACE:F:" << node->frekuensi << "]" << endl;
        } else if (node->karakter == '\n') {
            cout << "[NEWLINE:F:" << node->frekuensi << "]" << endl;
        } else {
            cout << "[" << node->karakter << ":F:" << node->frekuensi << "]" << endl;
        }
        
        printTree(node->left, level + 1);
    }
    
    void deleteTree(HuffmanNode* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
    
    void deleteCodes() {
        if (!codeHead) return;
        
        CodeNode* temp = codeHead;
        CodeNode* nextNode;
        
        do {
            nextNode = temp->next;
            delete temp;
            temp = nextNode;
        } while (temp != codeHead);
        
        codeHead = nullptr;
    }
    
public:
    HuffmanTree() : root(nullptr), codeHead(nullptr) {}
    
    ~HuffmanTree() {
        deleteTree(root);
        deleteCodes();
    }
    
    void buildTree(string data) {
        const int MAX_CHAR = 256;
        int freq[MAX_CHAR] = {0};
        
        for (char ch : data) {
            freq[(unsigned char)ch]++;
        }
        
        CircularPriorityQueue pq;
        
        for (int i = 0; i < MAX_CHAR; i++) {
            if (freq[i] > 0) {
                pq.push(new HuffmanNode((char)i, freq[i]));
            }
        }
        
        while (pq.getSize() > 1) {
            HuffmanNode* left = pq.pop();
            HuffmanNode* right = pq.pop();
            
            HuffmanNode* parent = new HuffmanNode('\0', left->frekuensi + right->frekuensi);
            parent->left = left;
            parent->right = right;
            
            pq.push(parent);
        }
        
        root = pq.pop();
        
        deleteCodes();
        generateCodes(root, "");
    }
    
    void printHuffmanCodes() {
        if (!codeHead) {
            cout << "Belum ada kode Huffman\n";
            return;
        }
        
        cout << "\nKODE HUFFMAN (Circular Linked List):\n";
        cout << "====================================\n";
        cout << "| Karakter | Frekuensi | Kode     |\n";
        cout << "====================================\n";
        
        int totalCodes = 0;
        CodeNode* temp = codeHead;
        
        do {
            totalCodes++;
            temp = temp->next;
        } while (temp != codeHead);
        
        struct CodeData {
            char karakter;
            int frekuensi;
            string kode;
        };
        
        CodeData* codesArray = new CodeData[totalCodes];
        temp = codeHead;
        
        for (int i = 0; i < totalCodes; i++) {
            codesArray[i].karakter = temp->karakter;
            codesArray[i].kode = temp->kode;
            codesArray[i].frekuensi = findFrequency(root, temp->karakter);
            temp = temp->next;
        }
        
        for (int i = 0; i < totalCodes - 1; i++) {
            for (int j = 0; j < totalCodes - i - 1; j++) {
                if (codesArray[j].frekuensi < codesArray[j + 1].frekuensi) {
                    CodeData temp = codesArray[j];
                    codesArray[j] = codesArray[j + 1];
                    codesArray[j + 1] = temp;
                }
            }
        }
        
        for (int i = 0; i < totalCodes; i++) {
            string displayChar;
            char ch = codesArray[i].karakter;
            
            if (ch == ' ') displayChar = "SPACE";
            else if (ch == '\n') displayChar = "NEWLINE";
            else if (ch == '\t') displayChar = "TAB";
            else displayChar = string(1, ch);
            
            cout << "| " << left << setw(9) << displayChar
                 << "| " << setw(10) << codesArray[i].frekuensi
                 << "| " << setw(9) << codesArray[i].kode
                 << "|\n";
        }
        cout << "====================================\n";
        
        delete[] codesArray;
    }
    
    int findFrequency(HuffmanNode* node, char ch) {
        if (!node) return 0;
        if (node->karakter == ch) return node->frekuensi;
        
        int leftFreq = findFrequency(node->left, ch);
        if (leftFreq > 0) return leftFreq;
        
        return findFrequency(node->right, ch);
    }
    
    void printTreeStructure() {
        if (!root) {
            cout << "Pohon Huffman kosong!\n";
            return;
        }
        
        cout << "\nSTRUKTUR POHON HUFFMAN (Circular Implementation):\n";
        cout << "==================================================\n";
        printTree(root);
        cout << "==================================================\n";
    }
    
    string getCode(char ch) {
        if (!codeHead) return "";
        
        CodeNode* temp = codeHead;
        do {
            if (temp->karakter == ch) {
                return temp->kode;
            }
            temp = temp->next;
        } while (temp != codeHead);
        
        return "";
    }
    
    string encode(string data) {
        string encoded = "";
        for (char ch : data) {
            string code = getCode(ch);
            if (!code.empty()) {
                encoded += code;
            }
        }
        return encoded;
    }
    
    double calculateCompressionRatio(string originalData) {
        string encoded = encode(originalData);
        int originalBits = originalData.length() * 8;
        int compressedBits = encoded.length();
        
        if (originalBits == 0) return 0.0;
        
        double ratio = (1.0 - (double)compressedBits / originalBits) * 100.0;
        return ratio;
    }
    
    void displayCodeList() {
        if (!codeHead) {
            cout << "Circular linked list kode kosong\n";
            return;
        }
        
        cout << "\nCircular Linked List Kode Huffman:\n";
        cout << "Head -> ";
        
        CodeNode* temp = codeHead;
        int count = 0;
        do {
            cout << temp->karakter << ":" << temp->kode;
            temp = temp->next;
            if (temp != codeHead) {
                cout << " -> ";
            }
            count++;
            if (count > 20) break;
        } while (temp != codeHead);
        
        cout << " -> Head\n";
        cout << "Total kode: " << count << endl;
    }
};

// ==============================
// STRUCT untuk User (Circular Linked List)
// ==============================
struct User {
    string username;
    string password;
    string role;
    User* next;
    
    User(string u, string p, string r) : username(u), password(p), role(r), next(nullptr) {}
};

// ==============================
// DEKLARASI VARIABEL GLOBAL
// ==============================
ArrayDinamisTransaksi riwayatTransaksi;
ArrayDinamisBarangPopuler barangPopuler;
AVLTreeDiskon avlDiskon;

// Circular Linked List untuk Barang
struct Node {
    Barang data;
    Node* next;
};
Node* head = nullptr;

// Circular Linked List untuk Keranjang
struct NodeKeranjang {
    KeranjangItem data;
    NodeKeranjang* next;
};
NodeKeranjang* cartHead = nullptr;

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
NodeRestock* restockHead = nullptr;

// Circular Stack untuk undo
struct StackNode {
    NodeKeranjang* cartSnapshot;
    StackNode* next;
};
StackNode* topStack = nullptr;

// Circular Queue
const int MAX_QUEUE = 100;
NodeKeranjang* checkoutQueue[MAX_QUEUE];
int frontQueue = 0;
int rearQueue = 0;

// Tree untuk Kategori
struct Kategori {
    string nama;
    Kategori* left;
    Kategori* right;
    Kategori* child;

    Kategori(string n) {
        nama = n;
        left = right = child = nullptr;
    }
};
Kategori* rootKategori = nullptr;

// User management
User* userHead = nullptr;
User* currentUser = nullptr;
bool isLoggedIn = false;

// ==============================
// FUNGSI BANTUAN
// ==============================
string getCurrentTime() {
    // Fungsi sederhana untuk mendapatkan waktu
    return "2024-12-15 10:00"; // Format sederhana
}

// ==============================
// FUNGSI USER MANAGEMENT
// ==============================
void tambahUser(string username, string password, string role) {
    User* baru = new User(username, password, role);
    
    if (!userHead) {
        userHead = baru;
        baru->next = userHead;
    } else {
        User* temp = userHead;
        while (temp->next != userHead) {
            temp = temp->next;
        }
        temp->next = baru;
        baru->next = userHead;
    }
}

User* cariUser(string username) {
    if (!userHead) return nullptr;
    
    User* temp = userHead;
    do {
        if (temp->username == username) {
            return temp;
        }
        temp = temp->next;
    } while (temp != userHead);
    
    return nullptr;
}

void loadDefaultUsers() {
    tambahUser("admin", "admin123", "admin");
    tambahUser("kasir", "kasir123", "user");
}

void simpanUsersKeFile() {
    ofstream file("users.txt");
    if (!userHead) {
        file.close();
        return;
    }
    
    User* temp = userHead;
    do {
        file << temp->username << ","
             << temp->password << ","
             << temp->role << "\n";
        temp = temp->next;
    } while (temp != userHead);
    
    file.close();
}

void bacaUsersDariFile() {
    ifstream file("users.txt");
    if (!file.is_open()) return;

    string username, password, role;
    while (getline(file, username, ',')) {
        getline(file, password, ',');
        getline(file, role);
        tambahUser(username, password, role);
    }
    file.close();
}

// ==============================
// FUNGSI LOGIN & LOGOUT
// ==============================
bool login() {
    string username, password;
    
    cout << "\n";
    cout << "+----------------------------------------+\n";
    cout << "|            LOGIN SISTEM                |\n";
    cout << "+----------------------------------------+\n";
    
    cout << "\nMasukkan Username: ";
    getline(cin, username);
    
    cout << "Masukkan Password: ";
    getline(cin, password);
    
    User* user = cariUser(username);
    if (user && user->password == password) {
        currentUser = user;
        isLoggedIn = true;
        
        cout << "\n";
        cout << "+----------------------------------------+\n";
        cout << "|           LOGIN BERHASIL!              |\n";
        cout << "+--------------------------------------- +\n";
        cout << "| Role: " << left << setw(31) << user->role << "  |\n";
        cout << "| Username: " << left << setw(28) << user->username << " |\n";
        cout << "+----------------------------------------+\n";
        
        cout << "\nTekan Enter untuk melanjutkan...";
        cin.ignore();
        return true;
    } else {
        cout << "\n";
        cout << "+----------------------------------------+\n";
        cout << "|      LOGIN GAGAL!                      |\n";
        cout << "| Username atau password salah           |\n";
        cout << "+----------------------------------------+\n";
        
        cout << "\nTekan Enter untuk mencoba lagi...";
        cin.ignore();
        return false;
    }
}

void logout() {
    cout << "\n";
    cout << "+----------------------------------------+\n";
    cout << "|           LOGOUT BERHASIL!             |\n";
    cout << "| " << left << setw(23) << currentUser->username << "|\n";
    cout << "+----------------------------------------+\n";
    
    currentUser = nullptr;
    isLoggedIn = false;
    
    cout << "\nTekan Enter untuk kembali ke menu login...";
    cin.ignore();
}

// ==============================
// FUNGSI CIRCULAR LINKED LIST BARANG
// ==============================
void tambahBarang(Barang b) {
    Node* baru = new Node;
    baru->data = b;
    
    if (!head) {
        head = baru;
        baru->next = head;
    } else {
        Node* temp = head;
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
    
    Node* curr = head;
    Node* prev = nullptr;
    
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
        Node* last = head;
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

Node* cariBarangRec(Node* start, Node* current, string kode) {
    if (!current) return nullptr;
    if (current->data.kode == kode) return current;
    if (current->next == start) return nullptr;
    return cariBarangRec(start, current->next, kode);
}

Node* cariBarang(string kode) {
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

    Node* temp = head;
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
    
    Node* temp = head;
    Node* nextNode;
    
    do {
        nextNode = temp->next;
        delete temp;
        temp = nextNode;
    } while (temp != head);
    
    head = nullptr;
}

// ==============================
// FUNGSI CIRCULAR LINKED LIST KERANJANG
// ==============================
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

NodeKeranjang* cariKeranjangRec(NodeKeranjang* start, NodeKeranjang* current, string kode) {
    if (!current) return nullptr;
    if (current->data.barang.kode == kode) return current;
    if (current->next == start) return nullptr;
    return cariKeranjangRec(start, current->next, kode);
}

NodeKeranjang* cariKeranjang(string kode) {
    return cariKeranjangRec(cartHead, cartHead, kode);
}

// ==============================
// FUNGSI CIRCULAR DOUBLY LINKED LIST RESTOCK
// ==============================
void tambahRestock(RestockItem ri) {
    NodeRestock* baru = new NodeRestock;
    baru->data = ri;
    
    if (!restockHead) {
        restockHead = baru;
        baru->next = baru;
        baru->prev = baru;
    } else {
        NodeRestock* current = restockHead;
        bool inserted = false;
        
        do {
            if (ri.prioritas > current->data.prioritas) {
                baru->next = current;
                baru->prev = current->prev;
                current->prev->next = baru;
                current->prev = baru;
                
                if (current == restockHead) {
                    restockHead = baru;
                }
                inserted = true;
                break;
            }
            current = current->next;
        } while (current != restockHead);
        
        if (!inserted) {
            baru->next = restockHead;
            baru->prev = restockHead->prev;
            restockHead->prev->next = baru;
            restockHead->prev = baru;
        }
    }
    cout << "Barang berhasil ditambahkan ke daftar restock.\n";
}

void ambilPrioritasTertinggi() {
    if (!restockHead) {
        cout << "Daftar restock kosong.\n";
        return;
    }
    
    cout << "Barang dengan prioritas tertinggi:\n";
    cout << "Kode: " << restockHead->data.barang.kode
         << ", Nama: " << restockHead->data.barang.nama
         << ", Stok: " << restockHead->data.barang.stok
         << ", Prioritas: " << restockHead->data.prioritas << "\n";
    
    NodeRestock* toDelete = restockHead;
    
    if (restockHead->next == restockHead) {
        restockHead = nullptr;
    } else {
        restockHead->prev->next = restockHead->next;
        restockHead->next->prev = restockHead->prev;
        restockHead = restockHead->next;
    }
    
    delete toDelete;
}

void lihatDaftarRestock() {
    if (!restockHead) {
        cout << "Daftar restock kosong.\n";
        return;
    }
    
    cout << "===========================================\n";
    cout << "| KODE     | NAMA BARANG        | STOK | PRIORITAS |\n";
    cout << "===========================================\n";
    
    NodeRestock* temp = restockHead;
    do {
        cout << "| " << left << setw(8) << temp->data.barang.kode
             << "| " << setw(18) << temp->data.barang.nama
             << "| " << setw(5) << temp->data.barang.stok
             << "| " << setw(9) << temp->data.prioritas
             << "|\n";
        temp = temp->next;
    } while (temp != restockHead);
    
    cout << "===========================================\n";
}

void hapusSemuaRestock() {
    if (!restockHead) return;
    
    NodeRestock* temp = restockHead;
    NodeRestock* nextNode;
    
    do {
        nextNode = temp->next;
        delete temp;
        temp = nextNode;
    } while (temp != restockHead);
    
    restockHead = nullptr;
}

// ==============================
// FUNGSI CIRCULAR STACK
// ==============================
void pushUndo(NodeKeranjang* cart) {
    StackNode* baru = new StackNode;
    baru->cartSnapshot = cart;
    
    if (!topStack) {
        topStack = baru;
        baru->next = topStack;
    } else {
        baru->next = topStack;
        
        StackNode* last = topStack;
        while (last->next != topStack) {
            last = last->next;
        }
        
        last->next = baru;
        topStack = baru;
    }
}

NodeKeranjang* popUndo() {
    if (!topStack) return nullptr;
    
    StackNode* toPop = topStack;
    NodeKeranjang* cartPrev = toPop->cartSnapshot;
    
    if (topStack->next == topStack) {
        topStack = nullptr;
    } else {
        StackNode* prev = topStack;
        while (prev->next != topStack) {
            prev = prev->next;
        }
        
        prev->next = topStack->next;
        topStack = topStack->next;
    }
    
    delete toPop;
    return cartPrev;
}

void hapusSemuaStack() {
    if (!topStack) return;
    
    StackNode* temp = topStack;
    StackNode* nextNode;
    
    do {
        nextNode = temp->next;
        delete temp;
        temp = nextNode;
    } while (temp != topStack);
    
    topStack = nullptr;
}

// ==============================
// FUNGSI CIRCULAR QUEUE
// ==============================
bool isQueueEmpty() {
    return frontQueue == rearQueue;
}

bool isQueueFull() {
    return (rearQueue + 1) % MAX_QUEUE == frontQueue;
}

void enqueueCart(NodeKeranjang* item) {
    if (isQueueFull()) {
        cout << "Antrian checkout penuh!\n";
        return;
    }
    checkoutQueue[rearQueue] = item;
    rearQueue = (rearQueue + 1) % MAX_QUEUE;
}

NodeKeranjang* dequeueCart() {
    if (isQueueEmpty()) return nullptr;
    NodeKeranjang* item = checkoutQueue[frontQueue];
    frontQueue = (frontQueue + 1) % MAX_QUEUE;
    return item;
}

// ==============================
// FUNGSI SIMPAN DAN BACA FILE
// ==============================
void simpanBarang() {
    ofstream file("barang.txt");
    if (!head) {
        file.close();
        return;
    }
    
    Node* temp = head;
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

void tambahKeranjang(KeranjangItem ki);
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

void simpanRestock() {
    ofstream file("restock.txt");
    if (!restockHead) {
        file.close();
        return;
    }
    
    NodeRestock* temp = restockHead;
    do {
        file << temp->data.barang.kode << ","
             << temp->data.barang.nama << ","
             << temp->data.barang.stok << ","
             << temp->data.prioritas << "\n";
        temp = temp->next;
    } while (temp != restockHead);
    
    file.close();
    cout << "Daftar restock tersimpan ke restock.txt\n";
}

void bacaRestock() {
    ifstream file("restock.txt");
    if (!file.is_open()) return;

    string kode, nama, stokStr, prioritasStr;
    while (getline(file, kode, ',')) {
        getline(file, nama, ',');
        getline(file, stokStr, ',');
        getline(file, prioritasStr);

        Barang b(kode, nama, "", stoi(stokStr), 0);
        RestockItem ri = {b, stoi(prioritasStr)};
        tambahRestock(ri);
    }
    file.close();
}

// ==============================
// FUNGSI KELOLA DATA BARANG
// ==============================
void editBarang() {
    if (!head) {
        cout << "Belum ada barang.\n";
        return;
    }

    string kode;
    cout << "Masukkan kode barang yang akan diedit: ";
    getline(cin, kode);

    Node* barang = cariBarang(kode);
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

// ==============================
// FUNGSI KERANJANG & TRANSAKSI
// ==============================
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

    enqueueCart(baru);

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

void lihatAntrianCheckout() {
    if (isQueueEmpty()) { 
        cout << "Antrian checkout kosong.\n"; 
        return; 
    }

    cout << "===========================KERANJANG====================================\n";
    cout << "| KODE     | NAMA BARANG            | JUMLAH   | HARGA    | TOTAL    |\n";
    cout << "------------------------------------------------------------------------\n";

    int idx = frontQueue;
    while (idx != rearQueue) {
        NodeKeranjang* temp = checkoutQueue[idx];
        cout << "| " << left << setw(8) << temp->data.barang.kode
             << "| " << setw(24) << temp->data.barang.nama
             << "| " << setw(9) << temp->data.jumlah
             << "| " << setw(9) << temp->data.barang.harga
             << "| " << setw(9) << temp->data.jumlah * temp->data.barang.harga
             << "|\n";
        idx = (idx + 1) % MAX_QUEUE;
    }

    cout << "============================================================\n";
}

void checkoutFromQueue() {
    if (isQueueEmpty()) { 
        cout << "Tidak ada antrian checkout.\n"; 
        return; 
    }

    pushUndo(cartHead);

    double totalTransaksi = 0;
    
    while (!isQueueEmpty()) {
        NodeKeranjang* curr = dequeueCart();
        
        if (!curr) continue;
        
        Node* barangList = cariBarang(curr->data.barang.kode);
        if (barangList) {
            barangList->data.stok -= curr->data.jumlah;
            
            Transaksi t;
            t.kode = curr->data.barang.kode;
            t.namaBarang = curr->data.barang.nama;
            t.jumlah = curr->data.jumlah;
            t.total = curr->data.jumlah * curr->data.barang.harga;
            t.waktu = getCurrentTime();
            
            riwayatTransaksi.tambahTransaksi(t);
            
            barangPopuler.tambahPenjualan(
                curr->data.barang.kode,
                curr->data.barang.nama,
                curr->data.jumlah,
                curr->data.barang.harga
            );
            
            totalTransaksi += t.total;
        }

        if (!cartHead) {
            delete curr;
            continue;
        }
        
        if (curr == cartHead) {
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
            NodeKeranjang* temp = cartHead;
            NodeKeranjang* prev = nullptr;
            bool found = false;
            
            do {
                if (temp == curr) {
                    found = true;
                    if (prev) prev->next = temp->next;
                    delete temp;
                    break;
                }
                prev = temp;
                temp = temp->next;
            } while (temp != cartHead);
            
            if (!found) delete curr;
        }
    }

    double diskon = avlDiskon.hitungDiskon(totalTransaksi);
    double totalSetelahDiskon = totalTransaksi - diskon;
    
    cout << "\n=============================================\n";
    cout << "              CHECKOUT SELESAI!\n";
    cout << "\n=============================================\n";
    cout << "Total transaksi: Rp " << fixed << setprecision(2) << totalTransaksi << endl;
    
    if (diskon > 0) {
        cout << "Diskon yang didapat: Rp " << diskon << endl;
        cout << "Total setelah diskon: Rp " << totalSetelahDiskon << endl;
        
        Transaksi t;
        t.kode = "DISKON";
        t.namaBarang = "Potongan Diskon";
        t.jumlah = 1;
        t.total = -diskon;
        t.waktu = getCurrentTime();
        riwayatTransaksi.tambahTransaksi(t);
    } else {
        cout << "Tidak ada diskon yang berlaku\n";
    }
    cout << "\n=============================================\n";
}

void undoTransaksi() {
    NodeKeranjang* prevCart = popUndo();
    if (!prevCart) {
        cout << "Tidak ada transaksi untuk di-undo.\n";
        return;
    }

    NodeKeranjang* temp = prevCart;
    if (temp) {
        do {
            Node* barangList = cariBarang(temp->data.barang.kode);
            if (barangList) barangList->data.stok += temp->data.jumlah;
            temp = temp->next;
        } while (temp != prevCart);
    }

    cout << "Transaksi terakhir berhasil di-undo.\n";
}

// ==============================
// FUNGSI MANAJEMEN KATEGORI
// ==============================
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

void tampilKategori(Kategori* node, int level=0) {
    if (!node) return;
    cout << string(level*4, '-') << node->nama << endl;
    tampilKategori(node->child, level+1);
    tampilKategori(node->right, level);
}

// ==============================
// FUNGSI LAPORAN
// ==============================
string getAllTransactionData() {
    string data = "";
    
    if (head) {
        Node* temp = head;
        do {
            data += temp->data.kode + temp->data.nama + temp->data.kategori + 
                   to_string(temp->data.stok) + to_string(temp->data.harga);
            temp = temp->next;
        } while (temp != head);
    }
    
    int totalTransaksi = riwayatTransaksi.getJumlah();
    for (int i = 0; i < totalTransaksi; i++) {
        Transaksi t = riwayatTransaksi.getTransaksi(i);
        data += t.kode + t.namaBarang + to_string(t.jumlah) + to_string(t.total) + t.waktu;
    }
    
    return data;
}

void hitungPerkembanganPenjualanCircular() {
    cout << "\n=== PERKEMBANGAN PENJUALAN ===\n";
    
    int totalTransaksi = riwayatTransaksi.getJumlah();
    if (totalTransaksi == 0) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    
    double totalPenjualan = 0;
    double maxTransaksi = 0;
    double minTransaksi = 1e9;
    int transaksiCount = 0;
    
    for (int i = 0; i < totalTransaksi; i++) {
        Transaksi t = riwayatTransaksi.getTransaksi(i);
        if (t.kode != "DISKON") {
            totalPenjualan += t.total;
            if (t.total > maxTransaksi) maxTransaksi = t.total;
            if (t.total < minTransaksi) minTransaksi = t.total;
            transaksiCount++;
        }
    }
    
    cout << "Total Transaksi: " << transaksiCount << endl;
    cout << "Total Penjualan: Rp " << fixed << setprecision(2) << totalPenjualan << endl;
    cout << "Rata-rata per Transaksi: Rp " << fixed << setprecision(2) 
         << (transaksiCount > 0 ? totalPenjualan / transaksiCount : 0) << endl;
    cout << "Transaksi Terbesar: Rp " << fixed << setprecision(2) << maxTransaksi << endl;
    cout << "Transaksi Terkecil: Rp " << fixed << setprecision(2) << minTransaksi << endl;
    
    if (totalTransaksi >= 2) {
        Transaksi first = riwayatTransaksi.getTransaksi(0);
        Transaksi last = riwayatTransaksi.getTransaksi(totalTransaksi - 1);
        
        cout << "\nTREN WAKTU:\n";
        cout << "Transaksi Pertama: " << first.waktu << endl;
        cout << "Transaksi Terakhir: " << last.waktu << endl;
    }
}

void hitungKeuntunganMinimarketCircular() {
    cout << "\n=== KEUNTUNGAN MINIMARKET ===\n";
    
    if (!head) {
        cout << "Tidak ada data barang untuk menghitung keuntungan.\n";
        return;
    }
    
    double totalNilaiBarang = 0;
    int totalStok = 0;
    
    Node* temp = head;
    do {
        totalNilaiBarang += temp->data.stok * temp->data.harga;
        totalStok += temp->data.stok;
        temp = temp->next;
    } while (temp != head);
    
    double totalPendapatan = 0;
    double totalDiskon = 0;
    int totalTransaksi = riwayatTransaksi.getJumlah();
    
    for (int i = 0; i < totalTransaksi; i++) {
        Transaksi t = riwayatTransaksi.getTransaksi(i);
        if (t.kode == "DISKON") {
            totalDiskon += abs(t.total);
        } else {
            totalPendapatan += t.total;
        }
    }
    
    double keuntunganKotor = totalPendapatan * 0.35;
    double keuntunganBersih = keuntunganKotor - totalDiskon;
    
    cout << "INVENTARIS TOKO (Circular List):\n";
    cout << "Total Barang: " << totalStok << " item\n";
    cout << "Nilai Inventaris: Rp " << fixed << setprecision(2) << totalNilaiBarang << endl;
    
    cout << "\nANALISIS KEUNTUNGAN:\n";
    cout << "===============================\n";
    cout << "Total Pendapatan   : Rp " << fixed << setprecision(2) << totalPendapatan << endl;
    cout << "Keuntungan Kotor   : Rp " << fixed << setprecision(2) << keuntunganKotor << endl;
    cout << "Total Diskon       : Rp " << fixed << setprecision(2) << totalDiskon << endl;
    cout << "Keuntungan Bersih  : Rp " << fixed << setprecision(2) << keuntunganBersih << endl;
    cout << "Margin Bersih      : " << fixed << setprecision(2) 
         << (totalPendapatan > 0 ? (keuntunganBersih / totalPendapatan * 100) : 0) << "%\n";
    cout << "===============================\n";
}

void tampilkanPenjualanPeriodeCircular() {
    cout << "\n=== PENJUALAN PER PERIODE ===\n";
    
    int totalTransaksi = riwayatTransaksi.getJumlah();
    if (totalTransaksi == 0) {
        cout << "Belum ada transaksi.\n";
        return;
    }
    
    cout << "Distribusi Transaksi per Jam:\n";
    cout << "==============================\n";
    
    int jamCount[24] = {0};
    double jamTotal[24] = {0};
    
    for (int i = 0; i < totalTransaksi; i++) {
        Transaksi t = riwayatTransaksi.getTransaksi(i);
        if (t.kode != "DISKON") {
            if (t.waktu.length() >= 13) {
                string jamStr = t.waktu.substr(11, 2);
                int jam = stoi(jamStr);
                
                if (jam >= 0 && jam < 24) {
                    jamCount[jam]++;
                    jamTotal[jam] += t.total;
                }
            }
        }
    }
    
    cout << "| Jam | Jumlah | Total (Rp)     |\n";
    cout << "==============================\n";
    
    for (int jam = 0; jam < 24; jam++) {
        if (jamCount[jam] > 0) {
            cout << "| " << setw(3) << jam << " | " << setw(6) << jamCount[jam]
                 << " | " << setw(13) << fixed << setprecision(2) << jamTotal[jam] << " |\n";
        }
    }
    cout << "==============================\n";
    
    int maxJam = 0;
    int maxCount = 0;
    for (int jam = 0; jam < 24; jam++) {
        if (jamCount[jam] > maxCount) {
            maxCount = jamCount[jam];
            maxJam = jam;
        }
    }
    
    cout << "\nJAM TERSUKAI: " << maxJam << ":00 (" << maxCount << " transaksi)\n";
}



// ==============================
// MENU DISKON AVL
// ==============================
void menuDiskonAVL() {
    int pilihan;
    do {
        cout << "\n========== DISKON ============\n";
		cout << "-----------------------------\n";
		cout << "[1] Tambah Aturan Diskon Baru\n";
		cout << "[2] Cari Jenis Diskon\n";
		cout << "[3] Tampilkan Semua Diskon\n";
		cout << "[4] Tampilkan Struktur AVL Tree\n";
		cout << "[5] Hitung Diskon Otomatis\n";
		cout << "[0] Kembali ke Main Menu\n";
		cout << "-----------------------------\n";

		cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();
        
        switch(pilihan) {
            case 1: {
                string kode, nama;
                double minPembelian, persen;
                int prioritas;
                
                cout << "\n--- TAMBAH ATURAN DISKON BARU ---\n";
                cout << "Kode Diskon: ";
                getline(cin, kode);
                cout << "Nama Diskon: ";
                getline(cin, nama);
                cout << "Minimal Pembelian: Rp ";
                cin >> minPembelian;
                cout << "Persentase Diskon (%): ";
                cin >> persen;
                cout << "Prioritas: ";
                cin >> prioritas;
                cin.ignore();
                
                Diskon baru(kode, nama, minPembelian, persen, prioritas);
                avlDiskon.tambahDiskon(baru);
                break;
            }
            
            case 2: {
                double total;
                cout << "\n--- CARI DISKON UNTUK TOTAL BELANJA ---\n";
                cout << "Masukkan total belanja: Rp ";
                cin >> total;
                cin.ignore();
                
                Diskon* diskonValid = avlDiskon.cariDiskonValid(total);
                if (diskonValid) {
                    cout << "\n DISKON DITEMUKAN!\n";
                    cout << "Nama Diskon: " << diskonValid->nama << endl;
                    cout << "Minimal Pembelian: Rp " << fixed << setprecision(2) << diskonValid->minPembelian << endl;
                    cout << "Diskon: " << diskonValid->persenDiskon << "%" << endl;
                    cout << "Potongan: Rp " << total * (diskonValid->persenDiskon / 100) << endl;
                    cout << "Total Bayar: Rp " << total - (total * (diskonValid->persenDiskon / 100)) << endl;
                } else {
                    cout << "\n Tidak ada diskon yang berlaku untuk total Rp " << total << endl;
                }
                break;
            }
            
            case 3:
                avlDiskon.tampilkanSemuaDiskon();
                break;
                
            case 4:
                avlDiskon.tampilkanStrukturAVL();
                break;
                
            case 5: {
                double total;
                cout << "\n--- HITUNG DISKON OTOMATIS ---\n";
                cout << "Masukkan total belanja: Rp ";
                cin >> total;
                cin.ignore();
                
                double diskon = avlDiskon.hitungDiskon(total);
                if (diskon > 0) {
                    cout << "\n Anda mendapatkan diskon: Rp " << fixed << setprecision(2) << diskon << endl;
                    cout << "Total setelah diskon: Rp " << total - diskon << endl;
                } else {
                    cout << "\n Tidak ada diskon yang berlaku.\n";
                    cout << "Total tetap: Rp " << total << endl;
                }
                break;
            }
            case 0:
                cout << "Kembali ke menu utama...\n";
                break;
                
            default:
                cout << "Pilihan tidak valid!\n";
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
        }
    } while(pilihan != 0);
}

// ==============================
// ARRAY STATIS PRELOAD BARANG
// ==============================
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

// ==============================
// MENU : KELOLA BARANG
// ==============================
void menuKelolaBarang() {
    int pilihan;
    do {
        cout << "\n==== KELOLA DATA BARANG =====\n";
		cout << "-----------------------------\n";
		cout << "[1] Tambah Data Barang\n";
		cout << "[2] Hapus Data Barang\n";
		cout << "[3] Edit Data Barang\n";
		cout << "[4] Cari Data Barang\n";
		cout << "[5] Daftar Barang\n";
		cout << "[0] Kembali\n";
		cout << "-----------------------------\n";

        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                string k,n,cat;
                int s; double h;
                cout << "Masukkan Kode Barang: "; getline(cin,k);
                cout << "Masukkan Nama Barang: "; getline(cin,n);
                cout << "Masukkan Kategori Barang: "; getline(cin,cat);
                cout << "Masukkan Stok Barang: "; cin >> s;
                cout << "Masukkan Harga Barang: "; cin >> h;
                cin.ignore();
                Barang b(k,n,cat,s,h);
                tambahBarang(b);
                break;
            }
            case 2: {
                string kode;
                cout << "Kode barang yang akan dihapus: "; getline(cin,kode);
                hapusBarang(kode);
                break;
            }
            case 3: editBarang(); break;       
            case 4: {
                string kode;
                cout << "Kode barang yang dicari: "; getline(cin,kode);
                Node* hasil = cariBarang(kode);
                if (hasil) {
                    cout << "Barang ditemukan:\n";
                    hasil->data.tampil();
                } else cout << "Barang tidak ditemukan.\n";
                break;
            }
            case 5: daftarBarang(); break;
            case 0: cout << "Kembali ke menu utama\n"; break;
            default: cout << "Pilihan tidak valid\n";
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
        }
    } while(pilihan != 0);
}



// ==============================
// MENU :  PRIORITAS RESTOCK
// ==============================
void menuRestock() {
    int pilihan;
    do {
       cout << "\n==== PRIORITAS RESTOCK BARANG =====\n";
		cout << "----------------------------------\n";
		cout << "[1] Tambah daftar restock\n";
		cout << "[2] Ambil prioritas tertinggi\n";
		cout << "[3] Lihat daftar restock\n";
		cout << "[0] Kembali\n";
		cout << "----------------------------------\n";

		cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch(pilihan){
            case 1: {
                string kode;
                int prioritas;
                cout << "Masukkan kode barang: "; getline(cin,kode);
                Node* barang = cariBarang(kode);
                if (!barang) {
                    cout << "Barang tidak ditemukan.\n";
                    break;
                }
                cout << "Masukkan prioritas: "; cin >> prioritas; cin.ignore();
                RestockItem ri = {barang->data, prioritas};
                tambahRestock(ri);
                break;
            }
            case 2: ambilPrioritasTertinggi(); break;
            case 3: lihatDaftarRestock(); break;
            case 0: cout << "Kembali ke menu utama\n"; break;
            default: cout << "Pilihan tidak valid\n";
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
        }
    } while(pilihan != 0);
}

// ==============================
// MENU 4 : MANAJEMEN KATEGORI
// ==============================
void menuKategori() {
    int pilihan;
    do {
		cout << "\n====== MANAJEMEN KATEGORI =======\n";
		cout << "----------------------------------\n";
		cout << "[1] Tambah kategori\n";
		cout << "[2] Hapus kategori\n";
		cout << "[3] Cari kategori\n";
		cout << "[4] Lihat struktur pohon\n";
		cout << "[0] Kembali\n";
		cout << "----------------------------------\n";

        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch(pilihan){
            case 1: {
                string parent, namaBaru;
                cout << "\nTambah Kategori Baru\n";
                if (rootKategori) {
                    cout << "Daftar kategori saat ini:\n";
                    tampilKategori(rootKategori);
                } else {
                    cout << "Belum ada kategori, kategori pertama akan menjadi root.\n";
                }

                cout << "Masukkan nama parent (kosong jika root): ";
                getline(cin, parent);

                cout << "Masukkan nama kategori baru: ";
                getline(cin, namaBaru);

                if (parent.empty()) {
                    if (!rootKategori) {
                        rootKategori = new Kategori(namaBaru);
                        cout << "Kategori root '" << namaBaru << "' berhasil ditambahkan.\n";
                    } else {
                        Kategori* temp = rootKategori;
                        while (temp->right) temp = temp->right;
                        temp->right = new Kategori(namaBaru);
                        cout << "Kategori root '" << namaBaru << "' berhasil ditambahkan sebagai sibling.\n";
                    }
                } else {
                    Kategori* parentNode = cariKategori(rootKategori, parent);
                    if (!parentNode) {
                        cout << "Parent '" << parent << "' tidak ditemukan. Tambah kategori gagal.\n";
                    } else {
                        tambahKategori(rootKategori, parent, namaBaru);
                        cout << "Subkategori '" << namaBaru << "' berhasil ditambahkan ke '" << parent << "'.\n";
                    }
                }
                break;
            }
            case 2: {
                string nama; 
                cout << "\nHapus Kategori\n";
                tampilKategori(rootKategori);
                cout << "Masukkan nama kategori yang akan dihapus: "; 
                getline(cin,nama);
                if (hapusKategori(rootKategori, nama)) 
                    cout << "Kategori '" << nama << "' berhasil dihapus.\n";
                else 
                    cout << "Kategori '" << nama << "' tidak ditemukan.\n";
                break;
            }
            case 3: {
                string nama; 
                cout << "\nCari Kategori\n";
                cout << "Masukkan nama kategori yang dicari: "; 
                getline(cin,nama);
                Kategori* hasil = cariKategori(rootKategori,nama);
                if (hasil) 
                    cout << "Kategori ditemukan: " << hasil->nama << endl;
                else 
                    cout << "Kategori tidak ditemukan.\n";
                break;
            }
            case 4: {
                cout << "\nStruktur Pohon Kategori:\n";
                tampilKategori(rootKategori);
                break;
            }
            case 0: cout << "Kembali ke menu utama\n"; break;
            default: cout << "Pilihan tidak valid\n";
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
        }
    } while(pilihan != 0);
}

// ==============================
// MENU 5 : LAPORAN TOKO
// ==============================
void menuLaporan() {
    int pilihan;
    do {
        cout << "\n";
        cout << "\n======== LAPORAN TOKO ==========\n";
		cout << "----------------------------------\n";
		cout << "[1] Perkembangan Penjualan\n";
		cout << "[2] Keuntungan Minimarket\n";
		cout << "[3] Barang Terlaris\n";
		cout << "[4] Penjualan per Periode\n";
		cout << "[5] Statistik Kompresi Data\n";
		cout << "[0] Kembali\n";
		cout << "----------------------------------\n";

        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch(pilihan){
            case 1: 
                hitungPerkembanganPenjualanCircular();
                break;
            case 2: 
                hitungKeuntunganMinimarketCircular();
                break;
            case 3: 
                cout << "\n=== BARANG TERLARIS ===\n";
                barangPopuler.tampilkanTop5();
                break;
            case 4: 
                tampilkanPenjualanPeriodeCircular();
                break;
            case 5: {
                cout << "\n=== STATISTIK KOMPRESI DATA ===\n";
                
                string dataToCompress = getAllTransactionData();
                
                if (dataToCompress.empty()) {
                    cout << "Tidak ada data untuk dikompresi.\n";
                    break;
                }
                
                cout << "Data yang akan dikompresi:\n";
                cout << "Panjang: " << dataToCompress.length() << " karakter\n";
                cout << "Ukuran asli: " << dataToCompress.length() * 8 << " bits\n";
                
                HuffmanTree huffmanTree;
                huffmanTree.buildTree(dataToCompress);
                
                string encodedData = huffmanTree.encode(dataToCompress);
                
                double compressionRatio = huffmanTree.calculateCompressionRatio(dataToCompress);
                
                cout << "\nHASIL KOMPRESI:\n";
                cout << "Ukuran setelah kompresi: " << encodedData.length() << " bits\n";
                cout << "Rasio Kompresi: " << fixed << setprecision(2) << compressionRatio << "%\n";
                cout << "Penghematan: " << fixed << setprecision(2) 
                     << (dataToCompress.length() * 8 - encodedData.length()) << " bits\n";
                
                char choice;
                cout << "\nTampilkan detail Huffman? (y/n): ";
                cin >> choice;
                cin.ignore();
                
                if (choice == 'y' || choice == 'Y') {
                    int detailChoice;
                    cout << "\n1. Tampilkan Kode Huffman\n";
                    cout << "2. Tampilkan Struktur Pohon\n";
                    cout << "3. Tampilkan Circular Linked List Kode\n";
                    cout << "Pilihan: ";
                    cin >> detailChoice;
                    cin.ignore();
                    
                    switch(detailChoice) {
                        case 1:
                            huffmanTree.printHuffmanCodes();
                            break;
                        case 2:
                            huffmanTree.printTreeStructure();
                            break;
                        case 3:
                            huffmanTree.displayCodeList();
                            break;
                        default:
                            cout << "Pilihan tidak valid\n";
                    }
                }
                break;
            }
            case 0: 
                cout << "Kembali ke menu utama\n"; 
                break;
            default: 
                cout << "Pilihan tidak valid\n";
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
        }
    } while(pilihan != 0);
}

// ==============================
// FUNGSI DASHBOARD ADMIN
// ==============================
void displayAdminDashboard() {
    system("cls");
    
    // Tampilkan header
    cout << "\n=========================================\n";
    cout << "         MINIMARKET ADMIN SYSTEM        \n";
    cout << "=========================================\n";
    cout << "Tanggal: " << getCurrentTime() << "\n";
    cout << "-----------------------------------------\n\n";
    
    cout << "STATISTIK REAL-TIME TOKO:\n";
    cout << "=========================================\n";
    
    // 1. TOTAL BARANG
    int totalBarang = 0;
    if (head) {
        Node* temp = head;
        do {
            totalBarang++;
            temp = temp->next;
        } while (temp != head);
    }
    cout << "1. TOTAL BARANG         : " << totalBarang << " item\n";
    
    // 2. STOK RENDAH (<10)
    int stokRendah = 0;
    if (head) {
        Node* temp = head;
        do {
            if (temp->data.stok < 10) {
                stokRendah++;
            }
            temp = temp->next;
        } while (temp != head);
    }
    cout << "2. STOK RENDAH (<10)    : " << stokRendah << " item\n";
    
    // 3. PENJUALAN HARI INI (simplified - total semua transaksi)
    double penjualanHariIni = 0;
    int totalTransaksi = riwayatTransaksi.getJumlah();
    for (int i = 0; i < totalTransaksi; i++) {
        Transaksi t = riwayatTransaksi.getTransaksi(i);
        if (t.kode != "DISKON") {
            penjualanHariIni += t.total;
        }
    }
    cout << "3. PENJUALAN HARI INI   : Rp " << fixed << setprecision(2) << penjualanHariIni << "\n";
    
    // 4. TRANSAKSI PENDING (dari circular queue)
    int transaksiPending = 0;
    int idx = frontQueue;
    while (idx != rearQueue) {
        transaksiPending++;
        idx = (idx + 1) % MAX_QUEUE;
    }
    cout << "4. TRANSAKSI PENDING    : " << transaksiPending << " item\n";
    
    // 5. RESTOCK PRIORITY (dari circular doubly linked list)
    int restockPriority = 0;
    if (restockHead) {
        NodeRestock* temp = restockHead;
        do {
            restockPriority++;
            temp = temp->next;
        } while (temp != restockHead);
    }
    cout << "5. RESTOCK PRIORITY     : " << restockPriority << " item\n";
    
    cout << "=========================================\n\n";
}

// ==============================
// MENU ADMIN UTAMA - VERSI REORGANIZED
// ==============================
void menuAdminUtama() {
    int mainPilihan;
    do {
        // Tampilkan dashboard
        displayAdminDashboard();
        
        // MAIN MENU
        cout << "=== MENU UTAMA ===\n";
        cout << "-----------------\n";
        cout << "[1] MANAJEMEN INVENTARIS\n";
        cout << "[2] PENJUALAN & DISKON\n";
        cout << "[3] LAPORAN & ANALISIS\n";
        cout << "[4] SYSTEM TOOLS\n";
        cout << "[5] LOGOUT\n";
        cout << "-----------------\n";
        cout << "Pilih menu (1-5): ";
        cin >> mainPilihan;
        cin.ignore();
        
        switch(mainPilihan) {
            case 1: { // INVENTORY MANAGEMENT
                int subPilihan;
                do {
                    system("cls");
                    cout << "\n=== INVENTORY MANAGEMENT ===\n";
                    cout << "-----------------------------\n";
                    cout << "[1] Kelola Data Barang\n";
                    cout << "[2] Prioritas Restock\n";
                    cout << "[3] Manajemen Kategori\n";
                    cout << "[0] Kembali ke Main Menu\n";
                    cout << "-----------------------------\n";
                    cout << "Pilih (0-3): ";
                    cin >> subPilihan;
                    cin.ignore();
                    
                    switch(subPilihan) {
                        case 1:
                            menuKelolaBarang();
                            break;
                        case 2:
                            menuRestock();
                            break;
                        case 3:
                            menuKategori();
                            break;
                        case 0:
                            cout << "\nKembali ke Main Menu...\n";
                            break;
                        default:
                            cout << "\nPilihan tidak valid!\n";
                            cout << "Tekan Enter untuk melanjutkan...";
                            cin.ignore();
                    }
                } while (subPilihan != 0);
                break;
            }
            
            case 2: { 
            		system("cls");
			 			menuDiskonAVL();// SALES & DISCOUNT
                
                break;
            }
            
            case 3: { // REPORTS & ANALYTICS
                int subPilihan;
                do {
                    system("cls");
                    cout << "\n=== REPORTS & ANALYTICS ===\n";
                    cout << "----------------------------\n";
                    cout << "[1] Laporan Toko\n";
                    cout << "[2] Barang Terlaris\n";
                    cout << "[3] Kompresi Data (Huffman)\n";
                    cout << "[0] Kembali ke Main Menu\n";
                    cout << "----------------------------\n";
                    cout << "Pilih (0-3): ";
                    cin >> subPilihan;
                    cin.ignore();
                    
                    switch(subPilihan) {
                        case 1:
                            menuLaporan();
                            break;
                        case 2: {
                            system("cls");
                            cout << "\n=== BARANG TERLARIS ===\n";
                            cout << "------------------------\n";
                            barangPopuler.tampilkanTop5();
                            cout << "\nTekan Enter untuk kembali...";
                            cin.ignore();
                            break;
                        }
                        case 3: {
                            system("cls");
                            cout << "\n=== KOMPRESI DATA (HUFFMAN) ===\n";
                            cout << "---------------------------------\n";
                            
                            // Ambil data untuk dikompresi
                            string dataToCompress = "";
                            if (head) {
                                Node* temp = head;
                                do {
                                    dataToCompress += temp->data.kode + temp->data.nama;
                                    temp = temp->next;
                                } while (temp != head);
                            }
                            
                            if (dataToCompress.empty()) {
                                cout << "Tidak ada data untuk dikompresi.\n";
                            } else {
                                HuffmanTree huffmanTree;
                                huffmanTree.buildTree(dataToCompress);
                                
                                string encodedData = huffmanTree.encode(dataToCompress);
                                double compressionRatio = huffmanTree.calculateCompressionRatio(dataToCompress);
                                
                                cout << "Hasil Kompresi:\n";
                                cout << "Data asli    : " << dataToCompress.length() * 8 << " bits\n";
                                cout << "Setelah kompresi: " << encodedData.length() << " bits\n";
                                cout << "Rasio Kompresi: " << fixed << setprecision(2) << compressionRatio << "%\n";
                                cout << "Penghematan  : " << (dataToCompress.length() * 8 - encodedData.length()) << " bits\n";
                                
                                char choice;
                                cout << "\nTampilkan detail Huffman Codes? (y/n): ";
                                cin >> choice;
                                cin.ignore();
                                
                                if (choice == 'y' || choice == 'Y') {
                                    huffmanTree.printHuffmanCodes();
                                }
                            }
                            
                            cout << "\nTekan Enter untuk kembali...";
                            cin.ignore();
                            break;
                        }
                        case 0:
                            cout << "\nKembali ke Main Menu...\n";
                            break;
                        default:
                            cout << "\nPilihan tidak valid!\n";
                            cout << "Tekan Enter untuk melanjutkan...";
                            cin.ignore();
                    }
                } while (subPilihan != 0);
                break;
            }
            
            case 4: { // SYSTEM TOOLS
                int subPilihan;
                do {
                    system("cls");
                    cout << "\n=== SYSTEM TOOLS ===\n";
                    cout << "--------------------\n";
                    cout << "[1] Simpan Data ke File\n";
                    cout << "[2] Baca Data dari File\n";
                    cout << "[3] Backup Database\n";
                    cout << "[0] Kembali ke Main Menu\n";
                    cout << "--------------------\n";
                    cout << "Pilih (0-3): ";
                    cin >> subPilihan;
                    cin.ignore();
                    
                    switch(subPilihan) {
                        case 1: {
                            system("cls");
                            cout << "\n=== SIMPAN DATA KE FILE ===\n";
                            cout << "----------------------------\n";
                            simpanBarang();
                            simpanKeranjang();
                            simpanRestock();
                            riwayatTransaksi.simpanKeFile("riwayat_transaksi.txt");
                            simpanUsersKeFile();
                            cout << "\nSemua data telah tersimpan ke file.\n";
                            cout << "\nTekan Enter untuk melanjutkan...";
                            cin.ignore();
                            break;
                        }
                        case 2: {
                            system("cls");
                            cout << "\n=== BACA DATA DARI FILE ===\n";
                            cout << "----------------------------\n";
                            bacaBarang();
                            bacaKeranjang();
                            bacaRestock();
                            riwayatTransaksi.bacaDariFile("riwayat_transaksi.txt");
                            bacaUsersDariFile();
                            cout << "\nSemua data telah dibaca dari file.\n";
                            cout << "\nTekan Enter untuk melanjutkan...";
                            cin.ignore();
                            break;
                        }
                        case 3: {
                            system("cls");
                            cout << "\n=== BACKUP DATABASE ===\n";
                            cout << "------------------------\n";
                            
                            // Buat nama file backup dengan timestamp sederhana
                            string backupName = "backup_" + getCurrentTime() + ".txt";
                            // Ganti karakter yang tidak valid dalam nama file
                            for (int i = 0; i < backupName.length(); i++) {
                                if (backupName[i] == ':' || backupName[i] == ' ') {
                                    backupName[i] = '_';
                                }
                            }
                            
                            ofstream backupFile(backupName);
                            if (backupFile.is_open()) {
                                backupFile << "=== BACKUP DATABASE MINIMARKET ===\n";
                                backupFile << "Tanggal: " << getCurrentTime() << "\n";
                                
                                // Backup data barang
                                backupFile << "\n--- DATA BARANG ---\n";
                                if (head) {
                                    Node* temp = head;
                                    do {
                                        backupFile << temp->data.kode << ","
                                                   << temp->data.nama << ","
                                                   << temp->data.kategori << ","
                                                   << temp->data.stok << ","
                                                   << temp->data.harga << "\n";
                                        temp = temp->next;
                                    } while (temp != head);
                                }
                                
                                backupFile << "\nBackup selesai.\n";
                                backupFile.close();
                                
                                cout << "Backup berhasil dibuat: " << backupName << "\n";
                            } else {
                                cout << "Gagal membuat file backup.\n";
                            }
                            
                            cout << "\nTekan Enter untuk melanjutkan...";
                            cin.ignore();
                            break;
                        }
                        case 0:
                            cout << "\nKembali ke Main Menu...\n";
                            break;
                        default:
                            cout << "\nPilihan tidak valid!\n";
                            cout << "Tekan Enter untuk melanjutkan...";
                            cin.ignore();
                    }
                } while (subPilihan != 0);
                break;
            }
            
            case 5: // LOGOUT
                logout();
                break;
                
            default:
                cout << "\nPilihan tidak valid!\n";
                cout << "Tekan Enter untuk melanjutkan...";
                cin.ignore();
        }
        
    } while(mainPilihan != 5 && isLoggedIn);
}

// ==============================
// MENU KASIR (USER) 
// ==============================
void menuKasir() {
    int pilihan;
    do {
        system("cls");
        
        // Hitung jumlah item di keranjang
        int jumlahItem = 0;
        if (cartHead) {
            NodeKeranjang* temp = cartHead;
            do {
                jumlahItem++;
                temp = temp->next;
            } while (temp != cartHead);
        }
        
        // Tampilkan header
        cout << "\n=========================================\n";
        cout << "          MINIMARKET KASIR SYSTEM        \n";
        cout << "=========================================\n";
        cout << "Kasir: " << currentUser->username << "\n";
        cout << "-----------------------------------------\n\n";
        
        // MENU UTAMA - 4 PILIHAN
        cout << "MENU UTAMA:\n";
        cout << "-----------------------------------------\n";
        cout << "[1] TAMBAH BARANG KE KERANJANG\n";
        cout << "[2] LIHAT & EDIT KERANJANG [" << jumlahItem << " items]\n";
        cout << "[3] BAYAR & CHECKOUT\n";
        cout << "[4] LOGOUT\n";
        cout << "-----------------------------------------\n";
        cout << "Pilih menu (1-4): ";
        cin >> pilihan;
        cin.ignore();
        
        switch(pilihan) {
            case 1: { // TAMBAH BARANG KE KERANJANG
                int subPilihan;
                do {
                    system("cls");
                    cout << "\n--- TAMBAH BARANG KE KERANJANG ---\n";
                    cout << "-----------------------------------\n\n";
                    cout << "CARI BARANG:\n";
                    cout << "-----------------------------------\n";
                    cout << "[1] Cari dengan Nama\n";
                    cout << "[2] Cari dengan Kode\n";
                    cout << "[3] Lihat Semua Barang\n";
                    cout << "[0] Kembali ke Menu Utama\n";
                    cout << "-----------------------------------\n";
                    cout << "Pilih (0-3): ";
                    cin >> subPilihan;
                    cin.ignore();
                    
                    if (subPilihan == 0) break;
                    
                    string keyword;
                    Node* hasilPencarian[100]; 
                    int jumlahHasil = 0;
                    
                    if (subPilihan == 1) { // CARI DENGAN NAMA
                        cout << "\nMasukkan nama barang: ";
                        getline(cin, keyword);
                        
                        // Cari semua barang yang namanya mengandung keyword
                        if (head) {
                            Node* temp = head;
                            do {
                                string namaBarang = temp->data.nama;
                                // Konversi ke lowercase untuk pencarian case-insensitive
                                string namaLower = namaBarang;
                                string keywordLower = keyword;
                                for (int i = 0; i < namaLower.length(); i++) 
                                    namaLower[i] = tolower(namaLower[i]);
                                for (int i = 0; i < keywordLower.length(); i++) 
                                    keywordLower[i] = tolower(keywordLower[i]);
                                
                                if (namaLower.find(keywordLower) != string::npos) {
                                    hasilPencarian[jumlahHasil] = temp;
                                    jumlahHasil++;
                                    if (jumlahHasil >= 100) break; 
                                }
                                temp = temp->next;
                            } while (temp != head);
                        }
                        
                    } else if (subPilihan == 2) { // CARI DENGAN KODE
                        cout << "\nMasukkan kode barang: ";
                        getline(cin, keyword);
                        
                        // Cari dengan kode
                        Node* hasil = cariBarang(keyword);
                        if (hasil) {
                            hasilPencarian[jumlahHasil] = hasil;
                            jumlahHasil++;
                        }
                        
                    } else if (subPilihan == 3) { // LIHAT SEMUA BARANG
                        if (head) {
                            Node* temp = head;
                            do {
                                hasilPencarian[jumlahHasil] = temp;
                                jumlahHasil++;
                                if (jumlahHasil >= 100) break; 
                                temp = temp->next;
                            } while (temp != head);
                        }
                    }
                    
                    // Tampilkan hasil pencarian
                    if (jumlahHasil > 0) {
                        cout << "\n--- HASIL PENCARIAN ---\n";
                        cout << "-----------------------------------\n";
                        for (int i = 0; i < jumlahHasil; i++) {
                            cout << "[" << (i+1) << "] " << hasilPencarian[i]->data.nama 
                                 << " - Rp " << fixed << setprecision(0) << hasilPencarian[i]->data.harga 
                                 << " (Stok: " << hasilPencarian[i]->data.stok << ")\n";
                        }
                        cout << "-----------------------------------\n";
                        cout << "Pilih barang (0=batal): ";
                        int pilihBarang;
                        cin >> pilihBarang;
                        cin.ignore();
                        
                        if (pilihBarang >= 1 && pilihBarang <= jumlahHasil) {
                            Node* barang = hasilPencarian[pilihBarang - 1];
                            
                            cout << "\nBarang dipilih:\n";
                            cout << "   Nama  : " << barang->data.nama << "\n";
                            cout << "   Harga : Rp " << fixed << setprecision(2) << barang->data.harga << "\n";
                            cout << "   Stok  : " << barang->data.stok << " unit\n";
                            cout << "-----------------------------------\n";
                            
                            int jumlah;
                            cout << "Jumlah beli: ";
                            cin >> jumlah;
                            cin.ignore();
                            
                            if (jumlah <= 0) {
                                cout << "\nJumlah tidak valid!\n";
                            } else if (jumlah > barang->data.stok) {
                                cout << "\nStok tidak cukup!\n";
                                cout << "   Stok tersedia: " << barang->data.stok << " unit\n";
                            } else {
                                KeranjangItem ki(barang->data, jumlah);
                                tambahKeranjang(ki);
                                
                                double total = jumlah * barang->data.harga;
                                cout << "\nBerhasil ditambahkan ke keranjang!\n";
                                cout << "   Subtotal: Rp " << fixed << setprecision(2) << total << "\n";
                            }
                        } else if (pilihBarang != 0) {
                            cout << "\nPilihan tidak valid!\n";
                        }
                    } else {
                        cout << "\nTidak ditemukan barang.\n";
                    }
                    
                    if (subPilihan != 0) {
                        cout << "\n-----------------------------------\n";
                        cout << "Tekan Enter untuk melanjutkan...";
                        cin.ignore();
                    }
                    
                } while (subPilihan != 0);
                break;
            }
            
            case 2: { // LIHAT & EDIT KERANJANG
                char aksi;
                do {
                    // Hitung ulang jumlah item
                    jumlahItem = 0;
                    if (cartHead) {
                        NodeKeranjang* temp = cartHead;
                        do {
                            jumlahItem++;
                            temp = temp->next;
                        } while (temp != cartHead);
                    }
                    
                    system("cls");
                    cout << "\n========= KERANJANG BELANJA =========\n";
                    cout << "-------------------------------------\n\n";
                    
                    if (!cartHead) {
                        cout << "Keranjang kosong.\n";
                    } else {
                        // Tampilkan header tabel
                        cout << left << setw(3) << "No." 
                             << setw(20) << "Nama Barang"
                             << setw(6) << "Jml"
                             << setw(12) << "Harga"
                             << "Subtotal\n";
                        cout << "-------------------------------------\n";
                        
                        // Tampilkan semua item di keranjang
                        NodeKeranjang* temp = cartHead;
                        int no = 1;
                        double totalSemua = 0;
                        
                        do {
                            double subtotal = temp->data.jumlah * temp->data.barang.harga;
                            totalSemua += subtotal;
                            
                            cout << left << setw(3) << no++
                                 << setw(20) << temp->data.barang.nama
                                 << setw(6) << temp->data.jumlah
                                 << setw(12) << fixed << setprecision(0) << temp->data.barang.harga
                                 << fixed << setprecision(0) << subtotal << "\n";
                            
                            temp = temp->next;
                        } while (temp != cartHead);
                        
                        cout << "-------------------------------------\n";
                        cout << "TOTAL: Rp " << fixed << setprecision(2) << totalSemua << "\n";
                        cout << "=====================================\n";
                    }
                    
                    // Menu Edit Keranjang
                    cout << "\nMENU EDIT:\n";
                    cout << "-------------------------------------\n";
                    cout << "[U]bah jumlah\n";
                    cout << "[H]apus barang\n";
                    cout << "[K]embali ke menu utama\n";
                    cout << "-------------------------------------\n";
                    cout << "Pilih aksi (U/H/K): ";
                    cin >> aksi;
                    cin.ignore();
                    
                    if (aksi == 'U' || aksi == 'u') { // UBAH JUMLAH
                        if (!cartHead) {
                            cout << "\nKeranjang kosong.\n";
                        } else {
                            int noItem;
                            cout << "Nomor barang yang diubah (1-" << jumlahItem << "): ";
                            cin >> noItem;
                            cin.ignore();
                            
                            if (noItem >= 1 && noItem <= jumlahItem) {
                                // Cari item berdasarkan nomor
                                NodeKeranjang* item = cartHead;
                                for (int i = 1; i < noItem; i++) {
                                    item = item->next;
                                }
                                
                                // Cek stok tersedia
                                Node* barangAsli = cariBarang(item->data.barang.kode);
                                if (!barangAsli) {
                                    cout << "\nBarang tidak ditemukan di sistem.\n";
                                } else {
                                    int jumlahBaru;
                                    cout << "Jumlah baru untuk '" << item->data.barang.nama 
                                         << "' (stok tersedia: " << barangAsli->data.stok + item->data.jumlah << "): ";
                                    cin >> jumlahBaru;
                                    cin.ignore();
                                    
                                    // Validasi jumlah baru
                                    if (jumlahBaru <= 0) {
                                        cout << "\nJumlah tidak valid!\n";
                                    } else if (jumlahBaru > (barangAsli->data.stok + item->data.jumlah)) {
                                        cout << "\nJumlah melebihi stok tersedia!\n";
                                        cout << "   Stok tersedia: " << barangAsli->data.stok + item->data.jumlah << " unit\n";
                                    } else {
                                        // Update jumlah di keranjang
                                        item->data.jumlah = jumlahBaru;
                                        cout << "\nJumlah berhasil diubah!\n";
                                    }
                                }
                            } else {
                                cout << "\nNomor barang tidak valid!\n";
                            }
                        }
                        cout << "\nTekan Enter untuk melanjutkan...";
                        cin.ignore();
                        
                    } else if (aksi == 'H' || aksi == 'h') { // HAPUS BARANG
                        if (!cartHead) {
                            cout << "\nKeranjang kosong.\n";
                        } else {
                            int noItem;
                            cout << "Nomor barang yang dihapus (1-" << jumlahItem << "): ";
                            cin >> noItem;
                            cin.ignore();
                            
                            if (noItem >= 1 && noItem <= jumlahItem) {
                                // Cari item berdasarkan nomor
                                NodeKeranjang* item = cartHead;
                                for (int i = 1; i < noItem; i++) {
                                    item = item->next;
                                }
                                
                                cout << "\nHapus '" << item->data.barang.nama 
                                     << "' dari keranjang? (y/n): ";
                                char konfirmasi;
                                cin >> konfirmasi;
                                cin.ignore();
                                
                                if (konfirmasi == 'y' || konfirmasi == 'Y') {
                                    hapusKeranjang(item->data.barang.kode);
                                    cout << "\nBarang dihapus dari keranjang!\n";
                                } else {
                                    cout << "\nPenghapusan dibatalkan.\n";
                                }
                            } else {
                                cout << "\nNomor barang tidak valid!\n";
                            }
                        }
                        cout << "\nTekan Enter untuk melanjutkan...";
                        cin.ignore();
                    }
                    
                } while (aksi != 'K' && aksi != 'k');
                break;
            }
            
            case 3: { // BAYAR & CHECKOUT
                system("cls");
                cout << "\n--- BAYAR & CHECKOUT ---\n";
                cout << "-------------------------\n\n";
                
                if (!cartHead) {
                    cout << "Keranjang kosong. Tidak ada yang bisa dibayar.\n";
                } else {
                    // SIMPAN DATA KERANJANG KE VARIABLE SEMENTARA
                    NodeKeranjang* strukHead = nullptr;
                    double totalBelanja = 0;
                    
                    if (cartHead) {
                        NodeKeranjang* temp = cartHead;
                        NodeKeranjang* last = nullptr;
                        
                        do {
                            // Buat node baru untuk struk
                            NodeKeranjang* newNode = new NodeKeranjang;
                            newNode->data = temp->data; // Copy data
                            newNode->next = nullptr;
                            
                            if (!strukHead) {
                                strukHead = newNode;
                                newNode->next = strukHead; // Circular
                            } else {
                                // Cari last node
                                NodeKeranjang* lastStruk = strukHead;
                                while (lastStruk->next != strukHead) {
                                    lastStruk = lastStruk->next;
                                }
                                lastStruk->next = newNode;
                                newNode->next = strukHead;
                            }
                            
                            totalBelanja += (temp->data.jumlah * temp->data.barang.harga);
                            temp = temp->next;
                        } while (temp != cartHead);
                    }
                    
                    // Hitung diskon
                    double diskon = avlDiskon.hitungDiskon(totalBelanja);
                    double totalSetelahDiskon = totalBelanja - diskon;
                    
                    // Tampilkan total
                    cout << "-------------------------\n";
                    cout << "TOTAL BELANJA: Rp " << fixed << setprecision(2) << totalBelanja << "\n";
                    cout << "-------------------------\n";
                    
                    // Input uang bayar
                    double uangBayar;
                    cout << "Uang Bayar: Rp ";
                    cin >> uangBayar;
                    cin.ignore();
                    
                    // Validasi uang bayar
                    if (uangBayar < totalSetelahDiskon) {
                        cout << "\n-------------------------\n";
                        cout << "UANG TIDAK CUKUP!\n";
                        cout << "Kurang: Rp " << fixed << setprecision(2) << (totalSetelahDiskon - uangBayar) << "\n";
                        cout << "-------------------------\n";
                    } else {
                        double kembalian = uangBayar - totalSetelahDiskon;
                        
                        cout << "\n-------------------------\n";
                        cout << "KEMBALIAN: Rp " << fixed << setprecision(2) << kembalian << "\n";
                        cout << "-------------------------\n\n";
                        
                        // Menu konfirmasi
                        cout << "[1] Konfirmasi Bayar\n";
                        cout << "[2] Batal\n";
                        cout << "-------------------------\n";
                        cout << "Pilih (1-2): ";
                        int pilihBayar;
                        cin >> pilihBayar;
                        cin.ignore();
                        
                        if (pilihBayar == 1) {
                            // Simpan transaksi ke stack untuk undo
                            pushUndo(cartHead);
                            
                            // Proses checkout
                            checkoutFromQueue();
                            
                            // Tampilkan struk DARI SALINAN CIRCULAR LINKED LIST
                            system("cls");
                            cout << "\n========= STRUK =========\n";
                            cout << "Barang:\n";
                            
                            if (strukHead) {
                                NodeKeranjang* temp = strukHead;
                                int nomor = 1;
                                
                                do {
                                    double subtotal = temp->data.jumlah * temp->data.barang.harga;
                                    cout << "  " << nomor++ << ". " << temp->data.barang.nama 
                                         << " x" << temp->data.jumlah 
                                         << " @Rp " << fixed << setprecision(2) << temp->data.barang.harga
                                         << " = Rp " << fixed << setprecision(2) << subtotal << "\n";
                                    
                                    temp = temp->next;
                                } while (temp != strukHead);
                            }
                            
                            cout << "--------------------------\n";
                            cout << "Total Belanja: Rp " << fixed << setprecision(2) << totalBelanja << "\n";
                            if (diskon > 0) {
                                cout << "Diskon       : Rp " << fixed << setprecision(2) << diskon << "\n";
                                cout << "Total Bayar  : Rp " << fixed << setprecision(2) << totalSetelahDiskon << "\n";
                            }
                            cout << "--------------------------\n";
                            cout << "Tunai        : Rp " << fixed << setprecision(2) << uangBayar << "\n";
                            cout << "Kembali      : Rp " << fixed << setprecision(2) << kembalian << "\n";
                            cout << "==========================\n";
                            
                            // Tambah info tanggal/waktu
                            cout << "\nTanggal: " << getCurrentTime() << "\n";
                            cout << "Kasir : " << currentUser->username << "\n";
                            cout << "==========================\n";
                            
                            // HAPUS SALINAN STRUK SETELAH DITAMPILKAN
                            if (strukHead) {
                                NodeKeranjang* temp = strukHead;
                                NodeKeranjang* nextNode;
                                
                                do {
                                    nextNode = temp->next;
                                    delete temp;
                                    temp = nextNode;
                                } while (temp != strukHead);
                                
                                strukHead = nullptr;
                            }
                            
                            cout << "\nTransaksi berhasil disimpan!\n";
                        } else {
                            // BATAL: HAPUS SALINAN STRUK
                            if (strukHead) {
                                NodeKeranjang* temp = strukHead;
                                NodeKeranjang* nextNode;
                                
                                do {
                                    nextNode = temp->next;
                                    delete temp;
                                    temp = nextNode;
                                } while (temp != strukHead);
                                
                                strukHead = nullptr;
                            }
                            
                            cout << "\nTransaksi dibatalkan.\n";
                        }
                    }
                }
                
                cout << "\n-------------------------\n";
                cout << "Tekan Enter untuk melanjutkan...";
                cin.ignore();
                break;
            }
            
            case 4: // LOGOUT
                logout();
                break;
                
            default:
                cout << "\nPilihan tidak valid!\n";
                cout << "Tekan Enter untuk melanjutkan...";
                cin.ignore();
        }
        
    } while(pilihan != 4 && isLoggedIn);
}

// ==============================
// MENU UTAMA PROGRAM
// ==============================
void menuUtamaProgram() {
    int pilihan;
    do {
        system("cls");
        
        cout << "\n";
        cout << "+------------------------------------------------------+\n";
        cout << "|            SISTEM MANAJEMEN MINIMARKET               |\n";
        cout << "|------------------------------------------------------|\n";
        cout << "|                                                      |\n";
        cout << "|  1. Login                                            |\n";
        cout << "|  2. Keluar Program                                   |\n";
        cout << "|                                                      |\n";
        cout << "|------------------------------------------------------|\n";
        cout << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore();
        
        switch(pilihan) {
            case 1:
                if (login()) {
                    if (currentUser->role == "admin") {
                        menuAdminUtama();
                    } else {
                        menuKasir();
                    }
                }
                break;
            case 2:
                cout << "\nTerima kasih telah menggunakan sistem!\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                cout << "Tekan Enter untuk melanjutkan...";
                cin.ignore();
        }
    } while(pilihan != 2);
}

// ==============================
// MAIN PROGRAM
// ==============================
int main() {
    loadDefaultUsers();
    bacaUsersDariFile();
    
    loadPreloadBarang();
    avlDiskon.loadDiskonDefault();
    
    menuUtamaProgram();
    
    cout << "\nMembersihkan data...\n";
    hapusSemuaBarang();
    hapusSemuaKeranjang();
    hapusSemuaRestock();
    hapusSemuaStack();
    
    simpanUsersKeFile();
    
    cout << "Program selesai.\n";
    return 0;
}