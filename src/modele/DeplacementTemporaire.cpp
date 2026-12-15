// Fichier       : DeplacementTemporaire.cpp
// Description   : Implémentation de la classe RAII DeplacementTemporaire, permettant 
//                 de déplacer temporairement une pièce sur l’échiquier et de la 
//                 remettre à sa position d’origine à la destruction.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025



#include "DeplacementTemporaire.h"
#include "Echiquier.h"

namespace modele {

    DeplacementTemporaire::DeplacementTemporaire( Echiquier& echiquier, std::pair<int, int> source, std::pair<int, int> destination)
        : echiquier_(echiquier), source_(source), destination_(destination),pieceDeplacee_(echiquier.lirePiece(source)), pieceEcrasee_(echiquier.lirePiece(destination))
    {
        echiquier_.retirerPiece(source_);
        echiquier_.retirerPiece(destination_);
        if (pieceDeplacee_) {
            echiquier_.placerPiece(destination_, pieceDeplacee_);
        }
    }

    DeplacementTemporaire::~DeplacementTemporaire() {
        echiquier_.retirerPiece(destination_);

        if (pieceDeplacee_) {
            echiquier_.placerPiece(source_, pieceDeplacee_);
        }

        if (pieceEcrasee_) {
            echiquier_.placerPiece(destination_, pieceEcrasee_);
        }
    }

}
