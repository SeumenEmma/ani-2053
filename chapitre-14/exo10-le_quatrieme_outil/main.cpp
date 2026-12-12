#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

struct Evenement {
    long long minute;
    string action;
};

int main() {
    vector<Evenement> evenements;

    long long minute;
    string action;

    while (cin >> minute >> action) {
        evenements.push_back({minute, action});

        if (action == "FIN") {
            break;
        }
    }

    long long dureeMesure = 0;
    long long dureeCarte = 0;
    long long dureeListe = 0;
    long long dureeProposition = 0;
    long long dureeSource = 0;
    long long sourceAvantCarte = 0;

    bool vuMesure = false;
    bool vuCarte = false;
    bool vuListe = false;
    bool vuProposition = false;

    long long premiereCarte = -1;

    vector<string> ordrePremieresApparitions;

    for (const Evenement& evenement : evenements) {
        if (evenement.action == "MESURE" && !vuMesure) {
            vuMesure = true;
            ordrePremieresApparitions.push_back("MESURE");
        }
        else if (evenement.action == "CARTE" && !vuCarte) {
            vuCarte = true;
            premiereCarte = evenement.minute;
            ordrePremieresApparitions.push_back("CARTE");
        }
        else if (evenement.action == "LISTE" && !vuListe) {
            vuListe = true;
            ordrePremieresApparitions.push_back("LISTE");
        }
        else if (evenement.action == "PROPOSITION" && !vuProposition) {
            vuProposition = true;
            ordrePremieresApparitions.push_back("PROPOSITION");
        }
    }

    for (size_t i = 0; i + 1 < evenements.size(); i++) {
        long long duree =
            evenements[i + 1].minute - evenements[i].minute;

        string nomAction = evenements[i].action;

        if (nomAction == "MESURE") {
            dureeMesure += duree;
        }
        else if (nomAction == "CARTE") {
            dureeCarte += duree;
        }
        else if (nomAction == "LISTE") {
            dureeListe += duree;
        }
        else if (nomAction == "PROPOSITION") {
            dureeProposition += duree;
        }
        else if (nomAction == "SOURCE") {
            dureeSource += duree;

            if (premiereCarte == -1 ||
                evenements[i].minute < premiereCarte) {
                sourceAvantCarte += duree;
            }
        }
    }

    long long livrables = 0;

    if (vuMesure) {
        livrables++;
    }
    if (vuCarte) {
        livrables++;
    }
    if (vuListe) {
        livrables++;
    }
    if (vuProposition) {
        livrables++;
    }

    long long temps = 0;

    if (!evenements.empty()) {
        temps = evenements.back().minute - evenements.front().minute;
    }

    string verdict;

    if (livrables < 4) {
        verdict = "INCOMPLET";
    }
    else if (ordrePremieresApparitions.size() != 4 ||
             ordrePremieresApparitions[0] != "MESURE" ||
             ordrePremieresApparitions[1] != "CARTE" ||
             ordrePremieresApparitions[2] != "LISTE" ||
             ordrePremieresApparitions[3] != "PROPOSITION") {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0) {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120) {
        verdict = "HORS_TEMPS";
    }
    else {
        verdict = "METHODE_TENUE";
    }

    cout << "MESURE " << dureeMesure << '\n';
    cout << "CARTE " << dureeCarte << '\n';
    cout << "LISTE " << dureeListe << '\n';
    cout << "PROPOSITION " << dureeProposition << '\n';
    cout << "SOURCE " << dureeSource << '\n';
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    cout << "LIVRABLES " << livrables << '\n';
    cout << "TEMPS " << temps << '\n';
    cout << "VERDICT " << verdict << '\n';

    return 0;
}