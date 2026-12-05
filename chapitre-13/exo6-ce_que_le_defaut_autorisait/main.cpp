#include <iostream>
#include <string>

using namespace std;

int main() {
    string mot;
    long long W, H;

    cin >> mot >> W >> H;

    long long cx, cy, z;

    cin >> mot >> cx >> cy >> mot >> z;

    long long n;
    cin >> n;

    long long repares = 0;
    long long casses = 0;
    long long intacts = 0;

    auto projeterX = [&](long long x) {
        return (x - cx) * z + W / 2;
    };

    auto projeterY = [&](long long y) {
        return (y - cy) * z + H / 2;
    };

    for (long long i = 0; i < n; i++) {
        string nom, genre;
        long long x, y;

        cin >> nom >> genre >> x >> y;

        long long ax, ay;
        long long bx, by;
        long long vouluX, vouluY;

        if (genre == "MONDE") {
            ax = x;
            ay = y;

            bx = projeterX(x);
            by = projeterY(y);

            vouluX = bx;
            vouluY = by;
        }
        else if (genre == "MAIN") {
            ax = projeterX(x);
            ay = projeterY(y);

            bx = projeterX(ax);
            by = projeterY(ay);

            vouluX = ax;
            vouluY = ay;
        }
        else {
            ax = x;
            ay = y;

            bx = projeterX(x);
            by = projeterY(y);

            vouluX = x;
            vouluY = y;
        }

        bool justeAvant = (ax == vouluX && ay == vouluY);
        bool justeApres = (bx == vouluX && by == vouluY);

        string statut;

        if (justeAvant && justeApres) {
            statut = "INTACT";
            intacts++;
        }
        else if (!justeAvant && justeApres) {
            statut = "REPARE";
            repares++;
        }
        else {
            statut = "CASSE";
            casses++;
        }

        cout << nom
             << " AVANT " << ax << " " << ay
             << " APRES " << bx << " " << by
             << " " << statut << "\n";
    }

    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";

    return 0;
}