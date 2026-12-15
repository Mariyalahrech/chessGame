// Fichier       : Echiquier.cpp
// Description   : Implémentation de la classe Echiquier permettant de placer, lire et retirer 
//                 des pièces sur l’échiquier en utilisant une structure map.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025

#include "Echiquier.h"
#include <cmath>

namespace modele {

    bool Echiquier::estEnEchec(Couleur couleur) const {
        Position posRoi = { -1, -1 };

        for (const auto& [pos, piece] : cases_) {
            if (piece->getCouleur() == couleur && piece->nom() == "Roi") {
                posRoi = pos;
                break;
            }
        }

        if (posRoi == Position{ -1, -1 })
            return false;

        for (const auto& [pos, piece] : cases_) {
            if (piece->getCouleur() == couleur)
                continue;

            if (!piece->mouvementValide(pos, posRoi))
                continue;

            if (piece->nom().starts_with("Pion")) {
                int dx = posRoi.first - pos.first;
                int dy = posRoi.second - pos.second;
                if (std::abs(dx) != 1 || std::abs(dy) != 1)
                    continue;
            }

            if (!piece->nom().starts_with("Cavalier") && cheminBloque(pos, posRoi))
                continue;

            return true;
        }

        return false;
    }


    bool Echiquier::cheminBloque(Position source, Position destination) const {
        int dx = destination.first - source.first;
        int dy = destination.second - source.second;

        int stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
        int stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);

        int x = source.first + stepX;
        int y = source.second + stepY;

        while (x != destination.first || y != destination.second) {
            if (lirePiece({ x, y }) != nullptr)
                return true;
            x += stepX;
            y += stepY;
        }

        return false;
    }

    void Echiquier::placerPiece(Position pos, std::shared_ptr<Piece> piece) {
        cases_[pos] = piece;
    }

    std::shared_ptr<Piece> Echiquier::lirePiece(Position pos) const {
        auto it = cases_.find(pos);
        if (it != cases_.end()) {
            return it->second;
        }
        return nullptr;
    }

    bool Echiquier::deplacerPiece(Position source, Position destination) {
        auto piece = lirePiece(source);
        auto cible = lirePiece(destination);

        if (!piece)
            return false;

        if (cible && cible->getCouleur() == piece->getCouleur())
            return false;

        if (!piece->mouvementValide(source, destination))
            return false;

        if (!piece->nom().starts_with("Cavalier") && cheminBloque(source, destination))
            return false;

        // Spécial pour les pions : ne peuvent capturer que en diagonale
        if (piece->nom().starts_with("Pion")) {
            int dx = destination.first - source.first;
            int dy = std::abs(destination.second - source.second);

            if (cible) {
                // capture autorisée uniquement si déplacement diagonal
                if (!(std::abs(dx) == 1 && dy == 1))
                    return false;
            }
            else {
                // avancer sans capturer : uniquement tout droit (pas en diagonale)
                if (dy != 0)
                    return false;
            }
        }

        retirerPiece(destination);
        retirerPiece(source);
        placerPiece(destination, piece);
        return true;
    }

    void Echiquier::retirerPiece(Position pos) {
        cases_.erase(pos);
    }

}
