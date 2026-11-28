#pragma once

#include <NKCore/NkTypes.h>
#include <NKContainers/String/NkString.h>

namespace nkref {

class NkRefAutosave {
public:

    // Marque la planche comme modifiée.
    void Touch() noexcept {
        m_modified = true;
    }

    // Met à jour le temps écoulé et indique si une sauvegarde est nécessaire.
    bool Tick(nkentseu::float32 dt) noexcept {

        // Un temps négatif ne doit pas faire reculer le compteur.
        if (dt > 0.0f) {
            m_elapsedSeconds += dt;
        }

        // Une sauvegarde est nécessaire uniquement si la planche
        // a été modifiée et si l'intervalle est atteint.
        return m_modified &&
               m_elapsedSeconds >= kSaveIntervalSeconds;
    }

    // Confirme que la sauvegarde a été effectuée.
    void Saved() noexcept {
        m_modified = false;
        m_elapsedSeconds = 0.0f;
    }

    // Construit le chemin du fichier de secours.
    static nkentseu::NkString BackupPath(
        const nkentseu::NkString& documentPath) {

        // Cas d'une planche sans nom.
        if (documentPath.CStr()[0] == '\0') {
            return nkentseu::NkString(
                "planche-sans-nom.nkref.auto"
            );
        }

        // Le fichier de secours est placé à côté du document.
        nkentseu::NkString backupPath(documentPath);
        backupPath.Append(".auto");

        return backupPath;
    }

private:

    // Intervalle minimal entre deux sauvegardes.
    static constexpr nkentseu::float32 kSaveIntervalSeconds = 60.0f;

    // Temps écoulé depuis la dernière sauvegarde.
    nkentseu::float32 m_elapsedSeconds = 0.0f;

    // Indique si la planche a été modifiée.
    bool m_modified = false;
};

}