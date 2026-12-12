#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <sstream>

using namespace std;

int main() {
    set<string> offres;
    vector<string> ordreCalculs;
    map<string, long long> calculs;

    long long appels = 0;

    string ligne;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string premier;
        flux >> premier;

        if (premier.empty()) {
            continue;
        }

        if (premier == "OFFRE") {
            string nom;
            flux >> nom;

            offres.insert(nom);
        }
        else {
            string operation;
            string nom;

            flux >> operation >> nom;

            if (operation == "CALCULE") {
                if (calculs.find(nom) == calculs.end()) {
                    ordreCalculs.push_back(nom);
                }

                calculs[nom]++;
            }
            else if (operation == "APPELLE") {
                appels++;
            }
        }
    }

    long long manques = 0;
    long long doublons = 0;

    string premierManque = "AUCUN";
    long long maximumCalculs = -1;

    for (const string& nom : ordreCalculs) {
        long long nombre = calculs[nom];

        if (offres.find(nom) != offres.end()) {
            cout << nom << " DOUBLON " << nombre << '\n';
            doublons++;
        }
        else {
            cout << nom << " MANQUE " << nombre << '\n';
            manques++;

            if (nombre > maximumCalculs) {
                maximumCalculs = nombre;
                premierManque = nom;
            }
        }
    }

    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "PREMIER_MANQUE " << premierManque << '\n';

    return 0;
}