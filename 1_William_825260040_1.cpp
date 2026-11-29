void simpanKursi() {
    ofstream f(FILE_KURSI);
    for (int i = 0; i < JUMLAH_BARIS; i++) {
        for (int j = 0; j < JUMLAH_KOLOM; j++) {
            f << kursi[i][j];
            if (j < JUMLAH_KOLOM - 1) f << " ";
        }
        f << "\n";
    }
}

void kosongkanKursi() {
    for (int i = 0; i < JUMLAH_BARIS; i++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            kursi[i][j] = KOSONG;
}

void bacaKursi() {
    ifstream f(FILE_KURSI);
    if (!f) {                           // file belum ada -> buat baru
        kosongkanKursi();
        simpanKursi();
        return;
    }
    for (int i = 0; i < JUMLAH_BARIS; i++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            if (!(f >> kursi[i][j])) kursi[i][j] = KOSONG;
}

// ---------- Tampilan denah kursi (baris 132-147 di untar_air.cpp) ----------
// ---------------------------------------------------------
//  TAMPILAN
// ---------------------------------------------------------
void tampilDenah() {
    cout << "\n" << string(10, ' ') << "|";
    for (int j = 0; j < JUMLAH_KOLOM; j++)
        cout << setw(4) << HURUF_KURSI[j] << string(3, ' ');
    cout << "\n" << string(10, '-') << "+" << string(42, '-') << "\n";
    for (int i = 0; i < JUMLAH_BARIS; i++) {
        cout << left << setw(10) << ("Baris " + to_string(i + 1)) << "|" << right;
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            cout << setw(4) << kursi[i][j] << string(3, ' ');
        cout << "\n";
    }
    cout << "\nKeterangan: X = terisi | A/B/C = terisi + bagasi | . = kosong\n";
}

// ---------- Validasi huruf kursi (A-F) (baris 191-201 di untar_air.cpp) ----------
char inputHurufKursi(const string &pesan) {
    while (true) {
        cout << pesan;
        string s = bacaBaris();
        if (s.size() == 1) {
            char h = toupper(s[0]);
            if (HURUF_KURSI.find(h) != string::npos) return h;
        }
        cout << "  [!] Huruf kursi harus salah satu dari A, B, C, D, E, F.\n";
    }
}

// ---------- Validasi baris -> kelas (baris 223-227 di untar_air.cpp) ----------
int kelasDariBaris(int baris) {
    for (int k = 0; k < 3; k++)
        if (baris >= BARIS_AWAL[k] && baris <= BARIS_AKHIR[k]) return k;
    return -1;
}

// ---------- Menu 1: Mencari info kursi (baris 268-282 di untar_air.cpp) ----------
void cariInfoKursi() {
    cout << "\n=== MENCARI INFO KURSI ===\n";
    int baris = inputAngka("Nomor baris (1-15): ", 1, JUMLAH_BARIS);
    char huruf = inputHurufKursi("Huruf kursi (A-F): ");
    char status = kursi[baris - 1][HURUF_KURSI.find(huruf)];
    cout << "\nKursi " << baris << huruf << " (" << NAMA_KELAS[kelasDariBaris(baris)] << "):\n";
    if (status == KOSONG) {
        cout << "  -> Kursi masih KOSONG.\n";
    } else if (status == 'X') {
        cout << "  -> Kursi sudah TERISI (tanpa bagasi).\n";
    } else {
        cout << "  -> Kursi sudah TERISI dengan tambahan BAGASI " << status
             << " (" << KET_BAGASI[indeksBagasi(status)] << ").\n";
    }
}
