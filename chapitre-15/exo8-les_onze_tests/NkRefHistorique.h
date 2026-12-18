#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
private:
    struct Instantane {
        NkVector<NkRefItem> items;
        int32 active = -1;
    };

    NkVector<Instantane> mAnnulations;
    NkVector<Instantane> mRetablissements;

    usize mProfondeurMax;
    uint32 mDernierGeste = 0;

    void Restaurer(NkRefBoard& planche, const Instantane& instantane) {
        planche.items = instantane.items;
        planche.active = instantane.active;
    }

public:
    explicit NkRefHistorique(usize profondeurMax = 50)
        : mProfondeurMax(profondeurMax) {}

    void Avant(const NkRefBoard& planche, uint32 geste) {
        // Un même geste non nul ne crée qu'un instantané.
        if (geste != 0 && geste == mDernierGeste)
            return;

        Instantane instantane;
        instantane.items = planche.items;
        instantane.active = planche.active;

        // Une nouvelle action efface le futur.
        mRetablissements.Clear();

        if (mProfondeurMax > 0) {
            mAnnulations.PushBack(instantane);

            // Respecter la profondeur maximale.
            if (mAnnulations.Size() > mProfondeurMax)
                mAnnulations.RemoveAt(0);
        }

        mDernierGeste = geste;
    }

    void FinDuGeste() {
        mDernierGeste = 0;
    }

    bool PeutAnnuler() const {
        return !mAnnulations.Empty();
    }

    bool PeutRefaire() const {
        return !mRetablissements.Empty();
    }

    void Annuler(NkRefBoard& planche) {
        if (!PeutAnnuler())
            return;

        Instantane actuel;
        actuel.items = planche.items;
        actuel.active = planche.active;

        mRetablissements.PushBack(actuel);

        const usize dernier = mAnnulations.Size() - 1;
        Restaurer(planche, mAnnulations[dernier]);
        mAnnulations.RemoveAt(dernier);

        FinDuGeste();
    }

    void Refaire(NkRefBoard& planche) {
        if (!PeutRefaire())
            return;

        Instantane actuel;
        actuel.items = planche.items;
        actuel.active = planche.active;

        mAnnulations.PushBack(actuel);

        const usize dernier = mRetablissements.Size() - 1;
        Restaurer(planche, mRetablissements[dernier]);
        mRetablissements.RemoveAt(dernier);

        if (mAnnulations.Size() > mProfondeurMax)
            mAnnulations.RemoveAt(0);

        FinDuGeste();
    }

    void Vider() {
        mAnnulations.Clear();
        mRetablissements.Clear();
        FinDuGeste();
    }
};

}