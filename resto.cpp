#include "resto.h"

void createListPesanan(ListPesanan &daftarLalu) {
    daftarLalu.first = NULL;
}

void createListMenu(ListMenu &daftarLalu) {
    daftarLalu.first = NULL;
    daftarLalu.last = NULL;
}

void insertPesanan(ListPesanan &daftarLalu, InfoPesanan dataBaru) {
    adrPesanan elemenBaru = new ElmPesanan;
    elemenBaru->info = dataBaru;
    elemenBaru->relasi = NULL;
    elemenBaru->next = NULL;
    if (daftarLalu.first == NULL) {
        daftarLalu.first = elemenBaru;
    } else {
        adrPesanan penunjuk = daftarLalu.first;
        while (penunjuk->next != NULL) { penunjuk = penunjuk->next; }
        penunjuk->next = elemenBaru;
    }
}

void insertMenu(ListMenu &daftarLalu, InfoMenu dataBaru) {
    adrMenu elemenBaru = new ElmMenu;
    elemenBaru->info = dataBaru;
    elemenBaru->next = NULL;
    elemenBaru->prev = NULL;
    if (daftarLalu.first == NULL) {
        daftarLalu.first = elemenBaru;
        daftarLalu.last = elemenBaru;
    } else {
        daftarLalu.last->next = elemenBaru;
        elemenBaru->prev = daftarLalu.last;
        daftarLalu.last = elemenBaru;
    }
}

void tambahMenuKePesanan(ListPesanan &daftarPesanan, ListMenu &daftarMenu, int nomorMeja, int urutan, string namaMenu) {
    adrPesanan pParent = cariPesanan(daftarPesanan, nomorMeja, urutan);
    adrMenu pChild = cariMenu(daftarMenu, namaMenu);
    if (pParent != NULL && pChild != NULL) {
        adrRelasi baru = new ElmRelasi;
        baru->menu = pChild;
        baru->next = pParent->relasi;
        pParent->relasi = baru;
    }
}

adrPesanan cariPesanan(ListPesanan daftarLalu, int nomorMeja, int urutan) {
    adrPesanan penunjuk = daftarLalu.first;
    while (penunjuk != NULL) {
        if (penunjuk->info.nomorMeja == nomorMeja) {
            return penunjuk;
        }
        penunjuk = penunjuk->next;
    }
    return NULL;
}

adrMenu cariMenu(ListMenu daftarLalu, string namaMenu) {
    adrMenu penunjuk = daftarLalu.first;
    while (penunjuk != NULL) {
        if (penunjuk->info.namaMenu == namaMenu) {
            return penunjuk;
        }
        penunjuk = penunjuk->next;
    }
    return NULL;
}

bool cekMenuDiPesanan(adrPesanan p, adrMenu m) {
    if (p == NULL || m == NULL) return false;
    adrRelasi r = p->relasi;
    while (r != NULL) {
        if (r->menu == m) return true;
        r = r->next;
    }
    return false;
}

void hapusMenuDariPesanan(ListPesanan &daftarLalu, int nomorMeja, int urutan, string namaMenu) {
    adrPesanan p = cariPesanan(daftarLalu, nomorMeja, urutan);
    if (p != NULL) {
        adrRelasi r = p->relasi, sebelum = NULL;
        while (r != NULL) {
            if (r->menu->info.namaMenu == namaMenu) {
                if (sebelum == NULL) p->relasi = r->next;
                else sebelum->next = r->next;
                delete r; return;
            }
            sebelum = r; r = r->next;
        }
    }
}

void hapusPesanan(ListPesanan &daftarLalu, int nomorMeja, int urutan) {
    adrPesanan p = daftarLalu.first, sebelum = NULL;
    while (p != NULL && p->info.nomorMeja != nomorMeja) {
        sebelum = p; p = p->next;
    }
    if (p != NULL) {
        adrRelasi r = p->relasi;
        while (r != NULL) { adrRelasi t = r; r = r->next; delete t; }
        if (sebelum == NULL) daftarLalu.first = p->next;
        else sebelum->next = p->next;
        delete p;
    }
}

void hapusMenu(ListMenu &daftarMenu, ListPesanan &daftarPesanan, string namaMenu) {
    adrMenu m = cariMenu(daftarMenu, namaMenu);
    if (m != NULL) {
        adrPesanan p = daftarPesanan.first;
        while (p != NULL) {
            hapusMenuDariPesanan(daftarPesanan, p->info.nomorMeja, p->info.urutanPemesanan, namaMenu);
            p = p->next;
        }
        if (m == daftarMenu.first && m == daftarMenu.last) { daftarMenu.first = NULL; daftarMenu.last = NULL; }
        else if (m == daftarMenu.first) { daftarMenu.first = m->next; daftarMenu.first->prev = NULL; }
        else if (m == daftarMenu.last) { daftarMenu.last = m->prev; daftarMenu.last->next = NULL; }
        else { m->prev->next = m->next; m->next->prev = m->prev; }
        delete m;
    }
}

