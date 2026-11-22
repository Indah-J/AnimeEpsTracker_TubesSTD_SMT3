#ifndef ANIME_H
#define ANIME_H

#include <iostream>
#include <string>
using namespace std;

// ===== CHILD: Episode =====
struct InfoEpisode {
    int nomor;
    string judul;
    float rating;
    bool sudahDitonton;
};

typedef struct ElmEpisode* AdrEpisode;

struct ElmEpisode {
    InfoEpisode info;
    AdrEpisode next;
};

struct ListEpisode {
    AdrEpisode first;
};

// ===== PARENT: Anime =====
struct InfoAnime {
    string judul;
    string genre;
    int jumlahEpisode;
};

typedef struct ElmAnime* AdrAnime;

struct ElmAnime {
    InfoAnime info;
    AdrAnime next;
    ListEpisode episode;
};

struct ListAnime {
    AdrAnime first;
};

// ===== PROTOTIPE =====
void createListAnime(ListAnime &L);
void createListEpisode(ListEpisode &LE);
void emptyListEpisode(ListEpisode &LE);

// Parent
AdrAnime createParent(InfoAnime x);
void insertParent(ListAnime &L, AdrAnime P);
void deleteParent(ListAnime &L, string judul);
AdrAnime findParent(ListAnime L, string judul);
void printParent(ListAnime L);

// Child
AdrEpisode createChild(InfoEpisode x);
AdrEpisode findChildInList(ListEpisode LE, int nomor);   // fungsi bantu
void insertChild(ListAnime &L, string judulAnime, AdrEpisode C);
void deleteChild(ListAnime &L, string judulAnime, int nomor);
AdrEpisode findChild(ListAnime L, string judulAnime, int nomor);
void printChild(ListAnime L, string judulAnime);

// Gabungan (wajib)
void printAll(ListAnime L);

// Fitur tambahan
int countChild(ListAnime L, string judulAnime);
void tandaiDitonton(ListAnime &L, string judulAnime, int nomor);
void printProgress(ListAnime L, string judulAnime);
#endif