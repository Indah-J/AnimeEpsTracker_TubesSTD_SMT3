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

#endif