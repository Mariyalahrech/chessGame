// Fichier       : DeplacementTemporaire.h
// Description   : Déclaration de la classe RAII DeplacementTemporaire, permettant de 
//                 déplacer temporairement une pièce sur l’échiquier, puis de la remettre 
//                 automatiquement à sa position initiale à la destruction.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#pragma once

#include <memory>
#include <utility>

namespace modele {

    class Echiquier;
    class Piece;

    class DeplacementTemporaire {
    public:
        DeplacementTemporaire(Echiquier& echiquier,
            std::pair<int, int> source,
            std::pair<int, int> destination);
        ~DeplacementTemporaire();


    private:
        Echiquier& echiquier_;
        std::pair<int, int> source_;
        std::pair<int, int> destination_;
        std::shared_ptr<Piece> pieceDeplacee_;
        std::shared_ptr<Piece> pieceEcrasee_;
    };

}
