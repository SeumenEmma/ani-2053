#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        string mot;
        string droit, temoin, genre;
        string commentaire, reversible, retrait;
        int correction, livraison, fichiers;

        cin >> nom;
        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> correction;
        cin >> mot >> livraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;
        string qualite = "";

        if (droit == "NON") {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON") {
            decision = "CHERCHER";
        }
        else if (correction > livraison) {
            decision = "CONTOURNER_ET_TICKET";
        }
        else {
            decision = "DESCENDRE";
        }

        if (decision == "CHERCHER") {
            chercher++;
        }
        else if (decision == "DESCENDRE") {
            descendre++;
        }
        else {
            contourner++;

            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            }
            else {
                qualite = "HONNETE";
                honnetes++;
            }
        }

        cout << nom << " " << decision;

        if (qualite != "") {
            cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            cout << " ANNONCER";
        }

        cout << "\n";
    }

    cout << "DESCENDRE " << descendre << "\n";
    cout << "CONTOURNER " << contourner << "\n";
    cout << "CHERCHER " << chercher << "\n";
    cout << "HONNETES " << honnetes << "\n";

    return 0;
}