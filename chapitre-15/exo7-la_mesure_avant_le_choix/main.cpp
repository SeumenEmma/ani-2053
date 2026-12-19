#include <iostream>
#include <iomanip>
#include <cstdint>

int main() {
    std::uint64_t taille;
    std::uint64_t profondeur;
    std::uint64_t budget;

    if (!(std::cin >> taille >> profondeur >> budget)) {
        return 0;
    }

    // Coût mémoire d'un élément dans l'historique.
    const std::uint64_t parElement = taille * profondeur;

    std::uint64_t nombrePlanches = 0;
    std::uint64_t nombreElements;

    while (std::cin >> nombreElements) {
        // Calcul du coût total sur 64 bits.
        const std::uint64_t cout =
            taille * nombreElements * profondeur;

        // Conversion en centièmes de mébioctet.
        // L'ajout de 524288 réalise l'arrondi moitié vers le haut.
        const std::uint64_t mioCentiemes =
            (cout * 100 + 524288) / 1048576;

        std::cout << nombreElements
                  << " COUT " << cout
                  << " MIO "
                  << mioCentiemes / 100 << '.'
                  << std::setw(2) << std::setfill('0')
                  << mioCentiemes % 100
                  << std::setfill(' ')
                  << " VERDICT "
                  << (cout <= budget ? "INSTANTANE" : "INVERSE")
                  << '\n';

        ++nombrePlanches;
    }

    std::cout << "PLANCHES " << nombrePlanches << '\n';
    std::cout << "PAR_ELEMENT " << parElement << '\n';
    std::cout << "SEUIL " << budget / parElement << '\n';

    return 0;
}