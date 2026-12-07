#ifndef ANIME_TRACKER_H
#define ANIME_TRACKER_H

#include <iostream>
#include <string>
using namespace std;

// ---------------- CHILD 1 : EPISODE (doubly linked list) ----------------
struct InfoEpisode {
    int season;
    int nomor;
    string judul;
    int rating;          // 0 = belum dinilai, 1 - 10
    bool ditonton;
};

typedef struct ElmEpisode *adrEpisode;

struct ElmEpisode {
    InfoEpisode info;
    adrEpisode next;
    adrEpisode prev;
};

struct ListEpisode {
    adrEpisode first;
    adrEpisode last;
};

// ---------------- CHILD 2 : REVIEW (single linked list) ----------------
struct InfoReview {
    string username;
    int skor;            // 1 - 10
    string komentar;
};

typedef struct ElmReview *adrReview;

struct ElmReview {
    InfoReview info;
    adrReview next;
};

struct ListReview {
    adrReview first;
};

// ---------------- PARENT : ANIME (doubly linked list) ----------------
struct InfoAnime {
    string judul;
    string judulAlt;
    string sinopsis;
    string genre;        // contoh: "Action, Drama"
    string tipe;         // TV, Movie, OVA, ONA, Special
    int jumlahEpisode;   // 0 = belum diketahui
    int jumlahSeason;
    string statusTayang; // Finished, Airing, Upcoming
    int tahun;           // tahun tayang pertama
    string producer;
    string studio;
    int durasi;          // menit per episode
    string ratingUsia;   // G, PG, PG-13, R-17+, R+
    string statusList;   // Belum ditonton, Sedang ditonton, Sudah ditonton
    bool favorit;
};

typedef struct ElmAnime *adrAnime;

struct ElmAnime {
    InfoAnime info;
    adrAnime next;
    adrAnime prev;
    ListEpisode child;       // child 1 : episode
    ListReview review;       // child 2 : review
};

struct ListAnime {
    adrAnime first;
    adrAnime last;
};

// ======================= BAGIAN A : FUNGSI BANTU TEKS =======================
string kecil(string s);
bool mengandung(string teks, string kata);
string angka(int n);
string skorTeks(double skor);
string kiri(string s, int lebar);
string kanan(string s, int lebar);
void garis(char c);
void judulLayar(string s);
void cetakParagraf(string awal, string teks, int lebar);
void cetakInfo(string label, string nilai);
void pesanOK(string s);
void pesanGalat(string s);
void pesanInfo(string s);

// ======================= BAGIAN B : OPERASI LIST & PARENT =======================
void createList(ListAnime &L);
bool isEmpty(ListAnime L);
int hitungParent(ListAnime L);
adrAnime createParent(InfoAnime x);
bool insertParent(ListAnime &L, adrAnime P);
bool deleteParent(ListAnime &L, adrAnime P);
adrAnime findParent(ListAnime L, string judul);
adrAnime ambilParent(ListAnime L, int no);
void kosongkanList(ListAnime &L);

// ======================= BAGIAN C : CHILD EPISODE =======================
adrEpisode createChild(InfoEpisode x);
bool insertChild(adrAnime P, adrEpisode C);
adrEpisode findChild(adrAnime P, int season, int nomor);
void setTonton(adrAnime P, adrEpisode C, int rating);
int hitungEpisode(adrAnime P);
int hitungDitonton(adrAnime P);

// ======================= BAGIAN D : CHILD REVIEW =======================
adrReview createReview(InfoReview x);
bool insertReview(adrAnime P, adrReview R);
bool deleteReview(adrAnime P, adrReview R);
adrReview findReview(adrAnime P, string username);
int hitungReview(adrAnime P);

// ======================= BAGIAN E : STATUS, SCORE, RANKING =======================
bool isLengkap(adrAnime P);
void syncStatus(adrAnime P);
double skorReview(adrAnime P);
int peringkat(ListAnime L, adrAnime P);
int hitungStatus(ListAnime L, string status);
int hitungFavorit(ListAnime L);

// ======================= BAGIAN F : TAMPILAN =======================
void printParent(ListAnime L);
int printFilter(ListAnime L, int mode, string kata);
void printChild(adrAnime P);
void printAll(ListAnime L);
void printDetailAnime(ListAnime L, adrAnime P);
void printReview(adrAnime P);
void printRanking(ListAnime L);
void printRingkasan(ListAnime L);

// ======================= BAGIAN G : DATA CONTOH =======================
void isiDataContoh(ListAnime &L);

#endif
