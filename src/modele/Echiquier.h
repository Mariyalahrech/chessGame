// Fichier       : Echiquier.h
// Description   : Déclaration de la classe Echiquier permettant de placer, lire, déplacer et retirer 
//                 des pièces sur un échiquier virtuel en utilisant une structure map. 
//                 La classe contient également une méthode pour détecter si un roi est en situation d’échec.
//                 Fournir une structure de données centrale pour le modèle du jeu d’échecs,
//                 en séparant la logique du jeu de l’interface graphique.
//                 Le modèle est utilisé par la classe d’interface graphique (ProjetJeuxEchecs) pour gérer 
//                 les déplacements, vérifier la validité des mouvements et simuler les positions.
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
        bool estEnEchec(Couleur couleur) const;
        void placerPiece(Position pos, std::shared_ptr<Piece> piece);
        std::shared_ptr<Piece> lirePiece(Position pos) const;
        bool deplacerPiece(Position source, Position destination);
        void retirerPiece(Position pos);
        bool cheminBloque(Position source, Position destination) const;

    private:
        std::map<Position, std::shared_ptr<Piece>> cases_;
    };

} // namespace modele
