#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>

using namespace std;

// ==============================
// STRUCT untuk User (Circular Linked List)
// ==============================
struct User {
    string username;
    string password;
    string role;
    User* next;
    
    User(string u, string p, string r);
};

// Deklarasi fungsi untuk User Management
void tambahUser(string username, string password, string role);
User* cariUser(string username);
void loadDefaultUsers();
void simpanUsersKeFile();
void bacaUsersDariFile();
bool login();
void logout();

#endif