#include "anime.h"

string gUsername = "saya";   // nama pengguna yang dipakai saat menulis review
bool gHabis = false;         // menjadi true bila input sudah habis (misal Ctrl+D), agar tidak berputar terus

// ======================= BAGIAN A : INPUT =======================

// membuang spasi di awal dan di akhir teks
string rapikan(string s) {
    int awal = 0;
    int akhir = s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) {
        awal++;
    }
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) {
        akhir--;
    }
    return s.substr(awal, akhir - awal + 1);
}

// menampilkan pertanyaan lalu membaca satu baris (boleh kosong)
string bacaTeks(string pesan) {
    string s;
    cout << pesan;
    if (!getline(cin, s)) {
        gHabis = true;
        return "";
    }
    return rapikan(s);
}

// sama seperti bacaTeks tetapi diulang sampai tidak kosong
string bacaTeksWajib(string pesan) {
    string s = bacaTeks(pesan);
    while (s == "") {
        if (gHabis) {
            return "-";
        }
        pesanGalat("Isian tidak boleh kosong.");
        s = bacaTeks(pesan);
    }
    return s;
}

// membaca bilangan bulat antara kecilNilai dan besarNilai; diulang bila salah
int bacaInt(string pesan, int kecilNilai, int besarNilai) {
    while (true) {
        string s = bacaTeks(pesan);
        if (gHabis) {
            return kecilNilai;
        }
        bool valid = (s != "" && s.length() <= 9);
        int hasil = 0;
        int n = s.length();
        for (int i = 0; i < n; i++) {
            if (s[i] < '0' || s[i] > '9') {
                valid = false;
            } else {
                hasil = hasil * 10 + (s[i] - '0');
            }
        }
        if (valid && hasil >= kecilNilai && hasil <= besarNilai) {
            return hasil;
        }
        pesanGalat("Masukkan angka bulat antara " + angka(kecilNilai) + " dan " + angka(besarNilai) + ".");
    }
}

// pertanyaan ya/tidak: true bila jawaban y atau ya
bool bacaYaTidak(string pesan) {
    while (true) {
        string s = kecil(bacaTeks(pesan));
        if (gHabis) {
            return false;
        }
        if (s == "y" || s == "ya") {
            return true;
        }
        if (s == "n" || s == "t" || s == "tidak") {
            return false;
        }
        pesanGalat("Jawab dengan y atau n.");
    }
}

// menunggu pengguna menekan Enter agar tampilan sempat dibaca
void jeda() {
    bacaTeks("\n  Tekan Enter untuk lanjut...");
}

// mengisi nilai bawaan "-" bila pengguna tidak mengisi apa pun
string kosongJadiStrip(string s) {
    if (s == "") {
        return "-";
    }
    return s;
}

// ======================= BAGIAN B : PILIHAN DARI DAFTAR =======================

string pilihTipe() {
    cout << "  Tipe: 1. TV   2. Movie   3. OVA   4. ONA   5. Special" << endl;
    int n = bacaInt("  Pilih tipe (1-5): ", 1, 5);
    if (n == 1) return "TV";
    if (n == 2) return "Movie";
    if (n == 3) return "OVA";
    if (n == 4) return "ONA";
    return "Special";
}

string pilihTayang() {
    cout << "  Status tayang: 1. Finished   2. Airing   3. Upcoming" << endl;
    int n = bacaInt("  Pilih status tayang (1-3): ", 1, 3);
    if (n == 1) return "Finished";
    if (n == 2) return "Airing";
    return "Upcoming";
}

string pilihUsia() {
    cout << "  Rating usia: 1. G   2. PG   3. PG-13   4. R-17+   5. R+" << endl;
    int n = bacaInt("  Pilih rating usia (1-5): ", 1, 5);
    if (n == 1) return "G";
    if (n == 2) return "PG";
    if (n == 3) return "PG-13";
    if (n == 4) return "R-17+";
    return "R+";
}

string pilihStatus() {
    cout << "  Status: 1. Belum ditonton   2. Sedang ditonton   3. Sudah ditonton" << endl;
    int n = bacaInt("  Pilih status (1-3): ", 1, 3);
    if (n == 1) return "Belum ditonton";
    if (n == 2) return "Sedang ditonton";
    return "Sudah ditonton";
}

