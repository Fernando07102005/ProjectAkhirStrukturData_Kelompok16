#include "huffman.h"
#include <algorithm>

// ==============================
// IMPLEMENTASI HUFFMAN NODE
// ==============================
HuffmanNode::HuffmanNode(char ch, int freq) : karakter(ch), frekuensi(freq), left(nullptr), right(nullptr) {}

// ==============================
// IMPLEMENTASI MIN HEAP NODE
// ==============================
MinHeapNode::MinHeapNode(HuffmanNode* node) : huffmanNode(node), next(nullptr) {}

// ==============================
// IMPLEMENTASI CIRCULAR PRIORITY QUEUE
// ==============================
CircularPriorityQueue::CircularPriorityQueue() : head(nullptr), size(0) {}

void CircularPriorityQueue::push(HuffmanNode* newNode) {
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

HuffmanNode* CircularPriorityQueue::pop() {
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

int CircularPriorityQueue::getSize() {
    return size;
}

bool CircularPriorityQueue::isEmpty() {
    return size == 0;
}

// ==============================
// IMPLEMENTASI CODE NODE
// ==============================
HuffmanTree::CodeNode::CodeNode(char ch, string c) : karakter(ch), kode(c), next(nullptr) {}

// ==============================
// IMPLEMENTASI HUFFMAN TREE
// ==============================
HuffmanTree::HuffmanTree() : root(nullptr), codeHead(nullptr) {}

HuffmanTree::~HuffmanTree() {
    deleteTree(root);
    deleteCodes();
}

void HuffmanTree::generateCodes(HuffmanNode* node, string code) {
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

void HuffmanTree::printTree(HuffmanNode* node, int level) {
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

void HuffmanTree::deleteTree(HuffmanNode* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void HuffmanTree::deleteCodes() {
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

int HuffmanTree::findFrequency(HuffmanNode* node, char ch) {
    if (!node) return 0;
    if (node->karakter == ch) return node->frekuensi;
    
    int leftFreq = findFrequency(node->left, ch);
    if (leftFreq > 0) return leftFreq;
    
    return findFrequency(node->right, ch);
}

void HuffmanTree::buildTree(string data) {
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

void HuffmanTree::printHuffmanCodes() {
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

void HuffmanTree::printTreeStructure() {
    if (!root) {
        cout << "Pohon Huffman kosong!\n";
        return;
    }
    
    cout << "\nSTRUKTUR POHON HUFFMAN (Circular Implementation):\n";
    cout << "==================================================\n";
    printTree(root);
    cout << "==================================================\n";
}

string HuffmanTree::getCode(char ch) {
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

string HuffmanTree::encode(string data) {
    string encoded = "";
    for (char ch : data) {
        string code = getCode(ch);
        if (!code.empty()) {
            encoded += code;
        }
    }
    return encoded;
}

double HuffmanTree::calculateCompressionRatio(string originalData) {
    string encoded = encode(originalData);
    int originalBits = originalData.length() * 8;
    int compressedBits = encoded.length();
    
    if (originalBits == 0) return 0.0;
    
    double ratio = (1.0 - (double)compressedBits / originalBits) * 100.0;
    return ratio;
}

void HuffmanTree::displayCodeList() {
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