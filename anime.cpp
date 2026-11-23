#include "anime.h"

void createListAnime(ListAnime &L) {
    L.first = NULL;
}

void createListEpisode(ListEpisode &LE) {
    LE.first = NULL;
}

// Menghapus semua elemen child dalam satu list episode
void emptyListEpisode(ListEpisode &LE) {
    AdrEpisode C = LE.first;
    while (C != NULL) {
        AdrEpisode temp = C;
        C = C->next;
        delete temp;
    }
    LE.first = NULL;

}

// ===== PARENT =====

AdrAnime createParent(InfoAnime x) {
    AdrAnime P = new ElmAnime;
    P->info = x;
    P->next = NULL;
    createListEpisode(P->episode);   // parent baru belum punya child
    return P;
}

AdrAnime findParent(ListAnime L, string judul) {
    AdrAnime P = L.first;
    while (P != NULL && P->info.judul != judul) {
        P = P->next;
    }
    return P;   // NULL kalau tidak ditemukan
}

// Insert last
void insertParent(ListAnime &L, AdrAnime P) {
    if (P->info.jumlahEpisode < 1) {
        cout << "Total episode harus minimal 1. Anime gagal ditambahkan." << endl;
        delete P;
        return;
    }

    // judul harus unik
    if (findParent(L, P->info.judul) != NULL) {
        cout << "Anime \"" << P->info.judul
             << "\" sudah ada. Gagal ditambahkan." << endl;
        delete P;
        return;
    }

    if (L.first == NULL) {
        L.first = P;
    } else {
        AdrAnime Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "Anime \"" << P->info.judul << "\" berhasil ditambahkan." << endl;
}

void deleteParent(ListAnime &L, string judul) {
    if (L.first == NULL) {
        cout << "Data anime kosong. Tidak ada yang dihapus." << endl;
        return;
    }

    AdrAnime P = L.first;
    AdrAnime prec = NULL;
    while (P != NULL && P->info.judul != judul) {
        prec = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Anime \"" << judul << "\" tidak ditemukan." << endl;
        return;
    }

    emptyListEpisode(P->episode);   // hapus semua child dulu

    if (prec == NULL) {             // yang dihapus elemen pertama
        L.first = P->next;
    } else {                        // elemen tengah atau terakhir
        prec->next = P->next;
    }
    delete P;
    cout << "Anime \"" << judul << "\" beserta episodenya berhasil dihapus." << endl;
}

void printParent(ListAnime L) {
    if (L.first == NULL) {
        cout << "Data anime kosong." << endl;
        return;
    }
    AdrAnime P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Total episode: " << P->info.jumlahEpisode << endl;
        P = P->next;
        no++;
    }
}

// ===== CHILD =====

AdrEpisode createChild(InfoEpisode x) {
    AdrEpisode C = new ElmEpisode;
    C->info = x;
    C->next = NULL;
    return C;
}

// Mencari episode berdasarkan nomor di dalam SATU list episode
AdrEpisode findChildInList(ListEpisode LE, int nomor) {
    AdrEpisode C = LE.first;
    while (C != NULL && C->info.nomor != nomor) {
        C = C->next;
    }
    return C;   // NULL kalau tidak ditemukan
}

// Mencari episode pada anime tertentu
AdrEpisode findChild(ListAnime L, string judulAnime, int nomor) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        return NULL;   // anime tidak ada
    }
    return findChildInList(P->episode, nomor);
}

// Insert last pada list episode milik anime tertentu
void insertChild(ListAnime &L, string judulAnime, AdrEpisode C) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        cout << "Anime \"" << judulAnime << "\" tidak ditemukan. Episode gagal ditambahkan." << endl;
        delete C;
        return;
    }

     // nomor episode harus berada di rentang 1 sampai total episode anime
    if (C->info.nomor < 1 || C->info.nomor > P->info.jumlahEpisode) {
        cout << "Nomor episode tidak valid. \"" << judulAnime
             << "\" hanya punya episode 1 sampai " << P->info.jumlahEpisode
             << "." << endl;
        delete C;
        return;
    }

       // rating harus 0 sampai 10
    if (C->info.rating < 0 || C->info.rating > 10) {
        cout << "Rating tidak valid. Isi dengan angka 0 sampai 10." << endl;
        delete C;
        return;
    }

    // nomor episode harus unik di dalam anime ini
    if (findChildInList(P->episode, C->info.nomor) != NULL) {
        cout << "Episode " << C->info.nomor << " sudah ada di \""
             << judulAnime << "\". Gagal ditambahkan." << endl;
        delete C;
        return;
    }

    if (P->episode.first == NULL) {
        P->episode.first = C;
    } else {
        AdrEpisode Q = P->episode.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "Episode " << C->info.nomor << " berhasil ditambahkan ke \""
         << judulAnime << "\"." << endl;
}