// nama genre nomor n (1 - 15)
string namaGenre(int n) {
    if (n == 1) return "Action";
    if (n == 2) return "Adventure";
    if (n == 3) return "Comedy";
    if (n == 4) return "Drama";
    if (n == 5) return "Fantasy";
    if (n == 6) return "Horror";
    if (n == 7) return "Mystery";
    if (n == 8) return "Romance";
    if (n == 9) return "Sci-Fi";
    if (n == 10) return "Slice of Life";
    if (n == 11) return "Sports";
    if (n == 12) return "Supernatural";
    if (n == 13) return "Psychological";
    if (n == 14) return "Music";
    return "Other";
}

// menampilkan 15 genre dalam 3 kolom
void tampilGenre() {
    for (int i = 1; i <= 5; i++) {
        cout << "  " << kiri(angka(i) + ". " + namaGenre(i), 18)
             << kiri(angka(i + 5) + ". " + namaGenre(i + 5), 18)
             << kiri(angka(i + 10) + ". " + namaGenre(i + 10), 18) << endl;
    }
}

// memilih satu genre (untuk filter)
string pilihSatuGenre() {
    tampilGenre();
    return namaGenre(bacaInt("  Pilih genre (1-15): ", 1, 15));
}

// memilih beberapa genre sekaligus; genre yang tidak ada di daftar dimasukkan sebagai Other
string pilihGenre() {
    cout << "  Pilih genre (boleh lebih dari satu). Bila tidak ada yang cocok, pilih 15 (Other)." << endl;
    tampilGenre();
    string hasil = "";
    while (true) {
        int n = bacaInt("  Nomor genre (0 = selesai): ", 0, 15);
        if (n == 0) {
            if (hasil != "") {
                return hasil;
            }
            if (gHabis) {
                return "Other";
            }
            pesanGalat("Pilih minimal satu genre.");
        } else if (mengandung(hasil, namaGenre(n))) {
            pesanInfo(namaGenre(n) + " sudah dipilih.");
        } else {
            if (hasil != "") {
                hasil = hasil + ", ";
            }
            hasil = hasil + namaGenre(n);
            cout << "  Genre terpilih: " << hasil << endl;
        }
    }
}

// menampilkan daftar anime lalu meminta nomor; NULL bila dibatalkan
adrAnime pilihAnime(ListAnime L) {
    if (isEmpty(L)) {
        pesanInfo("Data anime masih kosong.");
        return NULL;
    }
    printParent(L);
    int n = bacaInt("\n  Nomor anime (0 = batal): ", 0, hitungParent(L));
    if (n == 0) {
        return NULL;
    }
    return ambilParent(L, n);
}

// memilih satu episode (season lalu nomor); NULL bila dibatalkan atau tidak ditemukan
adrEpisode pilihEpisode(adrAnime P) {
    if (P->child.first == NULL) {
        pesanInfo("Anime ini belum punya episode.");
        return NULL;
    }
    int season = 1;
    if (P->info.jumlahSeason > 1) {
        season = bacaInt("  Season (0 = batal): ", 0, P->info.jumlahSeason);
        if (season == 0) {
            return NULL;
        }
    }
    int nomor = bacaInt("  Nomor episode (0 = batal): ", 0, 9999);
    if (nomor == 0) {
        return NULL;
    }
    adrEpisode C = findChild(P, season, nomor);
    if (C == NULL) {
        pesanGalat("Episode tidak ditemukan.");
    }
    return C;
}

// bila status My List berubah otomatis, beri tahu pengguna
void laporStatus(adrAnime P, string lama) {
    if (P->info.statusList != lama) {
        pesanInfo("Status My List otomatis: " + lama + " -> " + P->info.statusList);
    }
}

// ======================= BAGIAN C : PARENT (ANIME) =======================

