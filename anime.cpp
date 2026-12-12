#include "anime.h"

// ======================= BAGIAN A : FUNGSI BANTU TEKS =======================

// mengubah semua huruf besar menjadi huruf kecil (untuk pencarian tanpa peduli kapital)
string kecil(string s) {
    int n = s.length();
    for (int i = 0; i < n; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

// true bila "kata" ada di dalam "teks" (huruf besar/kecil dianggap sama)
bool mengandung(string teks, string kata) {
 teks = kecil(teks);
    kata = kecil(kata);
    int n = teks.length();
    int m = kata.length();
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && teks[i + j] == kata[j]) {
            j++;
        }
        if (j == m) {
            return true;
        }
    }
    return false;}

// mengubah bilangan bulat menjadi teks (untuk perataan kolom tabel)
string angka(int n) {
    if (n == 0) {
        return "0";
    }
    bool negatif = false;
    if (n < 0) {
        negatif = true;
        n = -n;
    }
    string hasil = "";
    while (n > 0) {
        char c = '0' + n % 10;
        hasil = c + hasil;
        n = n / 10;
    }
    if (negatif) {
        hasil = "-" + hasil;
    }
    return hasil;
}

// score desimal ditampilkan 1 angka di belakang koma, contoh 8.7
string skorTeks(double skor) {
    int x = (int)(skor * 10 + 0.5);
    return angka(x / 10) + "." + angka(x % 10);
}

// rata kiri: tambah spasi di kanan sampai selebar "lebar", atau dipotong jika terlalu panjang
string kiri(string s, int lebar) {
    int n = s.length();
    if (n > lebar) {
        return s.substr(0, lebar - 2) + "..";
    }
    while (n < lebar) {
        s = s + " ";
        n++;
    }
    return s;
}

// rata kanan: tambah spasi di kiri (dipakai untuk angka)
string kanan(string s, int lebar) {
    int n = s.length();
    while (n < lebar) {
        s = " " + s;
        n++;
    }
    return s;
}

// mencetak garis sepanjang 87 karakter
void garis(char c) {
    for (int i = 0; i < 87; i++) {
        cout << c;
    }
    cout << endl;
}

// judul layar: garis, judul, garis
void judulLayar(string s) {
    cout << endl;
    garis('=');
    cout << "  " << s << endl;
    garis('=');
}

// mencetak "teks" dengan pembungkus baris (word wrap). "awal" dicetak di baris pertama,
// baris berikutnya diberi spasi sepanjang "awal" supaya rapi.
void cetakParagraf(string awal, string teks, int lebar) {
    string spasi = kiri("", awal.length());
    string baris = "";
    string kata = "";
    bool pertama = true;
    teks = teks + " ";
    int n = teks.length();
    for (int i = 0; i < n; i++) {
        if (teks[i] != ' ') {
            kata = kata + teks[i];
        } else if (kata != "") {
            int panjang = baris.length() + 1 + kata.length();
            if (baris == "") {
                baris = kata;
            } else if (panjang > lebar) {
                if (pertama) {
                    cout << awal << baris << endl;
                    pertama = false;
                } else {
                    cout << spasi << baris << endl;
                }
                baris = kata;
            } else {
                baris = baris + " " + kata;
            }
            kata = "";
        }
    }
    if (pertama) {
        cout << awal << baris << endl;
    } else {
        cout << spasi << baris << endl;
    }
}

// satu baris informasi "Label : nilai" (nilai panjang otomatis dibungkus)
void cetakInfo(string label, string nilai) {
    cetakParagraf("  " + kiri(label, 17) + ": ", nilai, 55);
}

void pesanOK(string s) {
    cout << "  [OK] " << s << endl;
}

void pesanGalat(string s) {
    cout << "  [!]  " << s << endl;
}

void pesanInfo(string s) {
    cout << "  [i]  " << s << endl;
}

// ======================= BAGIAN B : OPERASI LIST & PARENT =======================

