#include "resto.h"

int main() {
    ListPesanan daftarUtamaPesanan;
    ListMenu daftarUtamaMenu;
    createListPesanan(daftarUtamaPesanan);
    createListMenu(daftarUtamaMenu);

    int pilihanAngka = -1;
    int inputNomorMeja, inputUrutan, inputHarga, inputSelesai;
    string inputNamaPemesan, inputNamaMenu, inputJenisMenu, menuLama, menuBaru;

    while (pilihanAngka != 0) {
        cout << "\n--- RESTORAN  ---\n";
        cout << "1.   Pesanan\n";
        cout << "2.  Tambah  Menu \n";
        cout << "3.  tambahkan menu ke pesanan\n";
        cout << "4.  pembatalan pemesanan \n";
        cout << "5.  menghapus menu\n";
        cout << "6.  hapus menu yang di pesan\n";
        cout << "7.  Cari Pesanan \n";
        cout << "8.  Cari Menu \n";
        cout << "9.  Cek pesanan meja \n";
        cout << "10. Tampilkan Semua Pesanan \n";
        cout << "11. Tampilkan Semua Menu \n";
        cout << "12. Tampilkan Menu dari Meja Tertentu \n";
        cout << "13. Tampilkan meja dan menu yang di pesan \n";
        cout << "14. Tampilkan Menu dan meja pemesan\n";
        cout << "15. Tampilkan Pesanan dari Menu Tertentu \n";
        cout << "16. Hitung Menu per Pesanan \n";
        cout << "17. Hitung Peminat Menu Tertentu \n";
        cout << "18. Hitung Menu Tanpa Pesanan \n";
        cout << "19. Ganti Menu di Pesanan \n";
        cout << "0.  Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihanAngka;

        if (pilihanAngka == 1) {
            
            cout << "\n--- INPUT PESANAN BARU ---" << endl;
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            cout << "Nama Pemesan: "; cin >> inputNamaPemesan;
            insertPesanan(daftarUtamaPesanan, {inputNomorMeja, inputUrutan, inputNamaPemesan});

            cout << "\nData pesanan berhasil disimpan." << endl;
            cout << "--- SILAKAN MASUKKAN MENU PESANAN ---" << endl;

            inputSelesai = 0;
            while (inputSelesai != 1) {
                
                cout << "\nNama Menu: "; cin >> inputNamaMenu;
                cout << "Jenis: "; cin >> inputJenisMenu;
                cout << "Harga: "; cin >> inputHarga;
                insertMenu(daftarUtamaMenu, {inputNamaMenu, inputJenisMenu, inputHarga});
                tambahMenuKePesanan(daftarUtamaPesanan, daftarUtamaMenu, inputNomorMeja, inputUrutan, inputNamaMenu);

                cout << "Ketik 1 jika selesai, 0 untuk tambah menu lagi: ";
                cin >> inputSelesai;
            }
        }
        else if (pilihanAngka == 2) {
            
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            cout << "Jenis: "; cin >> inputJenisMenu;
            cout << "Harga: "; cin >> inputHarga;
            insertMenu(daftarUtamaMenu, {inputNamaMenu, inputJenisMenu, inputHarga});
        }
        else if (pilihanAngka == 3) {
        
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            tambahMenuKePesanan(daftarUtamaPesanan, daftarUtamaMenu, inputNomorMeja, inputUrutan, inputNamaMenu);
        }
        else if (pilihanAngka == 4) {
            
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            hapusPesanan(daftarUtamaPesanan, inputNomorMeja, inputUrutan);
        }
        else if (pilihanAngka == 5) {
            
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            hapusMenu(daftarUtamaMenu, daftarUtamaPesanan, inputNamaMenu);
        }
        else if (pilihanAngka == 6) {
            
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            hapusMenuDariPesanan(daftarUtamaPesanan, inputNomorMeja, inputUrutan, inputNamaMenu);
        }
        else if (pilihanAngka == 7) {
            
            cout << "Cari Meja: "; cin >> inputNomorMeja;
            if (cariPesanan(daftarUtamaPesanan, inputNomorMeja, 0) != NULL) {
                cout << "Pesanan ditemukan.\n";
            } else {
                cout << "Pesanan tidak ditemukan.\n";
            }
        }
        else if (pilihanAngka == 8) {
            
            cout << "Cari Menu: "; cin >> inputNamaMenu;
            if (cariMenu(daftarUtamaMenu, inputNamaMenu) != NULL) {
                cout << "Menu ditemukan.\n";
            } else {
                cout << "Menu tidak ditemukan.\n";
            }
        }
        else if (pilihanAngka == 9) {
            
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            adrPesanan p = cariPesanan(daftarUtamaPesanan, inputNomorMeja, 0);
            adrMenu m = cariMenu(daftarUtamaMenu, inputNamaMenu);
            if (cekMenuDiPesanan(p, m)) {
                cout << "Meja dengan no " << inputNomorMeja << " memesan menu " << inputNamaMenu << endl;
                cout << "Relasi ditemukan.\n";
            } else {
                cout << "Relasi tidak ditemukan.\n";
            }
        }
        else if (pilihanAngka == 10) {
            
            showSemuaPesanan(daftarUtamaPesanan);
        }
        else if (pilihanAngka == 11) {
            
            showSemuaMenu(daftarUtamaMenu);
        }
        else if (pilihanAngka == 12) {
            
            cout << "No Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            showMenuDariPesanan(daftarUtamaPesanan, inputNomorMeja, inputUrutan);
        }
        else if (pilihanAngka == 13) {
            
            showPesananDanMenu(daftarUtamaPesanan);
        }
        else if (pilihanAngka == 14) {
            
            showMenuDanPesanan(daftarUtamaMenu, daftarUtamaPesanan);
        }
        else if (pilihanAngka == 15) {
            
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            showPesananDariMenu(daftarUtamaPesanan, inputNamaMenu);
        }
        else if (pilihanAngka == 16) {
            
            hitungMenuPerPesanan(daftarUtamaPesanan);
        }
        else if (pilihanAngka == 17) {
            
            cout << "Nama Menu: "; cin >> inputNamaMenu;
            cout << "Peminat: " << hitungPesananDariMenu(daftarUtamaPesanan, inputNamaMenu) << endl;
        }
        else if (pilihanAngka == 18) {
            
            cout << "Jumlah menu tak laku: " << hitungMenuTanpaPesanan(daftarUtamaMenu, daftarUtamaPesanan) << endl;
        }
        else if (pilihanAngka == 19) {
            
            cout << "Meja: "; cin >> inputNomorMeja;
            cout << "Urutan: "; cin >> inputUrutan;
            cout << "Menu Lama: "; cin >> menuLama;
            cout << "Menu Baru: "; cin >> menuBaru;
            gantiMenuPadaPesanan(daftarUtamaPesanan, daftarUtamaMenu, inputNomorMeja, inputUrutan, menuLama, menuBaru);
        }
    }

    return 0;
}