void aksiTambahAnime(ListAnime &L) {
    judulLayar("TAMBAH ANIME BARU");
    InfoAnime x;
    x.judul = bacaTeksWajib("  Judul                        : ");
    if (findParent(L, x.judul) != NULL) {
        pesanGalat("Anime \"" + x.judul + "\" sudah ada.");
        return;
    }
    x.judulAlt = kosongJadiStrip(bacaTeks("  Judul alternatif (Enter = -) : "));
    x.tipe = pilihTipe();
    x.jumlahEpisode = bacaInt("  Jumlah episode (0 = belum diketahui): ", 0, 5000);
    x.jumlahSeason = bacaInt("  Jumlah season                : ", 1, 50);
    x.statusTayang = pilihTayang();
    x.tahun = bacaInt("  Tahun tayang                 : ", 1900, 2100);
    x.studio = kosongJadiStrip(bacaTeks("  Studio (Enter = -)           : "));
    x.producer = kosongJadiStrip(bacaTeks("  Producer (Enter = -)         : "));
    x.durasi = bacaInt("  Durasi per episode (menit)   : ", 1, 600);
    x.ratingUsia = pilihUsia();
    x.genre = pilihGenre();
    x.sinopsis = kosongJadiStrip(bacaTeks("  Sinopsis (Enter = -)         : "));
    x.statusList = "Belum ditonton";
    x.favorit = false;

    adrAnime P = createParent(x);
    if (insertParent(L, P)) {
        pesanOK("Anime \"" + x.judul + "\" ditambahkan sebagai nomor " + angka(hitungParent(L)) + ".");
    }
}

void aksiHapusAnime(ListAnime &L) {
    judulLayar("HAPUS ANIME");
    adrAnime P = pilihAnime(L);
    if (P == NULL) {
        return;
    }
    string judul = P->info.judul;
    int jumlahEps = hitungEpisode(P);
    if (bacaYaTidak("  Hapus \"" + judul + "\" beserta " + angka(jumlahEps) + " episode dan review-nya? (y/n): ")) {
        deleteParent(L, P);
        pesanOK("Anime \"" + judul + "\" dihapus.");
    } else {
        pesanInfo("Dibatalkan.");
    }
}

