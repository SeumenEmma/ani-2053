#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Operation {
    string type;
    string a;
    string b;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> composants;
    vector<Operation> operations;

    int couche1 = 0;
    int couche2 = 0;
    int couche3 = 0;

    string ligne;

    // Lecture complète de l'entrée.
    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string commande;
        flux >> commande;

        if (commande == "COMPOSANT") {
            string nom;
            int couche;

            flux >> nom >> couche;

            composants[nom] = couche;

            if (couche == 1) {
                ++couche1;
            } else if (couche == 2) {
                ++couche2;
            } else if (couche == 3) {
                ++couche3;
            }
        }
        else if (commande == "UTILISE") {
            string a, b;

            flux >> a >> b;

            operations.push_back({commande, a, b});
        }
        else if (commande == "TESTE") {
            string a, mot;

            flux >> a >> mot;

            operations.push_back({commande, a, mot});
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaSignales;

    // Analyse des opérations après toutes les déclarations.
    for (const Operation& op : operations) {
        string verdict = "OK";

        if (op.type == "UTILISE") {
            auto itA = composants.find(op.a);
            auto itB = composants.find(op.b);

            if (itA == composants.end() ||
                itB == composants.end()) {

                verdict = "INCONNU";
                ++inconnus;
            }
            else if (itA->second < itB->second) {
                verdict = "MONTEE";
                ++montees;

                if (dejaSignales.insert(op.a).second) {
                    aRevoir.push_back(op.a);
                }
            }
        }
        else if (op.type == "TESTE") {
            auto it = composants.find(op.a);

            if (it == composants.end()) {
                verdict = "INCONNU";
                ++inconnus;
            }
            else if (it->second == 1 || it->second == 2) {
                verdict = "GARDE_FOU";
                ++gardeFou;

                if (dejaSignales.insert(op.a).second) {
                    aRevoir.push_back(op.a);
                }
            }
        }

        cout << op.type << " "
             << op.a << " "
             << op.b << " "
             << verdict << '\n';
    }

    // Affichage des compteurs.
    cout << "COUCHE1 " << couche1 << '\n';
    cout << "COUCHE2 " << couche2 << '\n';
    cout << "COUCHE3 " << couche3 << '\n';

    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (aRevoir.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : aRevoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}