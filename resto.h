#ifndef RESTO_H
#define RESTO_H

#include <iostream>
#include <string>
using namespace std;

struct InfoPesanan {
    int nomorMeja;
    int urutanPemesanan;
    string namaPemesan;
};

struct InfoMenu {
    string namaMenu;
    string jenisMenu;
    int hargaMenu;
};

typedef struct ElmPesanan *adrPesanan;
typedef struct ElmMenu *adrMenu;
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrMenu menu;
    adrRelasi next;
};

struct ElmPesanan {
    InfoPesanan info;
    adrRelasi relasi;
    adrPesanan next;
};

struct ListPesanan {
    adrPesanan first;
};

struct ElmMenu {
    InfoMenu info;
    adrMenu next;
    adrMenu prev;
};

struct ListMenu {
    adrMenu first;
    adrMenu last;
};

void createListPesanan(ListPesanan &LP);
void createListMenu(ListMenu &LM);
void insertPesanan(ListPesanan &LP, InfoPesanan x);
void insertMenu(ListMenu &LM, InfoMenu x);
void tambahMenuKePesanan(ListPesanan &LP, ListMenu &LM, int meja, int urut, string nama);
void hapusPesanan(ListPesanan &LP, int meja, int urut);
void hapusMenu(ListMenu &LM, ListPesanan &LP, string nama);
void hapusMenuDariPesanan(ListPesanan &LP, int meja, int urut, string nama);
adrPesanan cariPesanan(ListPesanan LP, int meja, int urut);
adrMenu cariMenu(ListMenu LM, string nama);
bool cekMenuDiPesanan(adrPesanan p, adrMenu m);
void showSemuaPesanan(ListPesanan LP);
void showSemuaMenu(ListMenu LM);
void showMenuDariPesanan(ListPesanan LP, int meja, int urut);
void showPesananDanMenu(ListPesanan LP);
void showMenuDanPesanan(ListMenu LM, ListPesanan LP);
void showPesananDariMenu(ListPesanan LP, string nama);
void hitungMenuPerPesanan(ListPesanan LP);
int hitungPesananDariMenu(ListPesanan LP, string nama);
int hitungMenuTanpaPesanan(ListMenu LM, ListPesanan LP);
void gantiMenuPadaPesanan(ListPesanan &LP, ListMenu &LM, int meja, int urut, string lama, string baru);

#endif
