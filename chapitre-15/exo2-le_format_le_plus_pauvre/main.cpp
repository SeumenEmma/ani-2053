#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    string ligne;

    uint64_t binaires = 0;
    uint64_t textes = 0;
    uint64_t sommets = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream iss(ligne);
        string type;
        iss >> type;

        if (type == "FICHIER") {
            string nom;
            uint64_t taille, n;

            iss >> nom >> taille >> n;

            if (taille >= 84 && taille == 84 + 50 * n) {
                uint64_t nbSommets = 3 * n;

                cout << nom << " BINAIRE " << n
                     << " TRIANGLES " << nbSommets << " SOMMETS\n";

                binaires++;
                sommets += nbSommets;
            } else {
                cout << nom << " TEXTE\n";
                textes++;
            }
        }
        else if (type == "EXPORT") {
            string nom;
            uint64_t t;

            iss >> nom >> t;

            uint64_t taille = 84 + 50 * t;

            cout << nom << " TAILLE " << taille << '\n';
        }
        else if (type == "SOURCE") {
            vector<string> gardes;
            vector<string> perdus;

            string propriete;

            while (iss >> propriete) {
                if (propriete == "POSITION" || propriete == "NORMALE") {
                    gardes.push_back(propriete);
                } else {
                    perdus.push_back(propriete);
                }
            }

            cout << "GARDE";

            if (gardes.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : gardes) {
                    cout << " " << p;
                }
            }

            cout << '\n';

            cout << "PERDU";

            if (perdus.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : perdus) {
                    cout << " " << p;
                }
            }

            cout << '\n';
        }
    }

    cout << "BINAIRES " << binaires << '\n';
    cout << "TEXTES " << textes << '\n';
    cout << "SOMMETS " << sommets << '\n';

    return 0;
}