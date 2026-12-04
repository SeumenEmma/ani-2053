#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Membre {
    bool declare = false;
    bool ecrit = false;
    bool lu = false;
    string premierLieu;
};

int main() {
    unordered_map<string, Membre> membres;
    vector<string> ordreDeclarations;

    unordered_map<string, vector<string>> gettersParMembre;
    unordered_set<string> gettersAppeles;

    string ligne;
    int ignores = 0;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string lieu;
        string genre;

        if (!(flux >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ignores++;
            continue;
        }

        if (genre == "DECL") {
            string nom;
            flux >> nom;

            Membre& membre = membres[nom];

            if (!membre.declare) {
                membre.declare = true;
                ordreDeclarations.push_back(nom);
            }
        }
        else if (genre == "ECRIT") {
            string nom;
            flux >> nom;

            Membre& membre = membres[nom];

            if (!membre.ecrit) {
                membre.ecrit = true;
                membre.premierLieu = lieu;
            }
        }
        else if (genre == "LU") {
            string nom;
            flux >> nom;

            membres[nom].lu = true;
        }
        else if (genre == "GETTER") {
            string getter;
            string nom;

            flux >> getter >> nom;

            gettersParMembre[nom].push_back(getter);
        }
        else if (genre == "APPEL") {
            string getter;
            flux >> getter;

            gettersAppeles.insert(getter);
        }
    }

    int morts = 0;

    for (const string& nom : ordreDeclarations) {
        const Membre& membre = membres[nom];

        bool estLu = membre.lu;

        if (!estLu) {
            for (const string& getter : gettersParMembre[nom]) {
                if (gettersAppeles.count(getter) > 0) {
                    estLu = true;
                    break;
                }
            }
        }

        if (!membre.ecrit) {
            cout << nom << " JAMAIS_ECRIT\n";
        }
        else if (estLu) {
            cout << nom << " VIVANT\n";
        }
        else {
            cout << nom << " MORT " << membre.premierLieu << "\n";
            morts++;
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}