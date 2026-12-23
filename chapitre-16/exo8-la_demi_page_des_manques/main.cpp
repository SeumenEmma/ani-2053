#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

// Lire un caractère UTF-8 et avancer dans la chaîne.
unsigned int lireCodePoint(const string& texte, size_t& position) {
    unsigned char premier =
        static_cast<unsigned char>(texte[position]);

    if (premier < 0x80) {
        ++position;
        return premier;
    }

    if ((premier & 0xE0) == 0xC0 && position + 1 < texte.size()) {
        unsigned int resultat = premier & 0x1F;
        resultat = (resultat << 6) |
            (static_cast<unsigned char>(texte[position + 1]) & 0x3F);
        position += 2;
        return resultat;
    }

    if ((premier & 0xF0) == 0xE0 && position + 2 < texte.size()) {
        unsigned int resultat = premier & 0x0F;

        for (int i = 1; i <= 2; ++i) {
            resultat = (resultat << 6) |
                (static_cast<unsigned char>(texte[position + i]) & 0x3F);
        }

        position += 3;
        return resultat;
    }

    if ((premier & 0xF8) == 0xF0 && position + 3 < texte.size()) {
        unsigned int resultat = premier & 0x07;

        for (int i = 1; i <= 3; ++i) {
            resultat = (resultat << 6) |
                (static_cast<unsigned char>(texte[position + i]) & 0x3F);
        }

        position += 4;
        return resultat;
    }

    ++position;
    return premier;
}

// Ajouter un caractère Unicode dans une chaîne UTF-8.
void ajouterCodePoint(string& resultat, unsigned int code) {
    if (code < 0x80) {
        resultat += static_cast<char>(code);
    } else if (code < 0x800) {
        resultat += static_cast<char>(0xC0 | (code >> 6));
        resultat += static_cast<char>(0x80 | (code & 0x3F));
    } else if (code < 0x10000) {
        resultat += static_cast<char>(0xE0 | (code >> 12));
        resultat += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        resultat += static_cast<char>(0x80 | (code & 0x3F));
    } else {
        resultat += static_cast<char>(0xF0 | (code >> 18));
        resultat += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
        resultat += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        resultat += static_cast<char>(0x80 | (code & 0x3F));
    }
}

// Reconnaître les lettres et les chiffres.
bool estAlphanumerique(unsigned int code) {
    if ((code >= 'a' && code <= 'z') ||
        (code >= 'A' && code <= 'Z') ||
        (code >= '0' && code <= '9')) {
        return true;
    }

    return (code >= 0x00C0 && code <= 0x00D6) ||
           (code >= 0x00D8 && code <= 0x00F6) ||
           (code >= 0x00F8 && code <= 0x02AF) ||
           (code >= 0x1E00 && code <= 0x1EFF) ||
           (code >= 0x2C60 && code <= 0x2C7F) ||
           (code >= 0xA640 && code <= 0xA69F);
}
// Mettre les lettres en minuscules.
unsigned int enMinuscule(unsigned int code) {
    if (code >= 'A' && code <= 'Z') {
        return code + 32;
    }

    if ((code >= 0x00C0 && code <= 0x00D6) ||
        (code >= 0x00D8 && code <= 0x00DE)) {
        return code + 32;
    }

    if (code == 0x0178) {
        return 0x00FF;
    }

    if (code == 0x0152) {
        return 0x0153;
    }

    if (code >= 0x0100 && code <= 0x017F &&
        code != 0x0130 && code != 0x0131) {
        if (code % 2 == 0) {
            return code + 1;
        }
    }

    return code;
}

// Transformer un mot en minuscules.
string normaliser(const string& mot) {
    string resultat;
    size_t position = 0;

    while (position < mot.size()) {
        unsigned int code = lireCodePoint(mot, position);
        ajouterCodePoint(resultat, enMinuscule(code));
    }

    return resultat;
}

// Vérifier si une ligne ne contient que des espaces.
bool ligneVide(const string& ligne) {
    for (unsigned char caractere : ligne) {
        if (caractere != ' ' && caractere != '\t' &&
            caractere != '\r' && caractere != '\n' &&
            caractere != '\v' && caractere != '\f') {
            return false;
        }
    }

    return true;
}

// Découper une ligne en mots entiers.
vector<string> decouperMots(const string& ligne) {
    vector<string> mots;
    string mot;
    size_t position = 0;

    while (position < ligne.size()) {
        unsigned int code = lireCodePoint(ligne, position);

        if (estAlphanumerique(code)) {
            ajouterCodePoint(mot, enMinuscule(code));
        } else {
            if (!mot.empty()) {
                mots.push_back(mot);
                mot.clear();
            }
        }
    }

    if (!mot.empty()) {
        mots.push_back(mot);
    }

    return mots;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const unordered_set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    const unordered_set<string> promesses = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    const unordered_set<string> jargon = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler",
        "pointeur", "mémoire", "bibliothèque", "shader"
    };

    int nombreLignes = 0;
    int nombreExcuses = 0;
    int nombrePromesses = 0;
    int nombreJargons = 0;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligneVide(ligne)) {
            continue;
        }

        ++nombreLignes;

        vector<string> mots = decouperMots(ligne);

        bool aExcuse = false;
        bool aPromesse = false;
        bool aJargon = false;

        for (const string& mot : mots) {
            if (excuses.find(mot) != excuses.end()) {
                aExcuse = true;
            }

            if (promesses.find(mot) != promesses.end()) {
                aPromesse = true;
            }

            if (jargon.find(mot) != jargon.end()) {
                aJargon = true;
            }

            if (mot.size() == 4 &&
                mot[0] == '2' &&
                mot[1] == '0' &&
                mot[2] >= '0' && mot[2] <= '9' &&
                mot[3] >= '0' && mot[3] <= '9') {
                aPromesse = true;
            }
        }

        if (aExcuse) {
            ++nombreExcuses;
        }

        if (aPromesse) {
            ++nombrePromesses;
        }

        if (aJargon) {
            ++nombreJargons;
        }

        cout << nombreLignes;

        if (!aExcuse && !aPromesse && !aJargon) {
            cout << " OK";
        } else {
            if (aExcuse) {
                cout << " EXCUSE";
            }

            if (aPromesse) {
                cout << " PROMESSE";
            }

            if (aJargon) {
                cout << " JARGON";
            }
        }

        cout << '\n';
    }

    cout << "LIGNES " << nombreLignes << '\n';
    cout << "EXCUSES " << nombreExcuses << '\n';
    cout << "PROMESSES " << nombrePromesses << '\n';
    cout << "JARGONS " << nombreJargons << '\n';

    bool longueurOK = nombreLignes <= 20;

    cout << "LONGUEUR "
         << (longueurOK ? "OK" : "TROP_LONG") << '\n';

    string verdict;

    if (nombreLignes == 0) {
        verdict = "VIDE";
    } else if (nombreExcuses == 0 &&
               nombrePromesses == 0 &&
               nombreJargons == 0 &&
               longueurOK) {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }

    cout << "VERDICT " << verdict << '\n';

    return 0;
}