#include "anime.h"
#include <sstream>

// ===== Fungsi bantu input =====
// Semua input pakai getline supaya tidak ada masalah "enter nyangkut"
string bacaString(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    return s;
}

int bacaInt(string pesan) {
    string s;
    int x;
    while (true) {
        cout << pesan;
        getline(cin, s);
        stringstream ss(s);
        if (ss >> x) {
            return x;
        }
        cout << "Input harus berupa angka." << endl;
    }
}

float bacaFloat(string pesan) {
    string s;
    float x;
    while (true) {
        cout << pesan;
        getline(cin, s);
        stringstream ss(s);
        if (ss >> x) {
            return x;
        }
        cout << "Input harus berupa angka." << endl;
    }
}

// ===== Data contoh (3 parent, 6 child) =====
void isiDataContoh(ListAnime &L) {
    insertParent(L, createParent({"Naruto", "Action", 220}));
    insertParent(L, createParent({"Attack on Titan", "Drama", 87}));
    insertParent(L, createParent({"Frieren", "Fantasy", 28}));

    insertChild(L, "Naruto", createChild({1, "Enter Naruto Uzumaki", 8.5, true}));
    insertChild(L, "Naruto", createChild({2, "My Name is Konohamaru", 8.0, true}));
    insertChild(L, "Naruto", createChild({3, "Sasuke and Sakura", 8.2, false}));
    insertChild(L, "Attack on Titan", createChild({1, "To You, in 2000 Years", 9.0, true}));
    insertChild(L, "Attack on Titan", createChild({2, "That Day", 8.8, false}));
    insertChild(L, "Frieren", createChild({1, "The Journey's End", 9.1, false}));
}

void tampilMenu() {
    cout << "\n=========== ANIME EPISODE TRACKER ===========" << endl;
    cout << " --- Anime (Parent) ---" << endl;
    cout << " 1. Tambah anime" << endl;
    cout << " 2. Cari anime" << endl;
    cout << " 3. Hapus anime" << endl;
    cout << " 4. Tampilkan daftar anime" << endl;
    cout << " --- Episode (Child) ---" << endl;
    cout << " 5. Tambah episode ke anime" << endl;
    cout << " 6. Cari episode" << endl;
    cout << " 7. Hapus episode dari anime" << endl;
    cout << " 8. Tampilkan episode suatu anime" << endl;
    cout << " --- Gabungan & Fitur Tambahan ---" << endl;
    cout << " 9. Tampilkan SEMUA data (anime + episode)" << endl;
    cout << "10. Hitung episode tercatat pada anime" << endl;
    cout << "11. Tandai episode sudah ditonton" << endl;
    cout << "12. Lihat progress menonton" << endl;
    cout << "13. Isi data contoh" << endl;
    cout << " 0. Keluar" << endl;
    cout << "=============================================" << endl;
}

int main() {
    ListAnime L;
    createListAnime(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu();
        pilihan = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilihan == 1) {
            InfoAnime x;
            x.judul = bacaString("Judul anime   : ");
            x.genre = bacaString("Genre         : ");
            x.jumlahEpisode = bacaInt("Total episode : ");
            insertParent(L, createParent(x));

        } else if (pilihan == 2) {
            string judul = bacaString("Judul anime yang dicari: ");
            AdrAnime P = findParent(L, judul);
            if (P == NULL) {
                cout << "Anime \"" << judul << "\" tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan -> " << P->info.judul
                     << " | Genre: " << P->info.genre
                     << " | Total episode: " << P->info.jumlahEpisode << endl;
            }

        } else if (pilihan == 3) {
            string judul = bacaString("Judul anime yang dihapus: ");
            deleteParent(L, judul);

        } else if (pilihan == 4) {
            printParent(L);

        } else if (pilihan == 5) {
            string judul = bacaString("Tambah episode ke anime (judul): ");
            InfoEpisode e;
            e.nomor = bacaInt("Nomor episode  : ");
            e.judul = bacaString("Judul episode  : ");
            e.rating = bacaFloat("Rating         : ");
            e.sudahDitonton = (bacaInt("Sudah ditonton? (1 = ya, 0 = belum): ") == 1);
            insertChild(L, judul, createChild(e));

        } else if (pilihan == 6) {
            string judul = bacaString("Judul anime   : ");
            int nomor = bacaInt("Nomor episode : ");
            AdrEpisode C = findChild(L, judul, nomor);
            if (C == NULL) {
                cout << "Episode " << nomor << " pada \"" << judul
                     << "\" tidak ditemukan (atau anime tidak ada)." << endl;
            } else {
                cout << "Ditemukan -> Ep " << C->info.nomor
                     << " | " << C->info.judul
                     << " | Rating: " << C->info.rating
                     << " | " << (C->info.sudahDitonton ? "Sudah ditonton" : "Belum ditonton")
                     << endl;
            }

        } else if (pilihan == 7) {
            string judul = bacaString("Judul anime   : ");
            int nomor = bacaInt("Nomor episode yang dihapus: ");
            deleteChild(L, judul, nomor);

        } else if (pilihan == 8) {
            string judul = bacaString("Judul anime: ");
            printChild(L, judul);

        } else if (pilihan == 9) {
            printAll(L);

        } else if (pilihan == 10) {
            string judul = bacaString("Judul anime: ");
            int n = countChild(L, judul);
            if (n == -1) {
                cout << "Anime \"" << judul << "\" tidak ditemukan." << endl;
            } else {
                cout << "Jumlah episode tercatat pada \"" << judul << "\": " << n << endl;
            }

        } else if (pilihan == 11) {
            string judul = bacaString("Judul anime   : ");
            int nomor = bacaInt("Nomor episode : ");
            tandaiDitonton(L, judul, nomor);

        } else if (pilihan == 12) {
            string judul = bacaString("Judul anime: ");
            printProgress(L, judul);

        } else if (pilihan == 13) {
            isiDataContoh(L);

        } else if (pilihan == 0) {
            cout << "Terima kasih, program selesai." << endl;

        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
    return 0;
}