#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    map<pair<string, string>, string> contrat;

    for (int i = 0; i < n; i++) {
        string format, propriete, etat;
        cin >> format >> propriete >> etat;

        contrat[{format, propriete}] = etat;
    }

    int m;
    cin >> m;

    int portees = 0;
    int definitives = 0;
    int revisables = 0;
    int muettes = 0;

    vector<string> aDocumenter;
    set<string> formatsDejaAjoutes;

    for (int i = 0; i < m; i++) {
        string format, propriete;
        cin >> format >> propriete;

        string verdict;
        auto it = contrat.find({format, propriete});

        if (it == contrat.end()) {
            verdict = "MUET";
            muettes++;

            if (formatsDejaAjoutes.insert(format).second) {
                aDocumenter.push_back(format);
            }
        }
        else if (it->second == "LU") {
            verdict = "PORTE";
            portees++;
        }
        else if (it->second == "FORMAT_NON") {
            verdict = "PERDU_DEFINITIF";
            definitives++;
        }
        else if (it->second == "CHARGEUR_NON") {
            verdict = "PERDU_REVISABLE";
            revisables++;
        }

        cout << format << " " << propriete << " " << verdict << '\n';
    }

    cout << "PORTEES " << portees << '\n';
    cout << "DEFINITIVES " << definitives << '\n';
    cout << "REVISABLES " << revisables << '\n';
    cout << "MUETTES " << muettes << '\n';

    cout << "A_DOCUMENTER";

    if (aDocumenter.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& format : aDocumenter) {
            cout << " " << format;
        }
    }

    cout << '\n';

    return 0;
}