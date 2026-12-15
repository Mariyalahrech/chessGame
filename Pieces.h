// Fichier       : Pieces.h
// Description   : Contient la classe abstraite Piece et ses dérivés : Roi, Tour et Fou.
//                 Chaque pièce implémente sa propre logique de déplacement. Le Roi est
//                 limité à deux instances via une variable de classe et une exception.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#pragma once

#include <string>
#include <utility> 
#include "Exceptions.h"

namespace modele {
class Piece {

public:
    virtual ~Piece() = default;

    virtual bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const = 0;

    virtual std::string nom() const = 0;

protected:
    bool estDansLesBornes(int x, int y) const {
        return x >= 0 && x <= 7 && y >= 0 && y <= 7;
    }

    bool positionValide(std::pair<int, int> depart, std::pair<int, int> arrive) const {
        return estDansLesBornes(depart.first, depart.second) &&
            estDansLesBornes(arrive.first, arrive.second) &&
            depart != arrive;
    }
};




class Roi : public Piece {
public :

    Roi() {
        if (++compteur_ > 2) {
            --compteur_;
            throw TropDeRoisException();
        }
    }

    ~Roi() override {
        --compteur_;
    }

    bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override {

        if (!positionValide(positionDepart, positionArrive)) {
            return false;
        }

        int dx = positionArrive.first - positionDepart.first;
        int dy = positionArrive.second - positionDepart.second;

        return (std::abs(dx) <= 1 && std::abs(dy) <= 1);

    }

    std::string nom() const override {
        return "Roi";
    }

private :
    static inline int compteur_ = 0;

};




class Tour : public Piece {
public :

    bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override {

        if (!positionValide(positionDepart, positionArrive)) {
            return false;
        }

        int dx = positionArrive.first - positionDepart.first;
        int dy = positionArrive.second - positionDepart.second;


        return ((dx != 0 && dy == 0) || (dy != 0 && dx == 0));

    }

    std::string nom() const override {
        return "Tour";
    }
};




class Fou : public Piece {
public :

    bool mouvementValide(std::pair<int, int> positionDepart, std::pair<int, int> positionArrive) const override {

        if (!positionValide(positionDepart, positionArrive)) {
            return false;
        }

        int dx = positionArrive.first - positionDepart.first;
        int dy = positionArrive.second - positionDepart.second;


        return (std::abs(dx) == std::abs(dy));

    }



    std::string nom() const override {
        return "Fou";
    }



};

} 