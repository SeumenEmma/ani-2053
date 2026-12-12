#include <iostream>
#include <string>
#include <set>

using namespace std;

int main() {
    int n;
    cin >> n;

    int fichiers = 0;
    long long lignes = 0;
    long long regles = 0;
    long long glue = 0;

    set<string> dossiers;

    for (int i = 0; i < n; i++) {
        string chemin;
        long long nbLignes;
        string genre;

        cin >> chemin >> nbLignes >> genre;

        if (genre == "PROJET") {
            continue;
        }

        fichiers++;
        lignes += nbLignes;

        if (genre == "REGLES") {
            regles += nbLignes;
        }
        else if (genre == "GLUE") {
            glue += nbLignes;
        }

        size_t position = chemin.find_last_of('/');

        string dossier;

        if (position == string::npos) {
            dossier = ".";
        }
        else {
            dossier = chemin.substr(0, position);
        }

        dossiers.insert(dossier);
    }

    string rapport;

    if (regles == 0 && glue == 0) {
        rapport = "AUCUN";
    }
    else if (regles == 0) {
        rapport = "SANS_REGLES";
    }
    else if (glue == 0) {
        rapport = "SANS_GLUE";
    }
    else if (glue >= regles) {
        long long k = (2 * glue + regles) / (2 * regles);
        rapport = "1:" + to_string(k);
    }
    else {
        long long k = (2 * regles + glue) / (2 * glue);
        rapport = to_string(k) + ":1";
    }

    string lecture;

    if (fichiers == 0) {
        lecture = "AUCUNE";
    }
    else if (dossiers.size() >= 2) {
        lecture = "PAR_DOSSIERS";
    }
    else {
        lecture = "BOUT_EN_BOUT";
    }

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << lignes << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';
    cout << "RAPPORT " << rapport << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "LECTURE " << lecture << '\n';

    return 0;
}