#ifndef ANIME_H
#define ANIME_H

#include <iostream>
#include <string>
#include <cstddef>
using namespace std;

// ======================= STRUKTUR INFORMASI =======================

struct InfoAnime {
    string judul;
    string judulAlt;
    string tipe;            // TV / Movie
    int jumlahEpisode;      // 0 = belum diketahui
    int jumlahSeason;
    string statusTayang;   // Finished / Airing / ...
    int tahun;
    string producer;
    string studio;
    string genre;
    int durasi;             // menit per episode
    string ratingUsia;
    string sinopsis;
    string statusList;      // Belum ditonton / Sedang ditonton / Sudah ditonton
    bool favorit;
};

struct InfoEpisode {
    int season;
    int nomor;
    string judul;
    int rating;             // 0 = belum dinilai
    bool ditonton;
};

struct InfoReview {
    string username;
    int skor;               // 1 - 10
    string komentar;
};

// ======================= ELEMEN DAN LIST =======================

struct ElmEpisode;
struct ElmReview;
struct ElmAnime;

typedef ElmEpisode* adrEpisode;
typedef ElmReview* adrReview;
typedef ElmAnime* adrAnime;

// child 1: episode (doubly linked)
struct ElmEpisode {
    InfoEpisode info;
    adrEpisode next;
    adrEpisode prev;
};

struct ListEpisode {
    adrEpisode first;
    adrEpisode last;
};

// child 2: review (singly linked)
struct ElmReview {
    InfoReview info;
    adrReview next;
};

struct ListReview {
    adrReview first;
};

// parent: anime
struct ElmAnime {
    InfoAnime info;
    adrAnime next;
    adrAnime prev;
    ListEpisode child;      // daftar episode
    ListReview review;      // daftar review
};

struct ListAnime {
    adrAnime first;
    adrAnime last;
};

// ======================= DEKLARASI FUNGSI =======================
// Semua fungsi yang didefinisikan di anime.cpp dideklarasikan di sini
// agar bisa dipanggil dari main.cpp.

// bagian A: teks dan tampilan dasar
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

// bagian B: parent (anime)
void createList(ListAnime &L);
bool isEmpty(ListAnime L);
int hitungParent(ListAnime L);
adrAnime createParent(InfoAnime x);
adrAnime findParent(ListAnime L, string judul);
adrAnime ambilParent(ListAnime L, int no);
bool insertParent(ListAnime &L, adrAnime P);
void kosongkanChild(adrAnime P);
bool deleteParent(ListAnime &L, adrAnime P);
void kosongkanList(ListAnime &L);

// bagian C: child episode
adrEpisode createChild(InfoEpisode x);
adrEpisode findChild(adrAnime P, int season, int nomor);
int hitungEpisode(adrAnime P);
int hitungDitonton(adrAnime P);
bool insertChild(adrAnime P, adrEpisode C);
bool deleteChild(adrAnime P, adrEpisode C); //buat delete episode
void setTonton(adrAnime P, adrEpisode C, int rating);

// bagian D: child review
adrReview createReview(InfoReview x);
adrReview findReview(adrAnime P, string username);
bool insertReview(adrAnime P, adrReview R);
bool deleteReview(adrAnime P, adrReview R);
int hitungReview(adrAnime P);

// bagian E: status, score, ranking
bool isLengkap(adrAnime P);
void syncStatus(adrAnime P);      // dipakai insertChild sebelum didefinisikan
double skorReview(adrAnime P);
int peringkat(ListAnime L, adrAnime P);
int hitungStatus(ListAnime L, string status);
int hitungFavorit(ListAnime L);

// bagian F: tampilan
int nomorTerakhir(adrAnime P, int season);
void printDetailEpisode(adrAnime P, adrEpisode C);
string epsTeks(adrAnime P);
string scoreTabel(adrAnime P);
void cetakHeaderAnime(bool denganUrutan);
void cetakBarisAnime(adrAnime P, int noAnime, int urutan);
void printParent(ListAnime L);
bool cocok(adrAnime P, int mode, string kata);

int printFilter(ListAnime L, int mode, string kata);
void printChild(adrAnime P);
void printAll(ListAnime L);
string barProgres(int ton, int total);
void printDetailAnime(ListAnime L, adrAnime P);
void printReview(adrAnime P);
void printRanking(ListAnime L);
void printRingkasan(ListAnime L);

// bagian G: data contoh
adrAnime tambahAnime(ListAnime &L, string judul, string alt, string tipe, int eps, string tayang,
                     int tahun, string producer, string studio, string genre, int durasi,
                     string usia, string sinopsis);
void tambahEpisode(adrAnime P, int nomor, string judul, int rating, bool ditonton);
void tambahReview(adrAnime P, string user, int skor, string komentar);
void isiDataContoh(ListAnime &L);

#endif
