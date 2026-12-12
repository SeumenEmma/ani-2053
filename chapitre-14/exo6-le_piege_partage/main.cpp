#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Correction {
    bool existe = false;
    string endroit;
    long long appelants = 0;
};

int main() {
    int n;
    cin >> n;

    vector<string> ordre;
    map<string, set<string>> applications;
    map<string, int> commentaires;

    for (int i = 0; i < n; i++) {
        string application;
        string lieu;
        string etiquette;

        cin >> application >> lieu >> etiquette;

        if (commentaires.find(etiquette) == commentaires.end()) {
            ordre.push_back(etiquette);
        }

        commentaires[etiquette]++;
        applications[etiquette].insert(application);
    }

    int m;
    cin >> m;

    map<string, Correction> corrections;

    for (int i = 0; i < m; i++) {
        string etiquette;
        string endroit;
        long long appelants;

        cin >> etiquette >> endroit >> appelants;

        if (applications[etiquette].size() >= 2) {
            Correction& meilleure = corrections[etiquette];

            if (!meilleure.existe || appelants < meilleure.appelants) {
                meilleure.existe = true;
                meilleure.endroit = endroit;
                meilleure.appelants = appelants;
            }
        }
    }

    int bibliotheques = 0;
    int locaux = 0;

    long long commentairesEvites = 0;
    long long casseTotal = 0;

    for (const string& etiquette : ordre) {
        int k = static_cast<int>(applications[etiquette].size());

        if (k >= 2) {
            bibliotheques++;
            commentairesEvites += commentaires[etiquette];

            cout << etiquette << " BIBLIOTHEQUE " << k << " CORRIGER ";

            if (corrections[etiquette].existe) {
                cout << corrections[etiquette].endroit;
                cout << " CASSE " << corrections[etiquette].appelants;

                casseTotal += corrections[etiquette].appelants;
            }
            else {
                cout << "AUCUN";
            }

            cout << '\n';
        }
        else {
            locaux++;

            cout << etiquette << " LOCAL " << k << '\n';
        }
    }

    cout << "BIBLIOTHEQUE " << bibliotheques << '\n';
    cout << "LOCAUX " << locaux << '\n';
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}