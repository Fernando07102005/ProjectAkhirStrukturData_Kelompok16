#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ==============================
// STRUCT HUFFMAN NODE untuk Circular Linked List
// ==============================
struct HuffmanNode {
    char karakter;
    int frekuensi;
    HuffmanNode* left;
    HuffmanNode* right;
    
    HuffmanNode(char ch, int freq);
};

// ==============================
// CIRCULAR LINKED LIST PRIORITY QUEUE untuk Huffman
// ==============================
struct MinHeapNode {
    HuffmanNode* huffmanNode;
    MinHeapNode* next;
    
    MinHeapNode(HuffmanNode* node);
};

class CircularPriorityQueue {
private:
    MinHeapNode* head;
    int size;
    
public:
    CircularPriorityQueue();
    void push(HuffmanNode* newNode);
    HuffmanNode* pop();
    int getSize();
    bool isEmpty();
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
        
        CodeNode(char ch, string c);
    };
    
    CodeNode* codeHead;
    
    void generateCodes(HuffmanNode* node, string code);
    void printTree(HuffmanNode* node, int level);
    void deleteTree(HuffmanNode* node);
    void deleteCodes();
    int findFrequency(HuffmanNode* node, char ch);
    
public:
    HuffmanTree();
    ~HuffmanTree();
    
    void buildTree(string data);
    void printHuffmanCodes();
    void printTreeStructure();
    string getCode(char ch);
    string encode(string data);
    double calculateCompressionRatio(string originalData);
    void displayCodeList();
};

#endif