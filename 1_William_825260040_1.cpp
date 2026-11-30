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

int indeksBagasi(char tanda) {          // 'A'->0, 'B'->1, 'C'->2, lainnya -> -1
    if (tanda == 'A') return 0;
    if (tanda == 'B') return 1;
    if (tanda == 'C') return 2;
    return -1;

void bacaPasangan(const string &namaFile, const string kunci[], int nilai[], int n) {
    ifstream cek(namaFile);
    if (!cek) {
        ofstream baru(namaFile);
        for (int i = 0; i < n; i++) baru << kunci[i] << "=" << nilai[i] << "\n";
        return;
    }
    string baris;
    while (getline(cek, baris)) {
        size_t pos = baris.find('=');
        if (pos == string::npos) continue;
        string k = trim(baris.substr(0, pos));
        for (size_t c = 0; c < k.size(); c++) k[c] = toupper(k[c]);
        int v = atoi(trim(baris.substr(pos + 1)).c_str());
        for (int i = 0; i < n; i++)
            if (k == kunci[i]) nilai[i] = v;
void tampilHarga() {
    cout << "\nDaftar Harga Tiket:\n";
    for (int k = 0; k < 3; k++)
        cout << "  " << k + 1 << ". " << left << setw(26) << NAMA_KELAS[k] << right
             << " baris " << BARIS_AWAL[k] << "-" << left << setw(2) << BARIS_AKHIR[k]
             << " : " << rupiah(hargaKelas[k]) << right << "\n";
}

void tampilBagasi() {
    cout << "\nPilihan Bagasi:\n";
    for (int b = 0; b < 3; b++)
        cout << "  " << KUNCI_BAGASI[b] << ". " << left << setw(10) << KET_BAGASI[b] << right
             << " = " << rupiah(hargaBagasi[b]) << "\n";
int pilihKelas() {                      // mengembalikan indeks kelas 0..2
    for (int k = 0; k < 3; k++)
        cout << "  " << k + 1 << ". " << NAMA_KELAS[k] << " (baris "
             << BARIS_AWAL[k] << "-" << BARIS_AKHIR[k] << ")\n";
    return inputAngka("Pilih kelas (1-3): ", 1, 3) - 1;

int hitungKosongKelas(int k) {
    int jumlah = 0;
    for (int b = BARIS_AWAL[k]; b <= BARIS_AKHIR[k]; b++)
        for (int j = 0; j < JUMLAH_KOLOM; j++)
            if (kursi[b - 1][j] == KOSONG) jumlah++;
    return jumlah;

void pesanKursi() {
    cout << "\n=== PEMESANAN KURSI ===\n";
    tampilHarga();
    string nama = "";
    while (nama.empty()) {
        cout << "\nNama pemesan: ";
        nama = bacaBaris();
        if (nama.empty()) cout << "  [!] Nama tidak boleh kosong.\n";
    }
    int k = pilihKelas();
    int kosong = hitungKosongKelas(k);
    if (kosong == 0) {
        cout << "\n[ERROR] Semua kursi " << NAMA_KELAS[k] << " sudah penuh.\n";
        return;
    }
    int jumlah = inputAngka("Banyak tiket yang ingin dipesan: ", 1, 1000);
    if (jumlah > kosong) {
        cout << "\n[ERROR] Jumlah tiket (" << jumlah << ") melebihi kursi kosong di "
             << NAMA_KELAS[k] << " (" << kosong << " kursi).\n";
        return;
    }

    tampilBagasi();
    Tiket dipesan[JUMLAH_BARIS * JUMLAH_KOLOM];
    int i = 0;
    while (i < jumlah) {
        cout << "\n--- Tiket " << i + 1 << " dari " << jumlah << " ---\n";
        int baris = inputAngka("Nomor baris (" + to_string(BARIS_AWAL[k]) + "-" +
                               to_string(BARIS_AKHIR[k]) + "): ", 1, JUMLAH_BARIS);
        char huruf = inputHurufKursi("Huruf kursi (A-F): ");
        if (baris < BARIS_AWAL[k] || baris > BARIS_AKHIR[k]) {
            cout << "[ERROR] Baris " << baris << " bukan bagian dari " << NAMA_KELAS[k]
                 << " (baris " << BARIS_AWAL[k] << "-" << BARIS_AKHIR[k] << ").\n";
            continue;
        }
        int kol = HURUF_KURSI.find(huruf);
        if (kursi[baris - 1][kol] != KOSONG) {
            cout << "[ERROR] Kursi " << baris << huruf << " sudah terisi. Pilih kursi lain.\n";
            continue;
        }
        char tanda = 'X';
        if (inputYaTidak("Tambah bagasi? (Y/T): ")) {
            while (true) {
                cout << "Pilih bagasi (A/B/C): ";
                string p = bacaBaris();
                if (p.size() == 1 && indeksBagasi(toupper(p[0])) >= 0) {
                    tanda = toupper(p[0]);
                    break;
                }
                cout << "  [!] Pilihan bagasi harus A, B, atau C.\n";
            }
        }
        kursi[baris - 1][kol] = tanda;
        dipesan[i].baris = baris;
        dipesan[i].huruf = huruf;
        dipesan[i].tanda = tanda;
        i++;
    }
    simpanKursi();

    time_t sekarang = time(NULL);
    char buf[30];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", localtime(&sekarang));
    strukTerakhir = buatStruk(nama, k, dipesan, jumlah, buf);

    cout << "\nPemesanan BERHASIL! Denah kursi terbaru:\n";
    tampilDenah();
    cout << strukTerakhir << "\n";
    tampilStatistik();
}

