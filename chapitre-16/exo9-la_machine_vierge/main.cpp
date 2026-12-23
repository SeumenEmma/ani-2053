#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Besoin> besoins;
    vector<string> actions;

    unordered_set<string> fichiersLivres;
    unordered_set<string> actionsEssayees;

    string ligne;

    // Lire toutes les lignes de l'entree.
    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string commande;
        flux >> commande;

        if (commande == "BESOIN") {
            Besoin besoin;
            flux >> besoin.nom >> besoin.moment;

            besoins.push_back(besoin);
        }
        else if (commande == "LIVRE") {
            string nom;
            flux >> nom;

            fichiersLivres.insert(nom);
        }
        else if (commande == "SEANCE") {
            string action;

            while (flux >> action) {
                actions.push_back(action);
                actionsEssayees.insert(action);
            }
        }
    }

    // Construire l'ordre des moments a verifier.
    unordered_set<string> fichiersInitialementLivres = fichiersLivres;
    vector<string> moments;
    moments.push_back("LANCEMENT");

    for (const string& action : actions) {
        moments.push_back(action);
    }

    int essais = 0;
    int ajoutes = 0;

    // Simuler les essais jusqu'a obtenir un essai completement OK.
    while (true) {
        ++essais;

        bool manqueTrouve = false;
        string momentManquant;
        string fichierManquant;

        // Recommencer depuis le lancement a chaque essai.
        for (const string& moment : moments) {
            for (const Besoin& besoin : besoins) {
                if (besoin.moment != moment) {
                    continue;
                }

                if (fichiersLivres.find(besoin.nom) ==
                    fichiersLivres.end()) {

                    manqueTrouve = true;
                    momentManquant = moment;
                    fichierManquant = besoin.nom;

                    break;
                }
            }

            if (manqueTrouve) {
                break;
            }
        }

        if (!manqueTrouve) {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }

        cout << "ESSAI " << essais << " "
             << momentManquant << " MANQUE "
             << fichierManquant << '\n';

        // Ajouter le fichier manquant pour le prochain essai.
        fichiersLivres.insert(fichierManquant);
        ++ajoutes;
    }

    // Rechercher les besoins qui n'ont jamais ete verifies.
    vector<string> risques;
    unordered_set<string> risquesDejaAjoutes;

    for (const Besoin& besoin : besoins) {
        bool momentConnu =
            besoin.moment == "LANCEMENT" ||
            actionsEssayees.find(besoin.moment) !=
                actionsEssayees.end();

        bool fichierNonLivre =
            fichiersInitialementLivres.find(besoin.nom) ==
            fichiersInitialementLivres.end();

        // Le risque depend du dossier initialement livre.
        // On verifie donc aussi que le fichier n'etait pas livre
        // avant les ajouts effectues pendant les essais.
        if (!momentConnu && fichierNonLivre &&
            risquesDejaAjoutes.insert(besoin.nom).second) {
            risques.push_back(besoin.nom);
        }
    }

    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutes << '\n';

    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& risque : risques) {
            cout << " " << risque;
        }
    }

    cout << '\n';

    return 0;
}