#include "NkRefHistorique.h"
#include <iostream>

using namespace nkref;

bool Egal(float a, float b) {
    return a == b;
}

int main() {
    int reussis = 0;

    auto verifier = [&](int numero, bool condition, const char* description) {
        std::cout << numero << ". " << description
                  << (condition ? " : OK" : " : ECHEC") << '\n';

        if (condition)
            ++reussis;
    };

    // TEST 1 : aucun undo au départ
    {
        NkRefBoard board;
        NkRefHistorique historique;

        verifier(1, !historique.PeutAnnuler(),
                 "Aucune annulation au depart");
    }

    // TEST 2 : mémoriser avant une suppression
    // TEST 3 : annuler la suppression
    // TEST 4 : refaire la suppression
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({10.0f, 20.0f}, 64, 64, NkString("image.png"));
        board.Select(0, false);

        historique.Avant(board, 1);

        NkVector<int32> removed;
        board.RemoveSelected(removed);
        historique.FinDuGeste();

        verifier(2, board.items.Empty(),
                 "Suppression de l'element");

        historique.Annuler(board);

        verifier(3, board.items.Size() == 1 &&
                    Egal(board.items[0].pos.x, 10.0f) &&
                    Egal(board.items[0].pos.y, 20.0f) &&
                    board.active == 0,
                 "Annulation de la suppression");

        historique.Refaire(board);

        verifier(4, board.items.Empty(),
                 "Retablissement de la suppression");
    }

    // TEST 5 : une annulation permet un redo
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({0.0f, 0.0f}, 32, 32, NkString("a.png"));

        historique.Avant(board, 10);
        board.items[0].pos.x = 5.0f;
        historique.FinDuGeste();

        historique.Annuler(board);

        verifier(5, historique.PeutRefaire(),
                 "Un futur est disponible apres annulation");
    }

    // TEST 6 : une nouvelle action efface le futur
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({0.0f, 0.0f}, 32, 32, NkString("a.png"));

        historique.Avant(board, 20);
        board.items[0].pos.x = 5.0f;
        historique.FinDuGeste();

        historique.Annuler(board);

        historique.Avant(board, 21);
        board.items[0].pos.y = 8.0f;
        historique.FinDuGeste();

        verifier(6, !historique.PeutRefaire(),
                 "Une nouvelle action efface le futur");
    }

    // TEST 7 et 8 : un glissement de 100 mouvements
    // ne doit demander qu'une seule annulation.
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({0.0f, 0.0f}, 32, 32, NkString("a.png"));
        board.Select(0, false);

        historique.Avant(board, 30);

        for (int i = 0; i < 100; ++i) {
            historique.Avant(board, 30);
            board.MoveSelected({1.0f, 0.0f});
        }

        historique.FinDuGeste();

        bool uneSeuleAnnulation = true;

        historique.Annuler(board);

        uneSeuleAnnulation =
            Egal(board.items[0].pos.x, 0.0f) &&
            !historique.PeutAnnuler();

        verifier(7, uneSeuleAnnulation,
                 "Cent mouvements forment une seule action");

        verifier(8, Egal(board.items[0].pos.x, 0.0f),
                 "Retour a la position initiale");
    }

    // TEST 9 : deux gestes différents demandent deux annulations
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({0.0f, 0.0f}, 32, 32, NkString("a.png"));
        board.Select(0, false);

        historique.Avant(board, 40);
        board.MoveSelected({5.0f, 0.0f});
        historique.FinDuGeste();

        historique.Avant(board, 41);
        board.MoveSelected({5.0f, 0.0f});
        historique.FinDuGeste();

        historique.Annuler(board);
        bool premierRetour = Egal(board.items[0].pos.x, 5.0f);

        historique.Annuler(board);
        bool deuxiemeRetour = Egal(board.items[0].pos.x, 0.0f);

        verifier(9, premierRetour && deuxiemeRetour,
                 "Deux gestes necessitent deux annulations");
    }

    // TEST 10 : limite de profondeur
    {
        NkRefBoard board;
        NkRefHistorique historique(2);

        board.AddItem({0.0f, 0.0f}, 32, 32, NkString("a.png"));
        board.Select(0, false);

        for (uint32 geste = 50; geste < 53; ++geste) {
            historique.Avant(board, geste);
            board.MoveSelected({1.0f, 0.0f});
            historique.FinDuGeste();
        }

        historique.Annuler(board);
        historique.Annuler(board);

        verifier(10, Egal(board.items[0].pos.x, 1.0f) &&
                     !historique.PeutAnnuler(),
                 "La profondeur maximale est respectee");
    }

    // TEST 11 : annuler puis refaire restaure le meme etat
    {
        NkRefBoard board;
        NkRefHistorique historique;

        board.AddItem({2.0f, 3.0f}, 64, 64, NkString("image.png"));
        board.Select(0, false);

        historique.Avant(board, 60);

        board.items[0].pos = {15.0f, 25.0f};
        board.items[0].scale = 2.0f;
        board.items[0].rotationDeg = 45.0f;
        board.items[0].opacity = 0.5f;
        board.items[0].mirrorX = true;
        board.items[0].selected = true;
        historique.FinDuGeste();

        const NkRefItem attendu = board.items[0];
        const int32 activeAttendu = board.active;

        historique.Annuler(board);
        historique.Refaire(board);

        const NkRefItem obtenu = board.items[0];

        bool identique =
            obtenu.id == attendu.id &&
            Egal(obtenu.pos.x, attendu.pos.x) &&
            Egal(obtenu.pos.y, attendu.pos.y) &&
            Egal(obtenu.scale, attendu.scale) &&
            Egal(obtenu.rotationDeg, attendu.rotationDeg) &&
            Egal(obtenu.opacity, attendu.opacity) &&
            obtenu.mirrorX == attendu.mirrorX &&
            obtenu.mirrorY == attendu.mirrorY &&
            obtenu.selected == attendu.selected &&
            obtenu.texW == attendu.texW &&
            obtenu.texH == attendu.texH &&
            board.active == activeAttendu;

        verifier(11, identique,
                 "Annuler puis refaire restaure le meme etat");
    }

    std::cout << "\n" << reussis << "/11 tests reussis\n";

    if (reussis == 11)
        std::cout << "TOUS LES TESTS PASSENT\n";
    else
        std::cout << "CERTAINS TESTS ONT ECHOUE\n";

    return reussis == 11 ? 0 : 1;
}