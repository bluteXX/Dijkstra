#include <iostream>
#include <climits>
#include <cstdio>
#include "lista.cpp"

using namespace std;

struct Wyciag {
    int poczX, poczY;
    int konX, konY;
    int czasJazdy;
    int interwal;
};

bool wZakresie(int x, int y, int szer, int wys) {
    if (x < 0 || x >= szer) return false;
    if (y < 0 || y >= wys) return false;
    return true;
}

int main() {
    int szer, wys;
    scanf("%d %d", &szer, &wys);

    int startX, startY, celX, celY;
    scanf("%d %d %d %d", &startX, &startY, &celX, &celY);

    int ileWyciagow;
    scanf("%d", &ileWyciagow);

    Wyciag* wyciagi = new Wyciag[ileWyciagow];
    for (int i = 0; i < ileWyciagow; i++) {
        scanf("%d %d %d %d %d %d", 
              &wyciagi[i].poczX, &wyciagi[i].poczY, 
              &wyciagi[i].konX, &wyciagi[i].konY,
              &wyciagi[i].czasJazdy, &wyciagi[i].interwal);
    }

    int** wysokosc = new int*[wys];
    for (int y = 0; y < wys; y++) {
        wysokosc[y] = new int[szer];
        for (int x = 0; x < szer; x++) {
            scanf("%d", &wysokosc[y][x]);
        }
    }

    int** czasDotarcia = new int*[wys];
    for (int y = 0; y < wys; y++) {
        czasDotarcia[y] = new int[szer];
        for (int x = 0; x < szer; x++) {
            czasDotarcia[y][x] = INT_MAX;
        }
    }

    czasDotarcia[startY][startX] = 0;
    Kopiec kolejka;
    kolejka.push(0, startX, startY);

    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    while (!kolejka.empty()) {
        int aktualnyCzas, x, y;
        kolejka.pop_min(aktualnyCzas, x, y);

        if (aktualnyCzas > czasDotarcia[y][x]) continue;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (wZakresie(nx, ny, szer, wys)) {
                int koszt;

                if (wysokosc[ny][nx] > wysokosc[y][x]) {
                    koszt = wysokosc[ny][nx] - wysokosc[y][x] + 1;
                } else {
                    koszt = 1;
                }

                int nowyCzas = aktualnyCzas + koszt;

                if (nowyCzas < czasDotarcia[ny][nx]) {
                    czasDotarcia[ny][nx] = nowyCzas;
                    kolejka.push(nowyCzas, nx, ny);
                }
            }
        }

        for (int i = 0; i < ileWyciagow; i++) {
            Wyciag& w = wyciagi[i];

            if (x == w.poczX && y == w.poczY) {
                int oczekiwanie = 0;

                if (w.interwal > 0 && (aktualnyCzas % w.interwal != 0)) {
                    oczekiwanie = w.interwal - (aktualnyCzas % w.interwal);
                }

                int czasPoWyciagu = aktualnyCzas + oczekiwanie + w.czasJazdy;

                if (czasPoWyciagu < czasDotarcia[w.konY][w.konX]) {
                    czasDotarcia[w.konY][w.konX] = czasPoWyciagu;
                    kolejka.push(czasPoWyciagu, w.konX, w.konY);
                }
            }
        }
    }

    printf("%d\n", czasDotarcia[celY][celX]);

    delete[] wyciagi;
    for (int y = 0; y < wys; y++) {
        delete[] wysokosc[y];
        delete[] czasDotarcia[y];
    }
    delete[] wysokosc;
    delete[] czasDotarcia;

    return 0;
}