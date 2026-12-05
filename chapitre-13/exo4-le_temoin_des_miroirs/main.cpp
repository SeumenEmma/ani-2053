#include <iostream>
#include <string>

using namespace std;

int main() {
    string moteur;
    cin >> moteur;

    string correction;
    cin >> correction;

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        long long x, y, w, h;
        int fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        long long attenduU0 = fx ? x + w : x;
        long long attenduV0 = fy ? y + h : y;
        long long attenduU1 = fx ? x : x + w;
        long long attenduV1 = fy ? y : y + h;

        long long moteurU0 = x;
        long long moteurV0 = y;
        long long moteurU1 = x + w;
        long long moteurV1 = y + h;

        if (correction == "AVEC_CORRECTION") {
            moteurU0 = attenduU0;
            moteurV0 = attenduV0;
            moteurU1 = attenduU1;
            moteurV1 = attenduV1;
        }

        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else if (moteurU0 == attenduU0 &&
                 moteurV0 == attenduV0 &&
                 moteurU1 == attenduU1 &&
                 moteurV1 == attenduV1) {
            verdict = "OK";
        }
        else {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << moteurU0 << " "
             << moteurV0 << " "
             << moteurU1 << " "
             << moteurV1 << " "
             << verdict << "\n";
    }

    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";

    cout << "DEFAUT_PROUVE "
         << (echecs > 0 ? "OUI" : "NON") << "\n";

    return 0;
}