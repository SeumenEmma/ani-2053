#include "NkRefAutosave.h"

#include <cstdio>
#include <cstring>

int g_testCount = 0;
int g_failureCount = 0;

// Affiche le résultat d'un test.
void Check(bool condition, const char* description) {

    ++g_testCount;

    if (condition) {
        std::printf("%d. %s OK\n", g_testCount, description);
    }
    else {
        std::printf("%d. %s ECHEC\n", g_testCount, description);
        ++g_failureCount;
    }
}

int main() {

    // TEST 1 :
    // Sans modification, aucune sauvegarde même après une heure.
    {
        nkref::NkRefAutosave autosave;

        Check(
            !autosave.Tick(3600.0f),
            "Sans modification, aucune sauvegarde en une heure"
        );
    }

    // TEST 2 :
    // Une modification ne doit pas être sauvegardée avant l'intervalle.
    {
        nkref::NkRefAutosave autosave;

        autosave.Touch();

        Check(
            !autosave.Tick(59.0f),
            "Modification non sauvegardee avant l'intervalle"
        );
    }

    // TEST 3 :
    // Une modification doit être sauvegardée lorsque l'intervalle est atteint.
    {
        nkref::NkRefAutosave autosave;

        autosave.Touch();

        Check(
            autosave.Tick(60.0f),
            "Modification sauvegardee a l'intervalle"
        );
    }

    // TEST 4 :
    // Après une sauvegarde, aucune nouvelle sauvegarde sans modification.
    {
        nkref::NkRefAutosave autosave;

        autosave.Touch();
        autosave.Tick(60.0f);
        autosave.Saved();

        Check(
            !autosave.Tick(60.0f),
            "Aucune nouvelle sauvegarde sans modification"
        );
    }

    // TEST 5 :
    // Après une longue attente, une modification doit être sauvegardée
    // immédiatement.
    {
        nkref::NkRefAutosave autosave;

        autosave.Tick(120.0f);
        autosave.Touch();

        Check(
            autosave.Tick(0.0f),
            "Modification sauvegardee immediatement apres longue attente"
        );
    }

    // TEST 6 :
    // Saved() annule une sauvegarde qui était en attente.
    {
        nkref::NkRefAutosave autosave;

        autosave.Touch();
        autosave.Tick(30.0f);
        autosave.Saved();

        Check(
            !autosave.Tick(30.0f),
            "Saved annule une sauvegarde en attente"
        );
    }

    // TEST 7 :
    // Le chemin de secours doit être différent du document original.
    {
        nkentseu::NkString documentPath("planche.nkref");

        nkentseu::NkString backupPath =
            nkref::NkRefAutosave::BackupPath(documentPath);

        Check(
            backupPath != documentPath,
            "Le secours est different du document original"
        );
    }

    // TEST 8 :
    // Le chemin de secours doit commencer par le chemin du document.
    {
        nkentseu::NkString documentPath(
            "C:/docs/planche.nkref"
        );

        nkentseu::NkString backupPath =
            nkref::NkRefAutosave::BackupPath(documentPath);

        Check(
            std::strncmp(
                backupPath.CStr(),
                documentPath.CStr(),
                std::strlen(documentPath.CStr())
            ) == 0,
            "Le secours commence par le chemin du document"
        );
    }

    // TEST 9 :
    // Une planche sans nom doit quand même avoir un chemin de secours.
    {
        nkentseu::NkString documentPath("");

        nkentseu::NkString backupPath =
            nkref::NkRefAutosave::BackupPath(documentPath);

        Check(
            backupPath == "planche-sans-nom.nkref.auto",
            "Une planche sans nom possede un chemin de secours"
        );
    }

    // TEST 10 :
    // Un temps négatif ne doit pas diminuer le temps accumulé.
    {
        nkref::NkRefAutosave autosave;

        autosave.Touch();

        bool beforeNegativeTime = autosave.Tick(59.0f);
        bool afterNegativeTime = autosave.Tick(-10.0f);
        bool atInterval = autosave.Tick(1.0f);

        Check(
            !beforeNegativeTime &&
            !afterNegativeTime &&
            atInterval,
            "Un temps negatif ne fait pas reculer le compteur"
        );
    }

    // Résultat final.
    if (g_failureCount == 0) {
        std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
    }

    std::printf("%d TEST(S) EN ECHEC SUR %d\n",
                g_failureCount,
                g_testCount);

    return 1;
}