#include <iostream>
#include <string>
#include <set>
#include <cstdint>

using namespace std;

int main() {
    uint64_t elements, taille;
    cin >> elements >> taille;

    int m;
    cin >> m;

    uint64_t totalInverse = 0;
    uint64_t totalInstantane = 0;

    uint64_t inversesAEcrire = 0;
    uint64_t plusCheres = 0;

    set<string> types;

    for (int i = 0; i < m; i++) {
        string operation;
        cin >> operation;

        uint64_t k = 0;

        if (operation != "REORDONNER") {
            cin >> k;
        }

        uint64_t inverse = 0;
        uint64_t instantane = elements * taille;

        if (operation == "DEPLACER") {
            inverse = 8 + 4 * k;
        }
        else if (operation == "TOURNER") {
            inverse = 4 + 4 * k;
        }
        else if (operation == "REORDONNER") {
            inverse = 8;
        }
        else if (operation == "SUPPRIMER") {
            inverse = k * (taille + 4);
        }
        else if (operation == "RANGER") {
            inverse = 12 * k;
        }
        else if (operation == "AJOUTER") {
            inverse = 4 * k;
        }

        string retenu;

        if (inverse < instantane) {
            retenu = "INVERSE";
        } else {
            retenu = "INSTANTANE";
            plusCheres++;
        }

        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU " << retenu << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;

        types.insert(operation);

        if (operation == "SUPPRIMER") {
            elements -= k;
        }
        else if (operation == "AJOUTER") {
            elements += k;
        }
    }

    inversesAEcrire = types.size();

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << inversesAEcrire << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}