// Fichier       : ProjetJeuxEchecs.cpp
// Description   : Implémentation de la classe Qt ProjetJeuxEchecs représentant 
//                 l’interface graphique du jeu d’échecs. Contient également la 
//                 gestion de l’exception TropDeRoisException via une boîte de message Qt.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#include "ProjetJeuxEchecs.h"
#include <QMessageBox>
#include "Pieces.h"
#include "Exceptions.h"


namespace interface {

    ProjetJeuxEchecs::ProjetJeuxEchecs(QWidget* parent)
        : QMainWindow(parent)
        , ui(new Ui::ProjetJeuxEchecsClass())
    {
        ui->setupUi(this);

        try {
            auto roi1 = std::make_shared<modele::Roi>();
            auto roi2 = std::make_shared<modele::Roi>();
            auto roi3 = std::make_shared<modele::Roi>();
        }
        catch (const modele::TropDeRoisException& e) {
            QMessageBox::critical(this, "Erreur", e.what());
        }
    }

    ProjetJeuxEchecs::~ProjetJeuxEchecs()
    {
        delete ui;
    }

}
