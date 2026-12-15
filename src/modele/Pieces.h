// Fichier       : Pieces.h
// Description   : Contient la classe abstraite Piece et ses dérivés : Roi, Dame, Tour,
//                 Fou, Cavalier et Pion. Chaque pièce implémente sa propre logique de déplacement. Le Roi est
//                 limité à deux instances via une variable de classe et une exception.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025

#pragma once
#include <string>
#include <utility>
#include "Exceptions.h"

namespace modele {

    enum class Couleur { Blanc, Noir };

    class Piece {
    public:
        explicit Piece(Couleur couleur);
        virtual ~Piece() = default;

        virtual bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const = 0;
        virtual std::string nom() const = 0;

        Couleur getCouleur() const;

    protected:
        Couleur couleur_;

        bool estDansLesBornes(int x, int y) const;
        bool positionValide(std::pair<int, int> depart, std::pair<int, int> arrive) const;
    };

    class Roi : public Piece {
    public:
        Roi(Couleur couleur);
        ~Roi() override;

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;

    private:
        static int compteur_;
    };

    class Tour : public Piece {
    public:
        Tour(Couleur couleur);

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;
    };

    class Fou : public Piece {
    public:
        Fou(Couleur couleur);

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;
    };

    class Cavalier : public Piece {
    public:
        Cavalier(Couleur couleur);

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;
    };

    class Dame : public Piece {
    public:
        Dame(Couleur couleur);

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;
    };

    class Pion : public Piece {
    public:
        Pion(Couleur couleur);

        bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override;
        std::string nom() const override;
    };

}
