#include "user.h"
#include "fungsi_global.h"

// ==============================
// IMPLEMENTASI USER
// ==============================
User::User(string u, string p, string r) : username(u), password(p), role(r), next(nullptr) {}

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