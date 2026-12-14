#include <iostream>
#include "Dames/NkDamesRegles.h"
using namespace nkentseu::jeux;

struct Resultat { int coups, blancs, noirs; NkDamesCamp gagnant; bool ok; };

Resultat jouerPartie() {
    NkDamesPartie p; int n = 0; bool refuse = false;
    NkDamesCamp g = NkDamesCamp::NK_BLANC;
    while (!p.EstTerminee(g) && n < 1000) {
        nkentseu::NkVector<NkDamesCoup> coups; p.CoupsLegaux(coups);
        if (coups.Size() == 0) break;
        if (!p.Jouer(coups[0])) { refuse = true; break; }
        ++n;
    }
    bool fini = p.EstTerminee(g);
    nkentseu::NkVector<NkDamesCoup> restants; p.CoupsLegaux(restants);
    bool ok = !refuse && fini && n <= 1000 && restants.Size() == 0 &&
              g != p.Trait();
    return {n, p.CompterPieces(NkDamesCamp::NK_BLANC),
            p.CompterPieces(NkDamesCamp::NK_NOIR), g, ok};
}

const char* nom(NkDamesCamp c) {
    return c == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR";
}

int main() {
    Resultat a = jouerPartie(), b = jouerPartie();
    bool identique = a.ok && b.ok && a.coups == b.coups &&
        a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant;
    std::cout << "partie : " << a.coups << " coups, blancs " << a.blancs
        << " pieces, noirs " << a.noirs << " pieces, gagnant "
        << nom(a.gagnant) << (a.ok ? " OK" : " ECHEC") << '\n';
    std::cout << "rejouee : " << (identique ? "identique OK" : "differente ECHEC") << '\n';
    if (identique) std::cout << "TOUS LES TESTS PASSENT\n";
    return identique ? 0 : 1;
}