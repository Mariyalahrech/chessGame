#pragma once

#include <QtWidgets/QMainWindow>
#include <QLabel>
#include "ui_ProjetJeuxEchecs.h"
#include "Echiquier.h"
#include "CaseCliquable.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ProjetJeuxEchecsClass; };
QT_END_NAMESPACE

namespace interface {

    enum class PromotionChoix { Dame, Tour, Fou, Cavalier };

    class ProjetJeuxEchecs : public QMainWindow
    {
        Q_OBJECT

    public:
        ProjetJeuxEchecs(QWidget* parent = nullptr);
        ~ProjetJeuxEchecs();

    protected:
        bool eventFilter(QObject* watched, QEvent* event) override;

    private slots:
        void commencerPartie();

    private:
        Ui::ProjetJeuxEchecsClass* ui;
        CaseCliquable* cases[8][8];
        modele::Echiquier echiquier_;

        bool estTourDuBlanc_ = true;
        bool selectionActive_ = false;
        modele::Position positionSelectionnee_;

        void initialiserEchiquier();
        void afficherPiece(QLabel* caseEchiquier, modele::Position pos);
        void gererClicCase(int ligne, int colonne);
        bool mouvementPossible(modele::Position source, modele::Position dest, bool forSurvol = false);
        void afficherDeplacementsPossibles(modele::Position source);
        void surlignerSurvolPossible(int ligne, int colonne);
        void verifierEchecEtMat();
        void repositionnerPieces();
        PromotionChoix demanderPromotion(modele::Couleur couleur);
    };

} // namespace interface
