#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Ligne {
    string auteur;
    vector<int> dependances;
    string texte;
};

int main() {
    string contenu;
    getline(cin, contenu);

    istringstream premiereLigne(contenu);
    string mot;
    int r;
    premiereLigne >> mot >> r;

    vector<int> defaut(r);
    for (int i = 0; i < r; i++) {
        premiereLigne >> defaut[i];
    }

    getline(cin, contenu);
    int n = stoi(contenu);

    vector<Ligne> lignes(n + 1);

    for (int i = 0; i < n; i++) {
        getline(cin, contenu);
        istringstream lecture(contenu);

        int k, d;
        lecture >> k >> lignes[k].auteur >> d;

        lignes[k].dependances.resize(d);

        for (int j = 0; j < d; j++) {
            lecture >> lignes[k].dependances[j];
        }

        getline(lecture, lignes[k].texte);

        if (!lignes[k].texte.empty() &&
            (lignes[k].texte[0] == ' ' || lignes[k].texte[0] == '\t')) {
            lignes[k].texte.erase(0, 1);
        }
    }

    vector<bool> gardees(n + 1, true);
    vector<int> decisives;

    int essais = 0;
    int refus = 0;

    for (int k = n; k >= 1; k--) {
        essais++;
        gardees[k] = false;

        bool compile = true;

        for (int i = 1; i <= n; i++) {
            if (!gardees[i]) {
                continue;
            }

            for (int dep : lignes[i].dependances) {
                if (dep == k) {
                    compile = false;
                    break;
                }
            }

            if (!compile) {
                break;
            }
        }

        if (!compile) {
            gardees[k] = true;
            refus++;
            continue;
        }

        bool defautPresent = true;

        for (int numero : defaut) {
            if (!gardees[numero]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardees[k] = true;
            decisives.push_back(k);
        }
    }

    int nombreGardees = 0;

    for (int k = 1; k <= n; k++) {
        if (gardees[k]) {
            nombreGardees++;
            cout << k << " " << lignes[k].texte << "\n";
        }
    }

    sort(decisives.begin(), decisives.end());

    cout << "LIGNES " << nombreGardees << "\n";
    cout << "ESSAIS " << essais << "\n";
    cout << "REFUS " << refus << "\n";

    cout << "DECISIVES";
    for (int k : decisives) {
        cout << " " << k;
    }
    cout << "\n";

    int premiereApp = -1;

    for (int k : decisives) {
        if (lignes[k].auteur == "APP") {
            premiereApp = k;
            break;
        }
    }

    if (premiereApp != -1) {
        cout << "VERDICT REGARDEZ_LIGNE " << premiereApp << "\n";
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}