#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <utility>

using namespace std;

struct Prise {
    string type;
};

struct Noeud {
    string nom;
    unordered_map<string, Prise> entrees;
    unordered_map<string, Prise> sorties;
};

struct Lien {
    string source;
    string sortie;
    string cible;
    string entree;
    bool fautif;
    bool actif;
};

struct Demande {
    string a;
    string sortie;
    string b;
    string entree;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string politique;
    if (!(cin >> politique)) {
        return 0;
    }

    unordered_map<string, int> indiceNoeud;
    vector<Noeud> noeuds;

    unordered_set<string> conversions;

    vector<Lien> liens;
    unordered_map<string, int> lienParEntree;

    vector<string> resultats;

    string commande;

    auto cle = [](const string& a, const string& b) {
        return a + '\x1f' + b;
    };

    auto cheminExiste = [&](const string& depart,
                            const string& arrivee) {
        unordered_map<string, vector<string>> adjacence;

        for (const Lien& lien : liens) {
            if (lien.actif) {
                adjacence[lien.source].push_back(lien.cible);
            }
        }

        vector<string> pile;
        unordered_set<string> visites;

        pile.push_back(depart);
        visites.insert(depart);

        while (!pile.empty()) {
            string courant = pile.back();
            pile.pop_back();

            if (courant == arrivee) {
                return true;
            }

            for (const string& voisin : adjacence[courant]) {
                if (visites.insert(voisin).second) {
                    pile.push_back(voisin);
                }
            }
        }

        return false;
    };

    while (cin >> commande) {
        if (commande == "NOEUD") {
            string nom;
            cin >> nom;

            int indice = static_cast<int>(noeuds.size());
            indiceNoeud[nom] = indice;

            Noeud nouveau;
            nouveau.nom = nom;
            noeuds.push_back(nouveau);
        }
        else if (commande == "ENTREE") {
            string noeud, prise, type;
            cin >> noeud >> prise >> type;

            auto it = indiceNoeud.find(noeud);

            if (it != indiceNoeud.end()) {
                noeuds[it->second].entrees[prise] = {type};
            }
        }
        else if (commande == "SORTIE") {
            string noeud, prise, type;
            cin >> noeud >> prise >> type;

            auto it = indiceNoeud.find(noeud);

            if (it != indiceNoeud.end()) {
                noeuds[it->second].sorties[prise] = {type};
            }
        }
        else if (commande == "CONVERSION") {
            string de, vers;
            cin >> de >> vers;

            conversions.insert(cle(de, vers));
        }
        else if (commande == "LIER") {
            Demande demande;
            cin >> demande.a
                >> demande.sortie
                >> demande.b
                >> demande.entree;

            string resultat;
            bool accepte = false;
            bool fautif = false;

            auto itA = indiceNoeud.find(demande.a);
            auto itB = indiceNoeud.find(demande.b);

            // 1. Vérifier les nœuds.
            if (itA == indiceNoeud.end() ||
                itB == indiceNoeud.end()) {
                resultat = "REFUSE NOEUD_INCONNU";
            }
            // 2. Interdire les liens dans un même nœud.
            else if (demande.a == demande.b) {
                resultat = "REFUSE MEME_NOEUD";
            }
            else {
                const Noeud& a = noeuds[itA->second];
                const Noeud& b = noeuds[itB->second];

                auto sortieA = a.sorties.find(demande.sortie);
                auto entreeA = a.entrees.find(demande.sortie);

                auto entreeB = b.entrees.find(demande.entree);
                auto sortieB = b.sorties.find(demande.entree);

                // 3. Vérifier le sens des prises.
                if (entreeA != a.entrees.end() ||
                    sortieB != b.sorties.end()) {
                    resultat = "REFUSE SENS";
                }
                else if (sortieA == a.sorties.end() ||
                         entreeB == b.entrees.end()) {
                    resultat = "REFUSE PRISE_INCONNUE";
                }
                else {
                    const string& typeSortie = sortieA->second.type;
                    const string& typeEntree = entreeB->second.type;

                    // 4. Vérifier la compatibilité des types.
                    if (typeSortie != typeEntree &&
                        conversions.find(
                            cle(typeSortie, typeEntree)
                        ) == conversions.end()) {

                        if (politique == "EMPECHER") {
                            resultat = "REFUSE TYPE";
                        }
                        else {
                            fautif = true;

                            // 5. Vérifier les boucles.
                            if (cheminExiste(demande.b, demande.a)) {
                                resultat = "REFUSE BOUCLE";
                            }
                            else {
                                accepte = true;

                                if (politique == "SIGNALER") {
                                    resultat = "ROUGE";
                                } else {
                                    resultat = "ACCEPTE";
                                }
                            }
                        }
                    }
                    else {
                        // 5. Vérifier les boucles.
                        if (cheminExiste(demande.b, demande.a)) {
                            resultat = "REFUSE BOUCLE";
                        }
                        else {
                            accepte = true;
                            resultat = "ACCEPTE";
                        }
                    }
                }
            }

            // 6. Poser le lien et gérer le remplacement.
            if (accepte) {
                string cleEntree = cle(demande.b, demande.entree);

                auto ancien = lienParEntree.find(cleEntree);
                bool remplace = ancien != lienParEntree.end();

                if (remplace) {
                    liens[ancien->second].actif = false;
                }

                Lien nouveau = {
                    demande.a,
                    demande.sortie,
                    demande.b,
                    demande.entree,
                    fautif,
                    true
                };

                int nouvelIndice = static_cast<int>(liens.size());
                liens.push_back(nouveau);
                lienParEntree[cleEntree] = nouvelIndice;

                if (remplace) {
                    resultat += " REMPLACE";
                }
            }

            resultats.push_back(
                "LIER " + demande.a + " " +
                demande.sortie + " " +
                demande.b + " " +
                demande.entree + " " +
                resultat
            );
        }
    }

    // Afficher les résultats des opérations LIER.
    for (const string& resultat : resultats) {
        cout << resultat << '\n';
    }

    // Calculer les statistiques des liens actifs.
    int nombreLiens = 0;
    int fautifs = 0;

    vector<vector<int>> sources(noeuds.size());

    for (const Lien& lien : liens) {
        if (!lien.actif) {
            continue;
        }

        ++nombreLiens;

        if (lien.fautif) {
            ++fautifs;
        }

        int source = indiceNoeud[lien.source];
        int cible = indiceNoeud[lien.cible];

        sources[cible].push_back(source);
    }

    int signales = (politique == "SIGNALER") ? fautifs : 0;

    cout << "LIENS " << nombreLiens << '\n';
    cout << "FAUTIFS " << fautifs << '\n';
    cout << "SIGNALES " << signales << '\n';

    // Construire l'ordre d'évaluation par passes.
    vector<bool> ecrit(noeuds.size(), false);
    vector<string> ordre;

    int nombreEcrits = 0;

    while (nombreEcrits < static_cast<int>(noeuds.size())) {
        bool progression = false;

        for (int i = 0; i < static_cast<int>(noeuds.size()); ++i) {
            if (ecrit[i]) {
                continue;
            }

            bool pret = true;

            for (int source : sources[i]) {
                if (!ecrit[source]) {
                    pret = false;
                    break;
                }
            }

            if (pret) {
                ecrit[i] = true;
                ordre.push_back(noeuds[i].nom);
                ++nombreEcrits;
                progression = true;
            }
        }

        if (!progression) {
            break;
        }
    }

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : ordre) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "EXECUTION "
         << (fautifs > 0 ? "ECHEC" : "OK")
         << '\n';

    return 0;
}