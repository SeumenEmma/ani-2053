#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Correction {
    string nom;
    int valeur;
    int cout;
    int position;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandons = 0;
    int annulations = 0;

    string premiereAnnulation = "AUCUNE";
    vector<string> plusGraves;
    vector<Correction> corrections;

    unordered_map<string, int> indexCorrections;

    string ligne;
    int position = 0;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string heure;
        string genre;
        string nom;
        int secondes;
        int valeur;
        int cout;

        if (!(flux >> heure >> genre >> secondes
                   >> valeur >> cout >> nom)) {
            continue;
        }

        if (genre == "HESITATION" && secondes < 3) {
            continue;
        }

        ++notes;

        if (genre == "HESITATION") {
            ++hesitations;
        }
        else if (genre == "QUESTION") {
            ++questions;
        }
        else if (genre == "CONTOURNEMENT") {
            ++contournements;
        }
        else if (genre == "NON_ESSAYE") {
            ++nonEssayes;
        }
        else if (genre == "ABANDON") {
            ++abandons;
            plusGraves.push_back(nom);
        }
        else if (genre == "ANNULATION") {
            ++annulations;

            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = heure;
            }
        }

        auto recherche = indexCorrections.find(nom);

        if (recherche == indexCorrections.end()) {
            int nouvelIndex =
                static_cast<int>(corrections.size());

            indexCorrections[nom] = nouvelIndex;

            corrections.push_back({
                nom,
                valeur,
                cout,
                position
            });
        }
        else {
            Correction& correction =
                corrections[recherche->second];

            if (valeur > correction.valeur) {
                correction.valeur = valeur;
            }
        }

        ++position;
    }

    vector<Correction> jourMeme;
    vector<Correction> ensuite;

    for (const Correction& correction : corrections) {
        if (correction.cout <= 5) {
            jourMeme.push_back(correction);
        }
        else {
            ensuite.push_back(correction);
        }
    }

    sort(ensuite.begin(), ensuite.end(),
        [](const Correction& a, const Correction& b) {
            if (a.valeur != b.valeur) {
                return a.valeur > b.valeur;
            }

            if (a.cout != b.cout) {
                return a.cout < b.cout;
            }

            return a.position < b.position;
        }
    );

    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandons << '\n';
    cout << "ANNULATIONS " << annulations << '\n';

    cout << "PREMIERE_ANNULATION "
         << premiereAnnulation << '\n';

    cout << "LE_PLUS_GRAVE";

    if (plusGraves.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nomGrave : plusGraves) {
            cout << " " << nomGrave;
        }
    }

    cout << '\n';

    cout << "JOUR_MEME";

    if (jourMeme.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : jourMeme) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    cout << "ENSUITE";

    if (ensuite.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : ensuite) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    return 0;
}