
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <cctype>

using namespace std;

struct Fichier {
    string chemin;
    long long lignes;
};

string enMinuscules(string texte) {
    for (char& caractere : texte) {
        caractere = static_cast<char>(
            tolower(static_cast<unsigned char>(caractere))
        );
    }

    return texte;
}

bool estSource(const string& chemin) {
    // Vérifier les dossiers parents nommés exactement "src".
    size_t position = 0;

    while (true) {
        size_t fin = chemin.find('/', position);

        if (fin == string::npos) {
            break;
        }

        string dossier = chemin.substr(position, fin - position);

        if (dossier == "src") {
            return true;
        }

        position = fin + 1;
    }

    // Vérifier l'extension du fichier.
    size_t point = chemin.find_last_of('.');
    size_t barre = chemin.find_last_of('/');

    if (point == string::npos ||
        (barre != string::npos && point < barre)) {
        return false;
    }

    string extension = chemin.substr(point);

    return extension == ".cpp" ||
           extension == ".h" ||
           extension == ".hpp" ||
           extension == ".inl";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Fichier> fichiers;
    unordered_set<string> chemins;

    for (int i = 0; i < n; ++i) {
        Fichier fichier;
        cin >> fichier.chemin >> fichier.lignes;

        fichiers.push_back(fichier);
        chemins.insert(fichier.chemin);
    }

    int m;
    cin >> m;

    vector<string> besoins;

    for (int i = 0; i < m; ++i) {
        string chemin;
        cin >> chemin;

        besoins.push_back(chemin);
    }

    // 1. Rechercher le premier programme .exe à la racine.
    string programme;
    bool programmeTrouve = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.find('/') != string::npos) {
            continue;
        }

        string nom = enMinuscules(fichier.chemin);

        if (nom.size() >= 4 &&
            nom.substr(nom.size() - 4) == ".exe") {
            programme = fichier.chemin;
            programmeTrouve = true;
            break;
        }
    }

    bool programmeOK = false;

    if (!programmeTrouve) {
        cout << "PROGRAMME MANQUE\n";
    } else {
        string nom = enMinuscules(programme);

        bool douteux = nom == "a.exe" ||
                       nom.find("debug") != string::npos;

        if (douteux) {
            cout << "PROGRAMME DOUTEUX " << programme << '\n';
        } else {
            cout << "PROGRAMME OK " << programme << '\n';
            programmeOK = true;
        }
    }

    // 2. Vérifier les fichiers nécessaires.
    vector<string> absents;

    for (const string& besoin : besoins) {
        if (chemins.find(besoin) == chemins.end()) {
            absents.push_back(besoin);
        }
    }

    bool besoinsOK = absents.empty();

    if (besoinsOK) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";

        for (const string& chemin : absents) {
            cout << " " << chemin;
        }

        cout << '\n';
    }

    // 3. Vérifier la présence d'un exemple.
    bool exempleOK = false;

    for (const Fichier& fichier : fichiers) {
        const string prefixe = "exemples/";

        if (fichier.chemin.compare(
                0, prefixe.size(), prefixe
            ) == 0 &&
            fichier.chemin.size() > prefixe.size()) {
            exempleOK = true;
            break;
        }
    }

    cout << "EXEMPLE "
         << (exempleOK ? "OK" : "MANQUE") << '\n';

    // 4. Vérifier le mode d'emploi à la racine.
    bool modeOK = false;
    bool modeTropLong = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == "LISEZMOI.txt") {
            if (fichier.lignes >= 1 && fichier.lignes <= 11) {
                modeOK = true;
            } else if (fichier.lignes > 11) {
                modeTropLong = true;
            }

            break;
        }
    }

    cout << "MODE_D_EMPLOI ";

    if (modeOK) {
        cout << "OK\n";
    } else if (modeTropLong) {
        cout << "TROP_LONG\n";
    } else {
        cout << "MANQUE\n";
    }

    // 5. Vérifier MANQUES.txt et CONTACT.txt.
    bool manquesOK = false;
    bool contactOK = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == "MANQUES.txt" &&
            fichier.lignes >= 1) {
            manquesOK = true;
        }

        if (fichier.chemin == "CONTACT.txt" &&
            fichier.lignes >= 1) {
            contactOK = true;
        }
    }

    cout << "MANQUES "
         << (manquesOK ? "OK" : "MANQUE") << '\n';

    cout << "CONTACT "
         << (contactOK ? "OK" : "MANQUE") << '\n';

    // 6. Repérer les fichiers sources à retirer.
    vector<string> sources;

    for (const Fichier& fichier : fichiers) {
        if (estSource(fichier.chemin)) {
            sources.push_back(fichier.chemin);
        }
    }

    cout << "SOURCES " << sources.size() << '\n';

    cout << "A_RETIRER";

    if (sources.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& source : sources) {
            cout << " " << source;
        }
    }

    cout << '\n';

    // 7. Déterminer le verdict final.
    bool livrable = programmeOK &&
                    besoinsOK &&
                    exempleOK &&
                    modeOK &&
                    manquesOK &&
                    contactOK &&
                    sources.empty();

    cout << "VERDICT "
         << (livrable ? "LIVRABLE" : "A_REPRENDRE")
         << '\n';

    return 0;
}