void menuCari(ListAnime L) {
    int pilihan = -1;
    while (pilihan != 0) {
        judulLayar("CARI & FILTER ANIME");
        cout << "  1. Cari berdasarkan judul" << endl;
        cout << "  2. Filter berdasarkan genre" << endl;
        cout << "  3. Filter berdasarkan status My List" << endl;
        cout << "  4. Tampilkan favorit saja" << endl;
        cout << "  0. Kembali" << endl;
        pilihan = bacaInt("  Pilih menu: ", 0, 4);
        cout << endl;

        if (pilihan == 1) {
            printFilter(L, 1, bacaTeksWajib("  Kata kunci judul: "));
        } else if (pilihan == 2) {
            printFilter(L, 2, pilihSatuGenre());
        } else if (pilihan == 3) {
            printFilter(L, 3, pilihStatus());
        } else if (pilihan == 4) {
            printFilter(L, 4, "");
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

// ======================= BAGIAN D : CHILD EPISODE =======================

void aksiTambahEpisode(adrAnime P) {
    cout << endl;
    InfoEpisode x;
    x.season = 1;
    if (P->info.jumlahSeason > 1) {
        x.season = bacaInt("  Season (1-" + angka(P->info.jumlahSeason) + ")  : ", 1, P->info.jumlahSeason);
    }
    x.nomor = bacaInt("  Nomor episode      : ", 1, 9999);
    x.judul = bacaTeksWajib("  Judul episode      : ");
    x.ditonton = bacaYaTidak("  Sudah ditonton? (y/n): ");
    x.rating = 0;
    if (x.ditonton) {
        x.rating = bacaInt("  Rating 1-10 (0 = belum menilai): ", 0, 10);
    }

    string lama = P->info.statusList;
    if (insertChild(P, createChild(x))) {
        pesanOK("Episode ditambahkan (daftar tetap terurut season dan nomor).");
        laporStatus(P, lama);
    }
}

// mencari satu episode milik anime P dengan findChild, lalu menampilkan detailnya
void aksiCariEpisode(adrAnime P) {
    if (P->child.first == NULL) {
        pesanInfo("Anime ini belum punya episode.");
        return;
    }
    int season = 1;
    if (P->info.jumlahSeason > 1) {
        season = bacaInt("  Season (0 = batal): ", 0, P->info.jumlahSeason);
        if (season == 0) {
            return;
        }
    }
    int nomor = bacaInt("  Nomor episode (0 = batal): ", 0, 9999);
    if (nomor == 0) {
        return;
    }

    adrEpisode C = findChild(P, season, nomor);
    if (C != NULL) {
        printDetailEpisode(P, C);
        return;
    }

    int terakhir = nomorTerakhir(P, season);
    if (terakhir == 0) {
        pesanGalat("Season " + angka(season) + " belum punya episode.");
    } else if (nomor > terakhir) {
        pesanGalat(P->info.judul + " yang tersedia hanya sampai episode " + angka(terakhir) + ".");
    } else {
        pesanGalat("Episode " + angka(nomor) + " tidak ditemukan.");
    }
}

void aksiTandaiTonton(adrAnime P) {
    adrEpisode C = pilihEpisode(P);
    if (C == NULL) {
        return;
    }
    if (C->info.ditonton) {
        pesanInfo("Episode ini sudah ditandai ditonton.");
        return;
    }
    int rating = bacaInt("  Rating 1-10 (0 = belum menilai): ", 0, 10);
    string lama = P->info.statusList;
    setTonton(P, C, rating);
    pesanOK("Episode ditandai sudah ditonton.");
    laporStatus(P, lama);
}

// menghapus satu episode setelah konfirmasi y/n; status My List ikut dihitung ulang oleh deleteChild
void aksiHapusEpisode(adrAnime P) {
    adrEpisode C = pilihEpisode(P);
    if (C == NULL) {
        return;
    }
    string judul = C->info.judul;
    if (bacaYaTidak("  Hapus episode \"" + judul + "\"? (y/n): ")) {
        string lama = P->info.statusList;
        deleteChild(P, C);
        pesanOK("Episode \"" + judul + "\" dihapus.");
        laporStatus(P, lama);
    } else {
        pesanInfo("Dibatalkan.");
    }
}

// ======================= BAGIAN E : CHILD REVIEW =======================

void aksiTulisReview(adrAnime P) {
    adrReview lama = findReview(P, gUsername);
    if (lama != NULL) {
        pesanInfo("Anda sudah menulis review (" + angka(lama->info.skor) + "/10).");
        if (!bacaYaTidak("  Ganti dengan review baru? (y/n): ")) {
            return;
        }
        deleteReview(P, lama);
    }
    InfoReview x;
    x.username = gUsername;
    x.skor = bacaInt("  Skor 1-10       : ", 1, 10);
    x.komentar = kosongJadiStrip(bacaTeks("  Komentar (Enter = -): "));
    if (insertReview(P, createReview(x))) {
        pesanOK("Review disimpan. Score anime sekarang " + skorTeks(skorReview(P)) + ".");
    }
}

void aksiHapusReview(adrAnime P) {
    adrReview R = findReview(P, gUsername);
    if (R == NULL) {
        pesanInfo("Username \"" + gUsername + "\" belum menulis review untuk anime ini.");
    } else {
        deleteReview(P, R);
        pesanOK("Review dihapus.");
    }
}

void menuReview(adrAnime P) {
    int pilihan = -1;
    while (pilihan != 0) {
        judulLayar("REVIEW : " + P->info.judul);
        printReview(P);
        cout << endl;
        cout << "  Username aktif: " << gUsername << endl;
        cout << "  1. Tulis / ganti review saya" << endl;
        cout << "  2. Hapus review saya" << endl;
        cout << "  3. Ganti username" << endl;
        cout << "  0. Kembali" << endl;
        pilihan = bacaInt("  Pilih menu: ", 0, 3);
        if (pilihan == 1) {
            aksiTulisReview(P);
        } else if (pilihan == 2) {
            aksiHapusReview(P);
        } else if (pilihan == 3) {
            gUsername = bacaTeksWajib("  Username baru: ");
            pesanOK("Username aktif: " + gUsername);
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

// ======================= BAGIAN F : HALAMAN DETAIL, MY LIST, RANKING =======================

void menuDetail(ListAnime L, adrAnime P) {
    int pilihan = -1;
    while (pilihan != 0) {
        printDetailAnime(L, P);
        cout << endl;
        cout << "  DAFTAR EPISODE" << endl;
        printChild(P);
        cout << endl;
        cout << "  1. Tandai episode sudah ditonton (beri rating)" << endl;
        cout << "  2. Tambah episode" << endl;
        cout << "  3. Hapus episode" << endl;
        cout << "  4. Review" << endl;
        cout << "  5. Tambah / hapus dari favorit" << endl;
        cout << "  6. Cari episode" << endl;
        cout << "  0. Kembali" << endl;
        pilihan = bacaInt("  Pilih menu: ", 0, 6);

        if (pilihan == 1) {
            aksiTandaiTonton(P);
            jeda();
        } else if (pilihan == 2) {
            aksiTambahEpisode(P);
            jeda();
        } else if (pilihan == 3) {
            aksiHapusEpisode(P);
            jeda();
        } else if (pilihan == 4) {
            menuReview(P);
        } else if (pilihan == 5) {
            P->info.favorit = !P->info.favorit;
            if (P->info.favorit) {
                pesanOK("Ditambahkan ke favorit.");
            } else {
                pesanOK("Dihapus dari favorit.");
            }
            jeda();
        } else if (pilihan == 6) {
            aksiCariEpisode(P);
            jeda();
        }
    }
}

void menuMyList(ListAnime L) {
    int pilihan = -1;
    while (pilihan != 0) {
        judulLayar("MY LIST & FAVORIT");
        printRingkasan(L);
        cout << endl;
        cout << "  1. Belum ditonton" << endl;
        cout << "  2. Sedang ditonton" << endl;
        cout << "  3. Sudah ditonton" << endl;
        cout << "  4. Favorit" << endl;
        cout << "  0. Kembali" << endl;
        pilihan = bacaInt("  Pilih daftar: ", 0, 4);
        cout << endl;

        if (pilihan == 1) {
            printFilter(L, 3, "Belum ditonton");
        } else if (pilihan == 2) {
            printFilter(L, 3, "Sedang ditonton");
        } else if (pilihan == 3) {
            printFilter(L, 3, "Sudah ditonton");
        } else if (pilihan == 4) {
            printFilter(L, 4, "");
        }
        if (pilihan != 0) {
            jeda();
        }
    }
}

// ======================= BAGIAN G : MENU UTAMA =======================

void tampilMenuUtama(ListAnime L) {
    judulLayar("ANIME EPISODE TRACKER");
    cout << "  " << hitungParent(L) << " anime | " << hitungFavorit(L) << " favorit | username: " << gUsername << endl;
    garis('-');
    cout << "   1. Daftar anime                  6. My List & Favorit" << endl;
    cout << "   2. Cari & filter anime           7. Ranking anime" << endl;
    cout << "   3. Halaman detail anime          8. Tampilkan seluruh data (printAll)" << endl;
    cout << "   4. Tambah anime baru             9. Reset ke data contoh" << endl;
    cout << "   5. Hapus anime                   0. Keluar" << endl;
    garis('-');
}

int main() {
    ListAnime L;
    createList(L);
    isiDataContoh(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenuUtama(L);
        pilihan = bacaInt("  Pilih menu: ", 0, 9);

        if (pilihan == 1) {
            printParent(L);
            jeda();
        } else if (pilihan == 2) {
            menuCari(L);
        } else if (pilihan == 3) {
            adrAnime P = pilihAnime(L);
            if (P != NULL) {
                menuDetail(L, P);
            }
        } else if (pilihan == 4) {
            aksiTambahAnime(L);
            jeda();
        } else if (pilihan == 5) {
            aksiHapusAnime(L);
            jeda();
        } else if (pilihan == 6) {
            menuMyList(L);
        } else if (pilihan == 7) {
            printRanking(L);
            jeda();
        } else if (pilihan == 8) {
            printAll(L);
            jeda();
        } else if (pilihan == 9) {
            if (bacaYaTidak("  Semua perubahan akan hilang dan data contoh dimuat ulang. Lanjut? (y/n): ")) {
                kosongkanList(L);
                isiDataContoh(L);
                pesanOK("Data contoh dimuat ulang.");
            }
            jeda();
        }
    }

    kosongkanList(L);
    cout << endl << "  Terima kasih. Sampai jumpa!" << endl;
    return 0;
}
