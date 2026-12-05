#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    string mot;
    int W, H;

    cin >> mot >> W >> H;

    vector<vector<long long>> texture(H, vector<long long>(W));

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int t = 0; t < k; t++) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<long long>> obtenue(H, vector<long long>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                cin >> obtenue[y][x];
            }
        }

        bool retourneX = flip.find('X') != string::npos;
        bool retourneY = flip.find('Y') != string::npos;

        int pixelX = -1;
        int pixelY = -1;
        long long attendu = 0;

        for (int y = 0; y < H && pixelX == -1; y++) {
            for (int x = 0; x < W; x++) {
                int xSource = retourneX ? W - 1 - x : x;
                int ySource = retourneY ? H - 1 - y : y;

                long long valeurAttendue = texture[ySource][xSource];

                if (valeurAttendue != texture[y][x]) {
                    pixelX = x;
                    pixelY = y;
                    attendu = valeurAttendue;
                    break;
                }
            }
        }

        if (pixelX == -1) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
        }
        else {
            int differences = 0;

            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    int xSource = retourneX ? W - 1 - x : x;
                    int ySource = retourneY ? H - 1 - y : y;

                    long long valeurAttendue = texture[ySource][xSource];

                    if (obtenue[y][x] != valeurAttendue) {
                        differences++;
                    }
                }
            }

            if (differences == 0) {
                cout << nom << " PIXEL "
                     << pixelX << " " << pixelY
                     << " ATTENDU " << attendu << " OK\n";
            }
            else {
                cout << nom << " PIXEL "
                     << pixelX << " " << pixelY
                     << " ATTENDU " << attendu
                     << " ECHEC " << differences << "\n";

                echecs++;
            }
        }
    }

    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";

    return 0;
}