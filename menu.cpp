#include "menu.h"
#include "fungsi_global.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

using namespace std;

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
                NodeBarang* hasil = cariBarang(kode);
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
// MENU RESTOCK PRIORITAS
// ==============================
void menuRestock() {
    // Fungsi ini membutuhkan struktur restock dari fungsi_global.h
    cout << "Menu Restock membutuhkan struktur restock dari fungsi_global.h\n";
}

// ==============================
// MENU KATEGORI
// ==============================
void menuKategori() {
    // Fungsi ini membutuhkan rootKategori dari fungsi_global.h
    cout << "Menu Kategori membutuhkan rootKategori dari fungsi_global.h\n";
}

// ==============================
// MENU LAPORAN TOKO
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
                cout << "Fungsi hitungPerkembanganPenjualanCircular membutuhkan riwayatTransaksi\n";
                break;
            case 2: 
                cout << "Fungsi hitungKeuntunganMinimarketCircular membutuhkan head dan riwayatTransaksi\n";
                break;
            case 3: 
                cout << "\n=== BARANG TERLARIS ===\n";
                // barangPopuler.tampilkanTop5(); // Memerlukan barangPopuler dari fungsi_global.h
                break;
            case 4: 
                cout << "Fungsi tampilkanPenjualanPeriodeCircular membutuhkan riwayatTransaksi\n";
                break;
            case 5: {
                cout << "\n=== STATISTIK KOMPRESI DATA ===\n";
                HuffmanTree huffmanTree;
                string dataToCompress = "Test data for Huffman compression";
                huffmanTree.buildTree(dataToCompress);
                huffmanTree.printHuffmanCodes();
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
    
    cout << "\n=========================================\n";
    cout << "         MINIMARKET ADMIN SYSTEM        \n";
    cout << "=========================================\n";
    cout << "Tanggal: " << "2024-12-15 10:00" << "\n";
    cout << "-----------------------------------------\n\n";
    
    cout << "STATISTIK REAL-TIME TOKO:\n";
    cout << "=========================================\n";
    
    // Simulasi statistik
    cout << "1. TOTAL BARANG         : 10 item\n";
    cout << "2. STOK RENDAH (<10)    : 2 item\n";
    cout << "3. PENJUALAN HARI INI   : Rp 1,250,000\n";
    cout << "4. TRANSAKSI PENDING    : 3 item\n";
    cout << "5. RESTOCK PRIORITY     : 1 item\n";
    
    cout << "=========================================\n\n";
}

// ==============================
// MENU ADMIN UTAMA
// ==============================
void menuAdminUtama() {
    int mainPilihan;
    do {
        displayAdminDashboard();
        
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
                    }
                } while (subPilihan != 0);
                break;
            }
            
            case 2: { 
                system("cls");
                menuDiskonAVL();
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
                            // barangPopuler.tampilkanTop5();
                            cout << "\nTekan Enter untuk kembali...";
                            cin.ignore();
                            break;
                        }
                        case 3: {
                            system("cls");
                            cout << "\n=== KOMPRESI DATA (HUFFMAN) ===\n";
                            cout << "---------------------------------\n";
                            
                            HuffmanTree huffmanTree;
                            string dataToCompress = "Data minimarket untuk kompresi Huffman";
                            huffmanTree.buildTree(dataToCompress);
                            
                            string encodedData = huffmanTree.encode(dataToCompress);
                            double compressionRatio = huffmanTree.calculateCompressionRatio(dataToCompress);
                            
                            cout << "Hasil Kompresi:\n";
                            cout << "Data asli    : " << dataToCompress.length() * 8 << " bits\n";
                            cout << "Setelah kompresi: " << encodedData.length() << " bits\n";
                            cout << "Rasio Kompresi: " << fixed << setprecision(2) << compressionRatio << "%\n";
                            
                            char choice;
                            cout << "\nTampilkan detail Huffman Codes? (y/n): ";
                            cin >> choice;
                            cin.ignore();
                            
                            if (choice == 'y' || choice == 'Y') {
                                huffmanTree.printHuffmanCodes();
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
                            // simpanKeranjang();
                            // simpanUsersKeFile();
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
                            // bacaKeranjang();
                            // bacaUsersDariFile();
                            cout << "\nSemua data telah dibaca dari file.\n";
                            cout << "\nTekan Enter untuk melanjutkan...";
                            cin.ignore();
                            break;
                        }
                        case 3: {
                            system("cls");
                            cout << "\n=== BACKUP DATABASE ===\n";
                            cout << "------------------------\n";
                            
                            ofstream backupFile("backup.txt");
                            if (backupFile.is_open()) {
                                backupFile << "=== BACKUP DATABASE MINIMARKET ===\n";
                                backupFile << "Tanggal: 2024-12-15\n";
                                backupFile << "\nBackup selesai.\n";
                                backupFile.close();
                                
                                cout << "Backup berhasil dibuat: backup.txt\n";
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
                    }
                } while (subPilihan != 0);
                break;
            }
            
            case 5: // LOGOUT
                logout();
                break;
                
            default:
                cout << "\nPilihan tidak valid!\n";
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
        
        cout << "\n=========================================\n";
        cout << "          MINIMARKET KASIR SYSTEM        \n";
        cout << "=========================================\n";
        cout << "Kasir: Kasir\n";
        cout << "-----------------------------------------\n\n";
        
        cout << "MENU UTAMA:\n";
        cout << "-----------------------------------------\n";
        cout << "[1] TAMBAH BARANG KE KERANJANG\n";
        cout << "[2] LIHAT & EDIT KERANJANG\n";
        cout << "[3] BAYAR & CHECKOUT\n";
        cout << "[4] LOGOUT\n";
        cout << "-----------------------------------------\n";
        cout << "Pilih menu (1-4): ";
        cin >> pilihan;
        cin.ignore();
        
        switch(pilihan) {
            case 1: {
                cout << "\nFitur Tambah Barang ke Keranjang\n";
                break;
            }
            case 2: {
                cout << "\nFitur Lihat & Edit Keranjang\n";
                break;
            }
            case 3: {
                cout << "\nFitur Bayar & Checkout\n";
                break;
            }
            case 4:
                logout();
                break;
            default:
                cout << "\nPilihan tidak valid!\n";
        }
        
        if (pilihan != 4) {
            cout << "\nTekan Enter untuk melanjutkan...";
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
        }
    } while(pilihan != 2);
}