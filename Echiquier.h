// Fichier       : Echiquier.h
// Description   : Déclaration de la classe Echiquier permettant de placer, lire et retirer 
//                 des pièces sur l’échiquier en utilisant une structure map.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#pragma once

#include <map>
#include <memory>
#include <utility>
#include "Pieces.h"

    namespace modele {

        using Position = std::pair<int, int>;

        class Echiquier {
        public:
            void placerPiece(Position pos, std::shared_ptr<Piece> piece) {
                cases_[pos] = piece;
            }
            std::shared_ptr<Piece> lirePiece(Position pos) const {
                auto it = cases_.find(pos);
                if (it != cases_.end()) {
                    return it->second;
                }
                return nullptr;
            }


            void retirerPiece(Position pos) {
                cases_.erase(pos);
            }

        private:
            std::map<Position, std::shared_ptr<Piece>> cases_;
        };

    } // namespace modele