void deleteChild(ListAnime &L, string judulAnime, int nomor) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        cout << "Anime \"" << judulAnime << "\" tidak ditemukan." << endl;
        return;
    }
    if (P->episode.first == NULL) {
        cout << "Anime \"" << judulAnime << "\" belum memiliki episode." << endl;
        return;
    }

    AdrEpisode C = P->episode.first;
    AdrEpisode prec = NULL;
    while (C != NULL && C->info.nomor != nomor) {
        prec = C;
        C = C->next;
    }

    if (C == NULL) {
        cout << "Episode " << nomor << " tidak ditemukan di \""
             << judulAnime << "\"." << endl;
        return;
    }

    if (prec == NULL) {                 // episode pertama
        P->episode.first = C->next;
    } else {                            // tengah atau terakhir
        prec->next = C->next;
    }
    delete C;
    cout << "Episode " << nomor << " dari \"" << judulAnime
         << "\" berhasil dihapus." << endl;
}

void printChild(ListAnime L, string judulAnime) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        cout << "Anime \"" << judulAnime << "\" tidak ditemukan." << endl;
        return;
    }
    if (P->episode.first == NULL) {
        cout << "Anime \"" << judulAnime << "\" belum memiliki episode." << endl;
        return;
    }

    cout << "Episode dari \"" << judulAnime << "\":" << endl;
    AdrEpisode C = P->episode.first;
    while (C != NULL) {
        cout << "  Ep " << C->info.nomor
             << " | " << C->info.judul
             << " | Rating: " << C->info.rating
             << " | " << (C->info.sudahDitonton ? "Sudah ditonton" : "Belum ditonton")
             << endl;
        C = C->next;
    }
}

// ===== printAll (WAJIB) =====
void printAll(ListAnime L) {
    if (L.first == NULL) {
        cout << "Data anime kosong." << endl;
        return;
    }

    AdrAnime P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.judul
             << " | Genre: " << P->info.genre
             << " | Total episode: " << P->info.jumlahEpisode << endl;

        if (P->episode.first == NULL) {
            cout << "     (belum ada episode)" << endl;
        } else {
            AdrEpisode C = P->episode.first;
            while (C != NULL) {
                cout << "     - Ep " << C->info.nomor
                     << " | " << C->info.judul
                     << " | Rating: " << C->info.rating
                     << " | " << (C->info.sudahDitonton ? "Sudah ditonton" : "Belum ditonton")
                     << endl;
                C = C->next;
            }
        }
        cout << endl;
        P = P->next;
        no++;
    }
}

// ===== FITUR TAMBAHAN =====

// Menghitung jumlah episode yang sudah diinput pada satu anime
// return -1 kalau anime tidak ditemukan
int countChild(ListAnime L, string judulAnime) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        return -1;
    }
    int jumlah = 0;
    AdrEpisode C = P->episode.first;
    while (C != NULL) {
        jumlah++;
        C = C->next;
    }
    return jumlah;
}

// Mengubah status episode menjadi sudah ditonton
void tandaiDitonton(ListAnime &L, string judulAnime, int nomor) {
    AdrEpisode C = findChild(L, judulAnime, nomor);
    if (C == NULL) {
        cout << "Episode " << nomor << " pada \"" << judulAnime
             << "\" tidak ditemukan." << endl;
        return;
    }
    if (C->info.sudahDitonton) {
        cout << "Episode " << nomor << " sudah berstatus ditonton." << endl;
        return;
    }
    C->info.sudahDitonton = true;
    cout << "Episode " << nomor << " dari \"" << judulAnime
         << "\" ditandai sudah ditonton." << endl;
}

// Menampilkan progress menonton: ditonton / episode yang tercatat
void printProgress(ListAnime L, string judulAnime) {
    AdrAnime P = findParent(L, judulAnime);
    if (P == NULL) {
        cout << "Anime \"" << judulAnime << "\" tidak ditemukan." << endl;
        return;
    }
    int total = 0, ditonton = 0;
    AdrEpisode C = P->episode.first;
    while (C != NULL) {
        total++;
        if (C->info.sudahDitonton) {
            ditonton++;
        }
        C = C->next;
    }
    cout << judulAnime << ": " << ditonton << " dari " << total
         << " episode tercatat sudah ditonton (total resmi: "
         << P->info.jumlahEpisode << ")." << endl;
}