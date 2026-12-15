// Fichier       : Pieces.cpp
// Description   : Implémentation des méthodes des classes Piece, Roi, Tour, Fou, Cavalier, Dame et Pion.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025

#include "Pieces.h"
#include <cmath>

using namespace std;

namespace modele {

    // --- Piece ---
    Piece::Piece(Couleur couleur) : couleur_(couleur) {}

    Couleur Piece::getCouleur() const {
        return couleur_;
    }

    bool Piece::estDansLesBornes(int x, int y) const {
        return x >= 0 && x <= 7 && y >= 0 && y <= 7;
    }

    bool Piece::positionValide(pair<int, int> depart, pair<int, int> arrive) const {
        return estDansLesBornes(depart.first, depart.second) &&
            estDansLesBornes(arrive.first, arrive.second) &&
            depart != arrive;
    }

    // --- Roi ---
    int Roi::compteur_ = 0;

    Roi::Roi(Couleur couleur) : Piece(couleur) {
        if (++compteur_ > 2) {
            --compteur_;
            throw TropDeRoisException();
        }
    }

    Roi::~Roi() {
        --compteur_;
    }

    bool Roi::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int dx = a.first - d.first;
        int dy = a.second - d.second;
        return abs(dx) <= 1 && abs(dy) <= 1;
    }

    string Roi::nom() const {
        return "Roi";
    }

    // --- Tour ---
    Tour::Tour(Couleur couleur) : Piece(couleur) {}

    bool Tour::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int dx = a.first - d.first;
        int dy = a.second - d.second;
        return (dx == 0 || dy == 0);
    }

    string Tour::nom() const {
        return "Tour";
    }

    // --- Fou ---
    Fou::Fou(Couleur couleur) : Piece(couleur) {}

    bool Fou::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int dx = abs(a.first - d.first);
        int dy = abs(a.second - d.second);
        return dx == dy;
    }

    string Fou::nom() const {
        return "Fou";
    }

    // --- Cavalier ---
    Cavalier::Cavalier(Couleur couleur) : Piece(couleur) {}

    bool Cavalier::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int dx = abs(a.first - d.first);
        int dy = abs(a.second - d.second);
        return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
    }

    string Cavalier::nom() const {
        return "Cavalier";
    }

    // --- Dame ---
    Dame::Dame(Couleur couleur) : Piece(couleur) {}

    bool Dame::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int dx = abs(a.first - d.first);
        int dy = abs(a.second - d.second);
        return (dx == dy) || (dx == 0 || dy == 0);
    }

    string Dame::nom() const {
        return "Dame";
    }

    // --- Pion ---
    Pion::Pion(Couleur couleur) : Piece(couleur) {}

    bool Pion::mouvementValide(pair<int, int> d, pair<int, int> a) const {
        if (!positionValide(d, a)) return false;
        int direction = (couleur_ == Couleur::Blanc) ? -1 : 1;
        int dx = a.first - d.first;
        int dy = abs(a.second - d.second);

        bool avance = dy == 0 && dx == direction;
        bool doubleAvance = dy == 0 && dx == 2 * direction && ((couleur_ == Couleur::Blanc && d.first == 6) || (couleur_ == Couleur::Noir && d.first == 1));
        bool capture = dy == 1 && dx == direction;

        return avance || doubleAvance || capture;
    }

    string Pion::nom() const {
        return "Pion";
    }

} 
