// Fichier       : Exceptions.h
// Description   : Déclaration de la classe d'exception TropDeRoisException, lancée
//                 lorsqu’un dépassement du nombre maximal de rois est détecté.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025



#pragma once
#include <stdexcept>

namespace modele {


	class TropDeRoisException : public std::logic_error {

	public:

		TropDeRoisException() : std::logic_error("Impossible d'avoir plus de deux rois sur l’échiquier.") {}

};

}