void createList(ListAnime &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmpty(ListAnime L) {
    return L.first == NULL;
}

int hitungParent(ListAnime L) {
    int n = 0;
    adrAnime P = L.first;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}

// membuat elemen parent baru; semua pointer dan semua list child dikosongkan
adrAnime createParent(InfoAnime x) {
    adrAnime P = new ElmAnime;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    P->child.first = NULL;
    P->child.last = NULL;
    P->review.first = NULL;
    return P;
}

// mencari anime berdasarkan judul (persis, huruf besar/kecil dianggap sama); NULL bila tidak ada
adrAnime findParent(ListAnime L, string judul) {
    adrAnime P = L.first;
    while (P != NULL && kecil(P->info.judul) != kecil(judul)) {
        P = P->next;
    }
    return P;
}

// mengambil anime urutan ke-"no" (mulai 1) dari list; NULL bila tidak ada
adrAnime ambilParent(ListAnime L, int no) {
    adrAnime P = L.first;
    int i = 1;
    while (P != NULL && i < no) {
        P = P->next;
        i++;
    }
    if (no < 1) {
        return NULL;
    }
    return P;
}

// insert last. Data yang tidak memenuhi aturan ditolak, elemen dibuang (delete) agar tidak bocor.
bool insertParent(ListAnime &L, adrAnime P) {
    if (P == NULL) {
        return false;
    }
    if (P->info.judul == "") {
        pesanGalat("Judul anime tidak boleh kosong.");
        delete P;
        return false;
    }
    if (findParent(L, P->info.judul) != NULL) {
        pesanGalat("Anime \"" + P->info.judul + "\" sudah ada (judul tidak boleh kembar).");
        delete P;
        return false;
    }
    if (P->info.jumlahEpisode < 0 || P->info.jumlahSeason < 1) {
        pesanGalat("Jumlah episode tidak boleh negatif dan jumlah season minimal 1.");
        delete P;
        return false;
    }

    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
    return true;
}

// membebaskan semua elemen child (episode dan review) milik satu anime
void kosongkanChild(adrAnime P) {
    while (P->child.first != NULL) {
        adrEpisode C = P->child.first;
        P->child.first = C->next;
        delete C;
    }
    P->child.last = NULL;

    while (P->review.first != NULL) {
        adrReview R = P->review.first;
        P->review.first = R->next;
        delete R;
    }
}

// menghapus parent dari list. 4 kasus: satu-satunya, pertama, terakhir, tengah.
bool deleteParent(ListAnime &L, adrAnime P) {
    if (P == NULL || isEmpty(L)) {
        return false;
    }

    if (P->prev == NULL) {          // P elemen pertama (atau satu-satunya)
        L.first = P->next;
    } else {
        P->prev->next = P->next;
    }
    if (P->next == NULL) {          // P elemen terakhir (atau satu-satunya)
        L.last = P->prev;
    } else {
        P->next->prev = P->prev;
    }

    kosongkanChild(P);              // child ikut dibebaskan
    delete P;
    return true;
}

// menghapus seluruh isi list (dipakai saat reset data dan saat program selesai)
void kosongkanList(ListAnime &L) {
    while (L.first != NULL) {
        deleteParent(L, L.first);
    }
}

// ======================= BAGIAN C : CHILD EPISODE =======================

adrEpisode createChild(InfoEpisode x) {
    adrEpisode C = new ElmEpisode;
    C->info = x;
    C->next = NULL;
    C->prev = NULL;
    return C;
}

// mencari episode di dalam list episode milik anime P saja
adrEpisode findChild(adrAnime P, int season, int nomor) {
    if (P == NULL) {
        return NULL;
    }
    adrEpisode C = P->child.first;
    while (C != NULL && !(C->info.season == season && C->info.nomor == nomor)) {
        C = C->next;
    }
    return C;
}

int hitungEpisode(adrAnime P) {
    int n = 0;
    adrEpisode C = P->child.first;
    while (C != NULL) {
        n++;
        C = C->next;
    }
    return n;
}

int hitungDitonton(adrAnime P) {
    int n = 0;
    adrEpisode C = P->child.first;
    while (C != NULL) {
        if (C->info.ditonton) {
            n++;
        }
        C = C->next;
    }
    return n;
}

// insert terurut berdasarkan (season, nomor). Aturan yang dicek ada di bawah.
bool insertChild(adrAnime P, adrEpisode C) {
    if (P == NULL || C == NULL) {
        return false;
    }
    if (C->info.season < 1 || C->info.season > P->info.jumlahSeason) {
        pesanGalat("Season harus antara 1 dan " + angka(P->info.jumlahSeason) + ".");
        delete C;
        return false;
    }
    if (C->info.nomor < 1) {
        pesanGalat("Nomor episode minimal 1.");
        delete C;
        return false;
    }
    if (C->info.judul == "") {
        pesanGalat("Judul episode tidak boleh kosong.");
        delete C;
        return false;
    }
    if (C->info.rating < 0 || C->info.rating > 10) {
        pesanGalat("Rating harus antara 0 dan 10.");
        delete C;
        return false;
    }
    if (findChild(P, C->info.season, C->info.nomor) != NULL) {
        pesanGalat("Season " + angka(C->info.season) + " episode " + angka(C->info.nomor) + " sudah ada.");
        delete C;
        return false;
    }
    if (P->info.jumlahEpisode > 0 && hitungEpisode(P) >= P->info.jumlahEpisode) {
        pesanGalat("Jumlah episode sudah penuh (" + angka(P->info.jumlahEpisode) + " episode).");
        delete C;
        return false;
    }
    if (!C->info.ditonton) {
        C->info.rating = 0;         // episode yang belum ditonton belum bisa dinilai
    }

    // cari posisi: Q = episode pertama yang urutannya sesudah episode baru
    adrEpisode Q = P->child.first;
    while (Q != NULL && (Q->info.season < C->info.season ||
           (Q->info.season == C->info.season && Q->info.nomor < C->info.nomor))) {
        Q = Q->next;
    }

    if (P->child.first == NULL) {                 // list kosong
        P->child.first = C;
        P->child.last = C;
    } else if (Q == NULL) {                       // sisip di akhir
        C->prev = P->child.last;
        P->child.last->next = C;
        P->child.last = C;
    } else if (Q->prev == NULL) {                 // sisip di awal
        C->next = Q;
        Q->prev = C;
        P->child.first = C;
    } else {                                      // sisip di tengah, sebelum Q
        C->next = Q;
        C->prev = Q->prev;
        Q->prev->next = C;
        Q->prev = C;
    }

    syncStatus(P);
    return true;
}

// menghapus satu episode dari anime P, lalu status My List disesuaikan lagi
bool deleteChild(adrAnime P, adrEpisode C) {
    if (P == NULL || C == NULL || P->child.first == NULL) {
        return false;
    }
    if (C->prev == NULL) {          // C episode pertama (atau satu-satunya)
        P->child.first = C->next;
    } else {
        C->prev->next = C->next;
    }
    if (C->next == NULL) {          // C episode terakhir (atau satu-satunya)
        P->child.last = C->prev;
    } else {
        C->next->prev = C->prev;
    }
    delete C;
    syncStatus(P);
    return true;
}

// menandai episode sudah ditonton beserta ratingnya, lalu status My List disesuaikan otomatis
void setTonton(adrAnime P, adrEpisode C, int rating) {
    C->info.ditonton = true;
    C->info.rating = rating;
    syncStatus(P);
}

// ======================= BAGIAN D : CHILD REVIEW =======================

adrReview createReview(InfoReview x) {
    adrReview R = new ElmReview;
    R->info = x;
    R->next = NULL;
    return R;
}

adrReview findReview(adrAnime P, string username) {
    adrReview R = P->review.first;
    while (R != NULL && kecil(R->info.username) != kecil(username)) {
        R = R->next;
    }
    return R;
}

// insert last. Satu username hanya boleh punya satu review per anime, skor 1 - 10.
bool insertReview(adrAnime P, adrReview R) {
    if (P == NULL || R == NULL) {
        return false;
    }
    if (R->info.username == "") {
        pesanGalat("Username tidak boleh kosong.");
        delete R;
        return false;
    }
    if (R->info.skor < 1 || R->info.skor > 10) {
        pesanGalat("Skor review harus antara 1 dan 10.");
        delete R;
        return false;
    }
    if (findReview(P, R->info.username) != NULL) {
        pesanGalat("Username \"" + R->info.username + "\" sudah menulis review untuk anime ini.");
        delete R;
        return false;
    }

    if (P->review.first == NULL) {
        P->review.first = R;
    } else {
        adrReview Q = P->review.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    return true;
}

bool deleteReview(adrAnime P, adrReview R) {
    if (P == NULL || R == NULL || P->review.first == NULL) {
        return false;
    }
    if (P->review.first == R) {
        P->review.first = R->next;
    } else {
        adrReview prec = P->review.first;
        while (prec != NULL && prec->next != R) {
            prec = prec->next;
        }
        if (prec == NULL) {
            return false;
        }
        prec->next = R->next;
    }
    delete R;
    return true;
}

int hitungReview(adrAnime P) {
    int n = 0;
    adrReview R = P->review.first;
    while (R != NULL) {
        n++;
        R = R->next;
    }
    return n;
}

// ======================= BAGIAN E : STATUS, SCORE, RANKING =======================

// true bila jumlah episode resmi diketahui, semuanya sudah tercatat dan sudah ditonton
bool isLengkap(adrAnime P) {
    int total = P->info.jumlahEpisode;
    return total > 0 && hitungEpisode(P) == total && hitungDitonton(P) == total;
}

// status My List selalu mengikuti episode yang ditonton (dipanggil setelah episode berubah):
// belum ada yang ditonton = Belum ditonton, semua sudah ditonton = Sudah ditonton, selain itu Sedang ditonton
void syncStatus(adrAnime P) {
    if (hitungDitonton(P) == 0) {
        P->info.statusList = "Belum ditonton";
    } else if (isLengkap(P)) {
        P->info.statusList = "Sudah ditonton";
    } else {
        P->info.statusList = "Sedang ditonton";
    }
}

// score = rata-rata skor semua review; 0 bila belum ada review
double skorReview(adrAnime P) {
    int n = hitungReview(P);
    if (n == 0) {
        return 0;
    }
    int total = 0;
    adrReview R = P->review.first;
    while (R != NULL) {
        total = total + R->info.skor;
        R = R->next;
    }
    return (double)total / n;
}

// ranked = 1 + jumlah anime yang score-nya lebih tinggi; 0 bila anime belum punya review
int peringkat(ListAnime L, adrAnime P) {
    if (hitungReview(P) == 0) {
        return 0;
    }
    double s = skorReview(P);
    int r = 1;
    adrAnime Q = L.first;
    while (Q != NULL) {
        if (hitungReview(Q) > 0 && skorReview(Q) > s) {
            r++;
        }
        Q = Q->next;
    }
    return r;
}

int hitungStatus(ListAnime L, string status) {
    int n = 0;
    adrAnime P = L.first;
    while (P != NULL) {
        if (P->info.statusList == status) {
            n++;
        }
        P = P->next;
    }
    return n;
}

int hitungFavorit(ListAnime L) {
    int n = 0;
    adrAnime P = L.first;
    while (P != NULL) {
        if (P->info.favorit) {
            n++;
        }
        P = P->next;
    }
    return n;
}

// ======================= BAGIAN F : TAMPILAN =======================

string epsTeks(adrAnime P) {
    if (P->info.jumlahEpisode == 0) {
        return "?";
    }
    return angka(P->info.jumlahEpisode);
}

string scoreTabel(adrAnime P) {
    if (hitungReview(P) == 0) {
        return "-";
    }
    return skorTeks(skorReview(P));
}

void cetakHeaderAnime(bool denganUrutan) {
    cout << kanan("No", 3) << "  ";
    if (denganUrutan) {
        cout << kanan("No Anime", 8) << "  ";
    }
    cout << "F" << "  " << kiri("Judul", 24) << "  " << kiri("Tipe", 7) << "  "
         << kiri("Thn", 4) << "  " << kanan("Eps", 4) << "  " << kanan("Score", 5) << "  " << "Status" << endl;
    garis('-');
}


void cetakBarisAnime(adrAnime P, int noAnime, int urutan) {
    string fav = " ";
    if (P->info.favorit) {
        fav = "*";
    }
    if (urutan == 0) {
        cout << kanan(angka(noAnime), 3) << "  ";
    } else {
        cout << kanan(angka(urutan), 3) << "  " << kanan(angka(noAnime), 8) << "  ";
    }
    cout << fav << "  " << kiri(P->info.judul, 24) << "  "
         << kiri(P->info.tipe, 7) << "  " << kiri(angka(P->info.tahun), 4) << "  "
         << kanan(epsTeks(P), 4) << "  " << kanan(scoreTabel(P), 5) << "  " << P->info.statusList << endl;
}

// menampilkan seluruh parent dalam bentuk tabel
void printParent(ListAnime L) {
    judulLayar("DAFTAR ANIME");
    if (isEmpty(L)) {
        pesanInfo("Data anime masih kosong.");
        return;
    }
    cetakHeaderAnime(false);
    int no = 1;
    adrAnime P = L.first;
    while (P != NULL) {
        cetakBarisAnime(P, no, 0);
        P = P->next;
        no++;
    }
    garis('-');
    cout << "  Total " << hitungParent(L) << " anime.   * = favorit" << endl;
}

// apakah anime P cocok dengan filter (lihat penjelasan mode di printFilter)
bool cocok(adrAnime P, int mode, string kata) {
    if (mode == 1) {
        return mengandung(P->info.judul, kata) || mengandung(P->info.judulAlt, kata);
    }
    if (mode == 2) {
        return mengandung(P->info.genre, kata);
    }
    if (mode == 3) {
        return P->info.statusList == kata;
    }
    if (mode == 4) {
        return P->info.favorit;
    }
    return false;
}

// menampilkan anime yang cocok. mode: 1 judul, 2 genre, 3 status My List, 4 favorit.
// mengembalikan jumlah anime yang ditemukan. "No" = urutan hasil, "No Anime" = nomor di daftar utama.
int printFilter(ListAnime L, int mode, string kata) {
    int ketemu = 0;
    int no = 1;
    adrAnime P = L.first;
    while (P != NULL) {
        if (cocok(P, mode, kata)) {
            ketemu++;
            if (ketemu == 1) {
                cetakHeaderAnime(true);
            }
            cetakBarisAnime(P, no, ketemu);   // no = nomor di daftar utama, ketemu = urutan hasil
        }
        P = P->next;
        no++;
    }
    if (ketemu == 0) {
        pesanInfo("Tidak ada anime yang cocok.");
    } else {
        garis('-');
       cout << "  Ditemukan " << ketemu << " anime." << endl;
    }
    return ketemu;
}

// menampilkan episode milik satu anime (diurutkan season lalu nomor)
void printChild(adrAnime P) {
    if (P->child.first == NULL) {
        pesanInfo("Anime ini belum punya episode.");
        return;
    }
    cout << kanan("Ssn", 3) << "  " << kanan("Eps", 3) << "  " << kiri("Judul", 38) << "  "
         << kanan("Rating", 6) << "  " << "Status" << endl;
    garis('-');
    adrEpisode C = P->child.first;
    while (C != NULL) {
        string rating = "-";
        if (C->info.rating > 0) {
            rating = angka(C->info.rating);
        }
        string status = "Belum ditonton";
        if (C->info.ditonton) {
            status = "Sudah ditonton";
        }
        cout << kanan(angka(C->info.season), 3) << "  " << kanan(angka(C->info.nomor), 3) << "  "
             << kiri(C->info.judul, 38) << "  " << kanan(rating, 6) << "  " << status << endl;
        C = C->next;
    }
    garis('-');
    cout << "  Tercatat " << hitungEpisode(P) << " dari " << epsTeks(P) << " episode, "
         << hitungDitonton(P) << " sudah ditonton." << endl;
}

// nomor episode terbesar yang tercatat pada season tertentu; 0 bila season itu belum punya episode
int nomorTerakhir(adrAnime P, int season) {
    int terbesar = 0;
    adrEpisode C = P->child.first;
    while (C != NULL) {
        if (C->info.season == season && C->info.nomor > terbesar) {
            terbesar = C->info.nomor;
        }
        C = C->next;
    }
    return terbesar;
}

// halaman detail satu episode hasil pencarian
void printDetailEpisode(adrAnime P, adrEpisode C) {
    judulLayar("DETAIL EPISODE : " + P->info.judul);
    cetakInfo("Season", angka(C->info.season));
    cetakInfo("Nomor episode", angka(C->info.nomor));
    cetakInfo("Judul episode", C->info.judul);
    if (C->info.ditonton) {
        cetakInfo("Status", "Sudah ditonton");
    } else {
        cetakInfo("Status", "Belum ditonton");
    }
    if (C->info.rating > 0) {
        cetakInfo("Rating", angka(C->info.rating) + "/10");
    } else {
        cetakInfo("Rating", "-");
    }
}

// menampilkan seluruh struktur: setiap anime beserta episodenya
void printAll(ListAnime L) {
    judulLayar("SELURUH DATA (ANIME + EPISODE)");
    if (isEmpty(L)) {
        pesanInfo("Data anime masih kosong.");
        return;
    }
    int no = 1;
    adrAnime P = L.first;
    while (P != NULL) {
        cout << no << ". " << P->info.judul << "  [" << P->info.tipe << ", " << P->info.tahun
             << ", " << epsTeks(P) << " eps]" << endl;
        if (P->child.first == NULL) {
            cout << "     (belum ada episode)" << endl;
        } else {
            adrEpisode C = P->child.first;
            while (C != NULL) {
                string rating = "-";
                if (C->info.rating > 0) {
                    rating = "rating " + kanan(angka(C->info.rating), 2);
                }
                string status = "belum ditonton";
                if (C->info.ditonton) {
                    status = "sudah ditonton";
                }
                cout << "     S" << C->info.season << " Ep" << kanan(angka(C->info.nomor), 3) << "  "
                     << kiri(C->info.judul, 32) << "  " << kiri(rating, 9) << "  " << status << endl;
                C = C->next;
            }
        }
        cout << endl;
        P = P->next;
        no++;
    }
}

string barProgres(int ton, int total) {
    string bar = "[";
    int isi = 0;
    if (total > 0) {
        isi = ton * 20 / total;
    }
    for (int i = 0; i < 20; i++) {
        if (i < isi) {
            bar = bar + "#";
        } else {
            bar = bar + ".";
        }
    }
    return bar + "]";
}

// halaman detail satu anime (informasi, score, ranked, status, progress, sinopsis)
void printDetailAnime(ListAnime L, adrAnime P) {
    judulLayar(P->info.judul);
    cetakInfo("Judul alternatif", P->info.judulAlt);
    cetakInfo("Tipe", P->info.tipe);
    cetakInfo("Episode / Season", epsTeks(P) + " episode / " + angka(P->info.jumlahSeason) + " season");
    cetakInfo("Status tayang", P->info.statusTayang);
    cetakInfo("Tahun tayang", angka(P->info.tahun));
    cetakInfo("Producer", P->info.producer);
    cetakInfo("Studio", P->info.studio);
    cetakInfo("Genre", P->info.genre);
    cetakInfo("Durasi", angka(P->info.durasi) + " menit per episode");
    cetakInfo("Rating usia", P->info.ratingUsia);
    garis('-');

    int jumlah = hitungReview(P);
    if (jumlah == 0) {
        cetakInfo("Score / Ranked", "belum ada review");
    } else {
        cetakInfo("Score / Ranked", skorTeks(skorReview(P)) + " dari " + angka(jumlah) +
                  " review / peringkat #" + angka(peringkat(L, P)));
    }
    string fav = "Tidak";
    if (P->info.favorit) {
        fav = "Ya";
    }
    cetakInfo("Status My List", P->info.statusList);
    cetakInfo("Favorit", fav);

    int ton = hitungDitonton(P);
    if (P->info.jumlahEpisode > 0) {
        int persen = ton * 100 / P->info.jumlahEpisode;
        cetakInfo("Progress", barProgres(ton, P->info.jumlahEpisode) + " " + angka(ton) + "/" +
                  angka(P->info.jumlahEpisode) + " (" + angka(persen) + "%)");
    } else {
        cetakInfo("Progress", "total episode belum diketahui, " + angka(ton) + " ditonton");
    }
    garis('-');
    cetakInfo("Sinopsis", P->info.sinopsis);
}

void printReview(adrAnime P) {
    if (P->review.first == NULL) {
        pesanInfo("Belum ada review.");
        return;
    }
    cout << "  Score " << skorTeks(skorReview(P)) << " dari " << hitungReview(P) << " review" << endl;
    garis('-');
    adrReview R = P->review.first;
    while (R != NULL) {
        string awal = kiri(R->info.username, 14) + kanan(angka(R->info.skor), 2) + "/10  ";
        cetakParagraf(awal, R->info.komentar, 54);
        R = R->next;
    }
}

// ranking anime berdasarkan score review (anime tanpa review tidak ikut).
// Cara: untuk r = 1, 2, 3, ... cetak anime yang peringkatnya sama dengan r.
void printRanking(ListAnime L) {
    judulLayar("RANKING ANIME (BERDASARKAN SCORE REVIEW)");
    cout << kanan("Rank", 4) << "  " << kiri("Judul", 28) << "  " << kanan("Score", 5) << "  "
         << kanan("Review", 6) << "  " << kiri("Tipe", 7) << "  " << "Tahun" << endl;
    garis('-');
    int tampil = 0;
    int n = hitungParent(L);
    for (int r = 1; r <= n; r++) {
        adrAnime P = L.first;
        while (P != NULL) {
            if (peringkat(L, P) == r) {
                cout << kanan(angka(r), 4) << "  " << kiri(P->info.judul, 28) << "  "
                     << kanan(skorTeks(skorReview(P)), 5) << "  " << kanan(angka(hitungReview(P)), 6) << "  "
                     << kiri(P->info.tipe, 7) << "  " << P->info.tahun << endl;
                tampil++;
            }
            P = P->next;
        }
    }
    garis('-');
    if (tampil == 0) {
        pesanInfo("Belum ada anime yang memiliki review.");
    } else {
        cout << "  " << tampil << " anime masuk ranking." << endl;
    }
}

// ringkasan jumlah anime pada tiap status My List
void printRingkasan(ListAnime L) {
    cout << "  Total anime     : " << hitungParent(L) << endl;
    cout << "  Belum ditonton  : " << hitungStatus(L, "Belum ditonton") << endl;
    cout << "  Sedang ditonton : " << hitungStatus(L, "Sedang ditonton") << endl;
    cout << "  Sudah ditonton  : " << hitungStatus(L, "Sudah ditonton") << endl;
    cout << "  Favorit         : " << hitungFavorit(L) << endl;
}

// ======================= BAGIAN G : DATA CONTOH =======================

// membuat anime baru lewat createParent + insertParent; mengembalikan NULL bila ditolak
adrAnime tambahAnime(ListAnime &L, string judul, string alt, string tipe, int eps, string tayang, int tahun,
                     string producer, string studio, string genre, int durasi, string usia, string sinopsis) {
    InfoAnime x;
    x.judul = judul;
    x.judulAlt = alt;
    x.tipe = tipe;
    x.jumlahEpisode = eps;
    x.jumlahSeason = 1;
    x.statusTayang = tayang;
    x.tahun = tahun;
    x.producer = producer;
    x.studio = studio;
    x.genre = genre;
    x.durasi = durasi;
    x.ratingUsia = usia;
    x.sinopsis = sinopsis;
    x.statusList = "Belum ditonton";
    x.favorit = false;

    adrAnime P = createParent(x);
    if (insertParent(L, P)) {
        return P;
    }
    return NULL;
}

// membuat episode lewat createChild + insertChild (otomatis terurut)
void tambahEpisode(adrAnime P, int nomor, string judul, int rating, bool ditonton) {
    InfoEpisode x;
    x.season = 1;
    x.nomor = nomor;
    x.judul = judul;
    x.rating = rating;
    x.ditonton = ditonton;
    insertChild(P, createChild(x));
}

// membuat review lewat createReview + insertReview
void tambahReview(adrAnime P, string user, int skor, string komentar) {
    InfoReview x;
    x.username = user;
    x.skor = skor;
    x.komentar = komentar;
    insertReview(P, createReview(x));
}

// mengisi list dengan 19 anime contoh (jumlah episode = episode yang tercatat);
// status My List terisi sendiri dari episode yang ditonton, setiap genre terwakili minimal satu anime
void isiDataContoh(ListAnime &L) {
    adrAnime P;


    P = tambahAnime(L, "Attack on Titan", "Shingeki no Kyojin", "TV", 5, "Finished", 2013,
                    "Kodansha, Pony Canyon", "Wit Studio", "Action, Drama, Fantasy", 24, "R-17+",
                    "Umat manusia hidup di balik tembok raksasa untuk bertahan dari para Titan. Eren bersumpah memusnahkan mereka setelah tembok kota kelahirannya jebol.");
    tambahEpisode(P, 1, "To You, in 2000 Years", 9, true);
    tambahEpisode(P, 2, "That Day", 9, true);
    tambahEpisode(P, 3, "A Dim Light Amid Despair", 8, true);
    tambahEpisode(P, 4, "The Night of the Closing Ceremony", 0, false);
    tambahEpisode(P, 5, "First Battle", 0, false);
    tambahReview(P, "rina", 10, "Alur dan plot twist-nya luar biasa.");
    tambahReview(P, "dimas", 9, "Animasi dan musiknya keren.");
    tambahReview(P, "saya", 10, "Favorit saya.");
    P->info.favorit = true;

    P = tambahAnime(L, "Solo Leveling", "Ore dake Level Up na Ken", "TV", 5, "Finished", 2024,
                    "Aniplex, Kadokawa", "A-1 Pictures", "Action, Adventure, Fantasy", 24, "R-17+",
                    "Sung Jinwoo, pemburu paling lemah, selamat dari dungeon mematikan lalu mendapat kemampuan untuk terus naik level.");
    tambahEpisode(P, 1, "I'm Used to It", 9, true);
    tambahEpisode(P, 2, "If I Don't Get Stronger", 9, true);
    tambahEpisode(P, 3, "It's Like a Game", 0, false);
    tambahEpisode(P, 4, "I've Gotta Get Stronger", 0, false);
    tambahEpisode(P, 5, "A Pretty Good Deal", 0, false);
    tambahReview(P, "rina", 9, "Pertarungannya seru.");
    tambahReview(P, "budi", 8, "Animasi bagus, cerita cepat.");
    P->info.favorit = true;

    P = tambahAnime(L, "Death Note", "-", "TV", 5, "Finished", 2006,
                    "VAP, Nippon TV", "Madhouse", "Mystery, Psychological, Supernatural", 23, "R-17+",
                    "Light Yagami menemukan buku yang bisa membunuh siapa pun yang namanya tertulis di dalamnya, lalu mulai menghakimi para penjahat.");
    tambahEpisode(P, 1, "Rebirth", 10, true);
    tambahEpisode(P, 2, "Confrontation", 9, true);
    tambahEpisode(P, 3, "Dealings", 9, true);
    tambahEpisode(P, 4, "Pursuit", 8, true);
    tambahEpisode(P, 5, "Tactics", 9, true);
    tambahReview(P, "rina", 10, "Adu strategi terbaik.");
    tambahReview(P, "dimas", 9, "Tegang dari awal sampai akhir.");
    tambahReview(P, "saya", 9, "Layak ditonton ulang.");
    P->info.favorit = true;

    P = tambahAnime(L, "Naruto", "-", "TV", 5, "Finished", 2002,
                    "TV Tokyo, Aniplex", "Pierrot", "Action, Adventure", 23, "PG-13",
                    "Naruto Uzumaki, ninja muda yang dijauhi desanya, bermimpi menjadi Hokage dan diakui semua orang.");
    tambahEpisode(P, 1, "Enter: Naruto Uzumaki!", 0, false);
    tambahEpisode(P, 2, "My Name is Konohamaru!", 0, false);
    tambahEpisode(P, 3, "Sasuke and Sakura: Friends or Foes?", 0, false);
    tambahEpisode(P, 4, "Pass or Fail: Survival Test", 0, false);
    tambahEpisode(P, 5, "You Failed! Kakashi's Final Decision", 0, false);
    tambahReview(P, "budi", 8, "Nostalgia masa kecil.");

    P = tambahAnime(L, "Fullmetal Alchemist: Brotherhood", "Hagane no Renkinjutsushi", "TV", 4, "Finished", 2009,
                    "Aniplex, Square Enix", "Bones", "Action, Adventure, Drama, Fantasy", 24, "R-17+",
                    "Edward dan Alphonse Elric mencari Batu Bijak untuk memulihkan tubuh mereka setelah percobaan alkimia terlarang.");
    tambahEpisode(P, 1, "Fullmetal Alchemist", 9, true);
    tambahEpisode(P, 2, "The First Day", 9, true);
    tambahEpisode(P, 3, "City of Heresy", 9, true);
    tambahEpisode(P, 4, "An Alchemist's Anguish", 10, true);
    tambahReview(P, "rina", 10, "Salah satu anime terbaik.");
    tambahReview(P, "dimas", 10, "Ceritanya padat dan menyentuh.");
    P->info.favorit = true;

    P = tambahAnime(L, "Frieren: Beyond Journey's End", "Sousou no Frieren", "TV", 4, "Finished", 2023,
                    "Aniplex, Shogakukan", "Madhouse", "Adventure, Drama, Fantasy", 24, "PG-13",
                    "Penyihir elf Frieren menyadari betapa singkatnya hidup manusia setelah sang pahlawan wafat, lalu memulai perjalanan baru.");
    tambahEpisode(P, 1, "The Journey's End", 10, true);
    tambahEpisode(P, 2, "It Didn't Have to Be Magic...", 0, false);
    tambahEpisode(P, 3, "Killing Magic", 0, false);
    tambahEpisode(P, 4, "The Land Where Souls Rest", 0, false);
    tambahReview(P, "rina", 10, "Tenang dan sangat indah.");
    tambahReview(P, "saya", 9, "Pelan tapi berkesan.");

    P = tambahAnime(L, "Kimi no Na wa.", "Your Name.", "Movie", 1, "Finished", 2016,
                    "Toho, CoMix Wave Films", "CoMix Wave Films", "Drama, Romance, Supernatural", 106, "PG-13",
                    "Mitsuha dan Taki saling bertukar tubuh secara misterius dan mulai mencari satu sama lain.");
    tambahEpisode(P, 1, "Kimi no Na wa.", 10, true);
    tambahReview(P, "rina", 10, "Visual dan musiknya memukau.");
    tambahReview(P, "dimas", 9, "Bikin terharu.");
    P->info.favorit = true;

    P = tambahAnime(L, "Your Lie in April", "Shigatsu wa Kimi no Uso", "TV", 3, "Finished", 2014,
                    "Aniplex, Fuji TV", "A-1 Pictures", "Drama, Music, Romance", 22, "PG-13",
                    "Pianis muda Kousei kehilangan kemampuan mendengar suara pianonya sampai bertemu pemain biola Kaori.");
    tambahEpisode(P, 1, "Monotone/Colorful", 0, false);
    tambahEpisode(P, 2, "Friend A", 0, false);
    tambahEpisode(P, 3, "Metronome Sickness", 0, false);
    tambahReview(P, "saya", 9, "Ceritanya menyentuh.");
    P->info.favorit = true;

    P = tambahAnime(L, "Haikyuu!!", "-", "TV", 3, "Finished", 2014,
                    "Shueisha, Production I.G", "Production I.G", "Comedy, Drama, Sports", 24, "PG-13",
                    "Hinata yang bertubuh pendek bermimpi menjadi pemain voli terbaik dan bergabung dengan SMA Karasuno.");
    tambahEpisode(P, 1, "The End and the Beginning", 9, true);
    tambahEpisode(P, 2, "The Tiny Giant", 9, true);
    tambahEpisode(P, 3, "The Strongest Ally", 10, true);
    tambahReview(P, "dimas", 9, "Semangatnya menular.");
    tambahReview(P, "budi", 9, "Pertandingannya seru.");

    P = tambahAnime(L, "Tokyo Ghoul", "-", "TV", 3, "Finished", 2014,
                    "Shueisha, Marvelous", "Pierrot", "Action, Horror, Psychological, Supernatural", 24, "R+",
                    "Kaneki Ken berubah menjadi setengah ghoul setelah suatu kejadian dan harus hidup di antara dua dunia.");
    tambahEpisode(P, 1, "Tragedy", 8, true);
    tambahEpisode(P, 2, "Incubation", 0, false);
    tambahEpisode(P, 3, "Introduction", 0, false);
    tambahReview(P, "budi", 7, "Suasananya gelap dan menegangkan.");

    P = tambahAnime(L, "Steins;Gate", "-", "TV", 3, "Finished", 2011,
                    "Kadokawa, Nitroplus", "White Fox", "Psychological, Sci-Fi", 24, "PG-13",
                    "Okabe Rintarou tanpa sengaja menemukan cara mengirim pesan ke masa lalu dan mengubah jalannya sejarah.");
    tambahEpisode(P, 1, "Turning Point", 9, true);
    tambahEpisode(P, 2, "Time Travel", 0, false);
    tambahEpisode(P, 3, "Divergence", 0, false);
    tambahReview(P, "rina", 10, "Plot time travel terbaik.");
    tambahReview(P, "dimas", 9, "Makin seru di tengah.");

    P = tambahAnime(L, "Cowboy Bebop", "-", "TV", 3, "Finished", 1998,
                    "Bandai Visual, Sun
                    ", "Sunrise", "Action, Adventure, Sci-Fi", 24, "R-17+",
                    "Para pemburu hadiah di luar angkasa mengejar buronan sambil menghadapi masa lalu masing-masing.");
    tambahEpisode(P, 1, "Asteroid Blues", 9, true);
    tambahEpisode(P, 2, "Stray Dog Strut", 9, true);
    tambahEpisode(P, 3, "Honky Tonk Women", 0, false);
    tambahReview(P, "saya", 9, "Gayanya unik dan musiknya keren.");

    P = tambahAnime(L, "K-On!", "Keion!", "TV", 3, "Finished", 2009,
                    "Pony Canyon, Kadokawa", "Kyoto Animation", "Comedy, Music, Slice of Life", 24, "PG-13",
                    "Empat siswi SMA menghidupkan kembali klub musik ringan agar sekolah mereka tidak kehilangan klub tersebut.");
    tambahEpisode(P, 1, "Disband the Club!", 0, false);
    tambahEpisode(P, 2, "Instruments!", 0, false);
    tambahEpisode(P, 3, "Drummer!", 0, false);
    tambahReview(P, "dimas", 8, "Santai dan menghibur.");

    P = tambahAnime(L, "Spy x Family", "-", "TV", 3, "Finished", 2022,
                    "Shueisha, TOHO", "Wit Studio, CloverWorks", "Action, Comedy, Slice of Life", 24, "PG-13",
                    "Mata-mata, pembunuh bayaran, dan anak telepatis berpura-pura menjadi keluarga demi misi masing-masing.");
    tambahEpisode(P, 1, "Operation Strix", 9, true);
    tambahEpisode(P, 2, "Secure a Wife", 9, true);
    tambahEpisode(P, 3, "Prepare for the Interview", 10, true);
    tambahReview(P, "rina", 9, "Lucu dan hangat.");
    tambahReview(P, "saya", 10, "Anya menggemaskan.");
    tambahReview(P, "budi", 9, "Seru ditonton bersama keluarga.");
    P->info.favorit = true;

    P = tambahAnime(L, "Another", "-", "TV", 2, "Finished", 2012,
                    "Kadokawa, Aniplex", "P.A. Works", "Horror, Mystery, Supernatural", 24, "R+",
                    "Murid pindahan Koichi menyadari kelasnya dikutuk, dan orang-orang di sekitarnya mulai meninggal satu per satu.");
    tambahEpisode(P, 1, "Rough Sketch", 0, false);
    tambahEpisode(P, 2, "Rise", 0, false);
    tambahReview(P, "budi", 8, "Misteri dan seramnya pas.");

    P = tambahAnime(L, "A Silent Voice", "Koe no Katachi", "Movie", 1, "Finished", 2016,
                    "Kyoto Animation, Pony Canyon", "Kyoto Animation", "Drama, Romance", 130, "PG-13",
                    "Shouya menyesali perundungannya pada Shouko yang tuli dan berusaha menebus kesalahannya.");
    tambahEpisode(P, 1, "Koe no Katachi", 0, false);
    tambahReview(P, "rina", 9, "Emosional dan indah.");

    P = tambahAnime(L, "Bocchi the Rock!", "-", "TV", 3, "Finished", 2022,
                    "Aniplex, Houbunsha", "CloverWorks", "Comedy, Music, Slice of Life", 24, "PG-13",
                    "Hitori Gotoh yang pemalu bermimpi tampil di band dan mulai berubah setelah bergabung dengan Kessoku Band.");
    tambahEpisode(P, 1, "Lonely Rolling Bocchi", 9, true);
    tambahEpisode(P, 2, "Wandering Bocchi", 0, false);
    tambahEpisode(P, 3, "Bocchi Rock", 0, false);
    tambahReview(P, "saya", 9, "Lucu dan musiknya enak.");
    tambahReview(P, "dimas", 8, "Santai.");

    P = tambahAnime(L, "Violet Evergarden", "-", "TV", 2, "Finished", 2018,
                    "Kyoto Animation, Pony Canyon", "Kyoto Animation", "Drama, Fantasy, Slice of Life", 24, "PG-13",
                    "Mantan prajurit Violet menjadi penulis surat dan belajar memahami arti kata cinta.");
    tambahEpisode(P, 1, "I Love You and Auto Memory Dolls", 0, false);
    tambahEpisode(P, 2, "Auto Memory Doll", 0, false);
    tambahReview(P, "rina", 9, "Gambarnya sangat indah.");

    P = tambahAnime(L, "Doraemon", "-", "TV", 2, "Finished", 1979,
                    "Shogakukan", "Shin-Ei Animation", "Comedy, Other", 10, "G",
                    "Robot kucing dari masa depan membantu Nobita dengan alat-alat ajaibnya.");
    tambahEpisode(P, 1, "Nobita dan Doraemon", 0, false);
    tambahEpisode(P, 2, "Kantong Ajaib", 0, false);
    tambahReview(P, "budi", 8, "Tontonan masa kecil.");
}
