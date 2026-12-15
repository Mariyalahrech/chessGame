// Fichier       : CaseCliquable.h
// Description   : Déclaration de la classe CaseCliquable, une étiquette QLabel personnalisée
//                 qui émet un signal lorsqu’elle est cliquée. Utilisée pour représenter chaque 
//                 case de l’échiquier dans l’interface graphique du jeu d’échecs.
//                 Permet la détection des clics utilisateur sur les cases de l’échiquier afin 
//                 de gérer l’interaction avec les pièces du jeu.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025


#pragma once

#include <QLabel>
#include <QWidget>
#include <QMouseEvent>

class CaseCliquable : public QLabel {
    Q_OBJECT

public:
    explicit CaseCliquable(QWidget* parent = nullptr) : QLabel(parent) {}

signals:
    void clic();

protected:
    void mousePressEvent(QMouseEvent* evenement) override {
        emit clic();
        QLabel::mousePressEvent(evenement);
    }
};
