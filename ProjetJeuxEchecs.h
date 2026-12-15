// Fichier       : ProjetJeuxEchecs.h
// Description   : Déclaration de la classe Qt ProjetJeuxEchecs représentant
//                 l’interface graphique principale du jeu d’échecs.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_ProjetJeuxEchecs.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ProjetJeuxEchecsClass; };
QT_END_NAMESPACE


namespace interface {

    class ProjetJeuxEchecs : public QMainWindow
    {
        Q_OBJECT

    public:
        ProjetJeuxEchecs(QWidget* parent = nullptr);
        ~ProjetJeuxEchecs();

    private:
        Ui::ProjetJeuxEchecsClass* ui;
    };

}