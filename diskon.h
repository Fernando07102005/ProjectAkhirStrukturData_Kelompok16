#ifndef DISKON_H
#define DISKON_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ==============================
// STRUCT DISKON untuk AVL TREE
// ==============================
struct Diskon {
    string kode;
    string nama;
    double minPembelian;    
    double persenDiskon;
    int prioritas;
    
    Diskon();
    Diskon(string k, string n, double min, double persen, int p);
    void tampil();
    
    bool operator<(const Diskon& other) const;
    bool operator>(const Diskon& other) const;
    bool operator==(const Diskon& other) const;
};

// ==============================
// AVL TREE NODE untuk DISKON
// ==============================
struct AVLDiskonNode {
    Diskon data;
    int height;
    AVLDiskonNode* left;
    AVLDiskonNode* right;
    
    AVLDiskonNode(Diskon d);
};

// ==============================
// CLASS AVL TREE untuk DISKON
// ==============================
class AVLTreeDiskon {
private:
    AVLDiskonNode* root;
    
    // Helper functions
    int getHeight(AVLDiskonNode* node);
    int getBalance(AVLDiskonNode* node);
    int max(int a, int b);
    
    AVLDiskonNode* rightRotate(AVLDiskonNode* y);
    AVLDiskonNode* leftRotate(AVLDiskonNode* x);
    AVLDiskonNode* insertRec(AVLDiskonNode* node, Diskon diskon);
    AVLDiskonNode* cariDiskonRec(AVLDiskonNode* node, double total);
    void inorderRec(AVLDiskonNode* node);
    int countNodesRec(AVLDiskonNode* node);
    void printTreeRec(AVLDiskonNode* node, int space);
    void clearRec(AVLDiskonNode* node);
    bool checkBalanced(AVLDiskonNode* node);
    
public:
    AVLTreeDiskon();
    ~AVLTreeDiskon();
    
    void tambahDiskon(Diskon diskon);
    Diskon* cariDiskonValid(double totalBelanja);
    double hitungDiskon(double totalBelanja);
    void tampilkanSemuaDiskon();
    void tampilkanStrukturAVL();
    int countNodes();
    int getHeight();
    bool isBalanced();
    void loadDiskonDefault();
};

#endif