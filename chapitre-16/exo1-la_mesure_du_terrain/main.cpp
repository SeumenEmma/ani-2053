#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
    vector<int> inclus;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_map<string, int> indices;

    vector<string> lieux;
    unordered_map<string, long long> totalLieu;

    long long total = 0;

    for (int i = 0; i < n; ++i) {
        cin >> fichiers[i].nom
            >> fichiers[i].lieu
            >> fichiers[i].lignes;

        indices[fichiers[i].nom] = i;

        if (totalLieu.find(fichiers[i].lieu) == totalLieu.end()) {
            lieux.push_back(fichiers[i].lieu);
            totalLieu[fichiers[i].lieu] = 0;
        }

        totalLieu[fichiers[i].lieu] += fichiers[i].lignes;
        total += fichiers[i].lignes;
    }

    int m;
    cin >> m;

    vector<int> degreEntrant(n, 0);

    for (int i = 0; i < m; ++i) {
        string a, b;
        cin >> a >> b;

        int u = indices[a];
        int v = indices[b];

        fichiers[u].inclus.push_back(v);
        degreEntrant[v]++;
    }

    vector<int> entrees;

    for (int i = 0; i < n; ++i) {
        if (degreEntrant[i] == 0) {
            entrees.push_back(i);
        }
    }

    long long entreesTotal = 0;
    long long meilleurAvec = -1;
    string commencerPar = "AUCUN";

    for (int id : entrees) {
        long long seul = fichiers[id].lignes;
        long long avec = 0;

        unordered_set<int> visites;
        vector<int> pile;
        pile.push_back(id);

        while (!pile.empty()) {
            int courant = pile.back();
            pile.pop_back();

            if (visites.count(courant)) {
                continue;
            }

            visites.insert(courant);
            avec += fichiers[courant].lignes;

            for (int suivant : fichiers[courant].inclus) {
                if (!visites.count(suivant)) {
                    pile.push_back(suivant);
                }
            }
        }

        entreesTotal += seul;

        cout << fichiers[id].nom
             << " SEUL " << seul
             << " AVEC " << avec << '\n';

        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            commencerPar = fichiers[id].nom;
        }
    }

    for (const string& lieu : lieux) {
        cout << "LIEU " << lieu << " "
             << totalLieu[lieu] << '\n';
    }

    long long cachees = total - entreesTotal;

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entreesTotal << '\n';
    cout << "CACHEES " << cachees << '\n';
    cout << "COMMENCER_PAR " << commencerPar << '\n';

    long long part = 0;

    if (meilleurAvec > 0 && total > 0) {
        part = (100 * meilleurAvec) / total;
    }

    cout << "PART " << part << '\n';

    return 0;
}