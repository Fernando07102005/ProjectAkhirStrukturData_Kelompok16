#include "fungsi_global.h"
#include "menu.h"
#include "barang.h"
#include "user.h"
#include "diskon.h"
#include <iostream>

using namespace std;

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
    
    simpanUsersKeFile();
    
    cout << "Program selesai.\n";
    return 0;
}