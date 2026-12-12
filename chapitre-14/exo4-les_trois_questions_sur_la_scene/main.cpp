#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

int main() {
    vector<string> membres;
    set<string> membresVus;

    vector<string> methodes;
    set<string> methodesVues;

    set<string> appelants;
    set<string> applications;

    long long corpsEvites = 0;
    bool moteur = false;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string genre;
        flux >> genre;

        if (genre == "MEMBRE") {
            string nom;
            flux >> nom;

            if (membresVus.insert(nom).second) {
                membres.push_back(nom);
            }
        }
        else if (genre == "METHODE") {
            string nom;
            string acces;

            flux >> nom >> acces;

            if (acces == "PUBLIQUE") {
                if (methodesVues.insert(nom).second) {
                    methodes.push_back(nom);
                }
            }
        }
        else if (genre == "CORPS") {
            string nom;
            long long lignes;

            flux >> nom >> lignes;
            corpsEvites += lignes;
        }
        else if (genre == "APPEL") {
            string chemin;
            flux >> chemin;

            if (appelants.insert(chemin).second) {
                if (chemin.rfind("Engine/", 0) == 0 ||
                    chemin.rfind("Kernel/", 0) == 0) {
                    moteur = true;
                }
                else if (chemin.rfind("Applications/", 0) == 0) {
                    size_t debut = string("Applications/").size();
                    size_t fin = chemin.find('/', debut);

                    string application = chemin.substr(debut, fin - debut);
                    applications.insert(application);
                }
            }
        }
    }

    cout << "POSSEDE " << membres.size();

    for (const string& membre : membres) {
        cout << " " << membre;
    }

    cout << '\n';

    cout << "APPELE_PAR ";

    if (appelants.empty()) {
        cout << "PERSONNE";
    }
    else if (moteur) {
        cout << "MOTEUR";
    }
    else if (applications.size() == 1) {
        cout << "UNE_APPLICATION " << *applications.begin();
    }
    else {
        cout << "APPLICATIONS " << applications.size();
    }

    cout << '\n';

    cout << "APPELANTS " << appelants.size() << '\n';

    cout << "PROMET " << methodes.size();

    for (const string& methode : methodes) {
        cout << " " << methode;
    }

    cout << '\n';

    cout << "CORPS_EVITES " << corpsEvites << '\n';

    if (membres.size() <= 3) {
        cout << "VERDICT SIMPLE\n";
    }
    else {
        cout << "VERDICT RICHE\n";
    }

    return 0;
}