void showSemuaPesanan(ListPesanan daftarLalu) {
    adrPesanan p = daftarLalu.first;
    while (p != NULL) {
        cout << "Meja " << p->info.nomorMeja << " (" << p->info.namaPemesan << ")" << endl;
        p = p->next;
    }
}

void showSemuaMenu(ListMenu daftarLalu) {
    adrMenu m = daftarLalu.first;
    while (m != NULL) {
        cout << "Menu: " << m->info.namaMenu << " | Harga: " << m->info.hargaMenu << endl;
        m = m->next;
    }
}

void showMenuDariPesanan(ListPesanan daftarLalu, int nomorMeja, int urutan) {
    adrPesanan p = cariPesanan(daftarLalu, nomorMeja, urutan);
    if (p != NULL) {
        adrRelasi r = p->relasi;
        while (r != NULL) {
            cout << " - " << r->menu->info.namaMenu << endl;
            r = r->next;
        }
    }
}

void showPesananDanMenu(ListPesanan daftarLalu) {
    adrPesanan p = daftarLalu.first;
    while (p != NULL) {
        cout << "Meja " << p->info.nomorMeja << ":" << endl;
        showMenuDariPesanan(daftarLalu, p->info.nomorMeja, p->info.urutanPemesanan);
        p = p->next;
    }
}

void showMenuDanPesanan(ListMenu daftarMenu, ListPesanan daftarPesanan) {
    adrMenu m = daftarMenu.first;
    while (m != NULL) {
        cout << "Menu " << m->info.namaMenu << " di meja: ";
        adrPesanan p = daftarPesanan.first;
        bool ada = false;
        while (p != NULL) {
            if (cekMenuDiPesanan(p, m)) { cout << p->info.nomorMeja << " "; ada = true; }
            p = p->next;
        }
        cout << endl;
        m = m->next;
    }
}

void showPesananDariMenu(ListPesanan daftarPesanan, string namaMenu) {
    adrPesanan p = daftarPesanan.first;
    adrMenu m = cariMenu({NULL,NULL}, namaMenu);
    cout << "Menu ini di pesan oleh meja no: ";
    while (p != NULL) {
        adrRelasi r = p->relasi;
        bool ketemu = false;
        while (r != NULL && !ketemu) {
            if (r->menu->info.namaMenu == namaMenu) { cout << p->info.nomorMeja << " "; ketemu = true; }
            r = r->next;
        }
        p = p->next;
    }
    cout << endl;
}

void hitungMenuPerPesanan(ListPesanan daftarLalu) {
    adrPesanan p = daftarLalu.first;
    while (p != NULL) {
        int c = 0; adrRelasi r = p->relasi;
        while (r != NULL) { c++; r = r->next; }
        cout << "Meja " << p->info.nomorMeja << ": " << c << " item" << endl;
        p = p->next;
    }
}

int hitungPesananDariMenu(ListPesanan daftarLalu, string namaMenu) {
    int jumlah = 0;
    adrPesanan p = daftarLalu.first;
    while (p != NULL) {
        adrRelasi r = p->relasi;
        bool ketemu = false;
        while (r != NULL && !ketemu) {
            if (r->menu->info.namaMenu == namaMenu) { jumlah++; ketemu = true; }
            r = r->next;
        }
        p = p->next;
    }
    return jumlah;
}

int hitungMenuTanpaPesanan(ListMenu daftarMenu, ListPesanan daftarPesanan) {
    int jumlah = 0;
    adrMenu m = daftarMenu.first;
    while (m != NULL) {
        if (hitungPesananDariMenu(daftarPesanan, m->info.namaMenu) == 0) { jumlah++; }
        m = m->next;
    }
    return jumlah;
}

void gantiMenuPadaPesanan(ListPesanan &daftarLalu, ListMenu &daftarMenu, int nomorMeja, int urutan, string lama, string baru) {
    adrPesanan p = cariPesanan(daftarLalu, nomorMeja, urutan);
    adrMenu mBaru = cariMenu(daftarMenu, baru);
    if (p != NULL && mBaru != NULL) {
        adrRelasi r = p->relasi;
        while (r != NULL) {
            if (r->menu->info.namaMenu == lama) { r->menu = mBaru; return; }
            r = r->next;
        }
    }
}
