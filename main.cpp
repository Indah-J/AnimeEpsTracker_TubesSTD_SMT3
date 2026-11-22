#include "anime.h"

int main() {
    ListAnime L;
    createListAnime(L);

    if (L.first == NULL) {
        cout << "List anime kosong. Program berjalan!" << endl;
    }
    return 0;
}