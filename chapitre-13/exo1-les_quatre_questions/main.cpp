#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string motCouts;
    int c1, c2, c3, c4;

    cin >> motCouts >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    vector<string> plusUneHeure;

    for (int i = 0; i < n; i++) {
        string nom;
        string motArrive, arrive;
        string motLu, lu;
        string motAilleurs, ailleurs;
        string motTemoin, temoin;

        cin >> nom
            >> motArrive >> arrive
            >> motLu >> lu
            >> motAilleurs >> ailleurs
            >> motTemoin >> temoin;

        int questions = 0;
        int minutes = 0;
        string etage;

        questions++;
        minutes += c1;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            questions++;
            minutes += c2;

            if (lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                questions++;
                minutes += c3;

                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    questions++;
                    minutes += c4;

                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    } else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            chezVous++;
        } else {
            enDessous++;
        }

        totalMinutes += minutes;

        if (minutes > 60) {
            plusUneHeure.push_back(nom);
        }

        cout << nom << " " << etage << " "
             << questions << " " << minutes << "\n";
    }

    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << totalMinutes << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : plusUneHeure) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}