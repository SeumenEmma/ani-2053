#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    string ligne;

    uint64_t sommets = 0;
    uint64_t uv = 0;
    uint64_t normales = 0;
    uint64_t faces = 0;
    uint64_t triangles = 0;

    bool uvUtilisees = false;

    vector<string> objets;

    while (getline(cin, ligne)) {
        istringstream iss(ligne);

        string type;
        iss >> type;

        if (type == "v") {
            sommets++;
        }
        else if (type == "vt") {
            uv++;
        }
        else if (type == "vn") {
            normales++;
        }
        else if (type == "o") {
            string nom;
            if (iss >> nom) {
                objets.push_back(nom);
            }
        }
        else if (type == "f") {
            faces++;

            uint64_t coins = 0;
            string coin;

            while (iss >> coin) {
                coins++;

                size_t slash = coin.find('/');

                if (slash != string::npos &&
                    slash + 1 < coin.size() &&
                    coin[slash + 1] != '/') {
                    uvUtilisees = true;
                }
            }

            if (coins >= 3) {
                triangles += coins - 2;
            }
        }
    }

    cout << "SOMMETS " << sommets << '\n';
    cout << "UV " << uv << '\n';
    cout << "NORMALES " << normales << '\n';
    cout << "FACES " << faces << '\n';
    cout << "TRIANGLES " << triangles << '\n';

    cout << "UV_UTILISEES "
         << (uvUtilisees ? "OUI" : "NON") << '\n';

    cout << "OBJETS " << objets.size();

    for (const string& nom : objets) {
        cout << " " << nom;
    }

    cout << '\n';

    return 0;
}