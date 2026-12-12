#include <iostream>
#include <string>
#include <map>

using namespace std;

int main() {
    map<string, int> dossiers;

    int racine = 0;
    int fichiers = 0;

    string chemin;

    while (getline(cin, chemin)) {
        if (chemin.empty()) {
            continue;
        }

        fichiers++;

        size_t position = chemin.find('/');

        if (position == string::npos) {
            racine++;
        }
        else {
            string dossier = chemin.substr(0, position);
            dossiers[dossier]++;
        }
    }

    string deborde = "AUCUN";

    if (dossiers.size() >= 2) {
        int maximum = 0;
        int deuxieme = 0;
        string nomMaximum;

        for (const auto& dossier : dossiers) {
            int nombre = dossier.second;

            if (nombre > maximum) {
                deuxieme = maximum;
                maximum = nombre;
                nomMaximum = dossier.first;
            }
            else if (nombre > deuxieme) {
                deuxieme = nombre;
            }
        }

        if (maximum >= 6 && maximum >= 3 * deuxieme) {
            deborde = nomMaximum;
        }
    }

    for (const auto& dossier : dossiers) {
        cout << dossier.first << " " << dossier.second << '\n';
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';
    cout << "DEBORDE " << deborde << '\n';

    return 0;
}