// Fichier       : ProjetJeuxEchecs.cpp
// Description   : Implémentation de l’interface graphique du jeu d’échecs utilisant Qt.
//                 Ce fichier gère l’affichage de l’échiquier, l’interaction par clic,
//                 l’affichage des pièces et la logique de déplacement incluant la
//                 vérification d’échec par simulation temporaire.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025

#include "ProjetJeuxEchecs.h"
#include "CaseCliquable.h"
#include <QMessageBox>
#include <QGridLayout>
#include <QPixmap>
#include "Pieces.h"
#include "Exceptions.h"
#include "DeplacementTemporaire.h"
#include <memory>
#include <typeinfo>

namespace interface {

    ProjetJeuxEchecs::ProjetJeuxEchecs(QWidget* parent)
        : QMainWindow(parent),
        ui(new Ui::ProjetJeuxEchecsClass())
    {
        ui->setupUi(this);

        initialiserEchiquier();
        connect(ui->boutonCommencer, &QPushButton::clicked,
            this, &ProjetJeuxEchecs::commencerPartie);

        ui->stackedWidget->setCurrentWidget(ui->pageMenu);
    }

    ProjetJeuxEchecs::~ProjetJeuxEchecs()
    {
        delete ui;
    }

    void ProjetJeuxEchecs::commencerPartie()
    {
        ui->stackedWidget->setCurrentWidget(ui->pageJeu);
        estTourDuBlanc_ = true;
        selectionActive_ = false;

        repositionnerPieces();
    }

    void ProjetJeuxEchecs::afficherPiece(QLabel* caseEchiquier, modele::Position pos)
    {
        auto piece = echiquier_.lirePiece(pos);

        caseEchiquier->setText("");
        caseEchiquier->setPixmap(QPixmap());

        if (!piece) return;

        QString couleurStr = (piece->getCouleur() == modele::Couleur::Blanc) ? "blanc" : "noir";
        QString nomFichier;

        if (typeid(*piece) == typeid(modele::Roi)) nomFichier = "Roi_" + couleurStr;
        else if (typeid(*piece) == typeid(modele::Dame)) nomFichier = "Dame_" + couleurStr;
        else if (typeid(*piece) == typeid(modele::Tour)) nomFichier = "Tour_" + couleurStr;
        else if (typeid(*piece) == typeid(modele::Fou)) nomFichier = "Fou_" + couleurStr;
        else if (typeid(*piece) == typeid(modele::Cavalier)) nomFichier = "Cavalier_" + couleurStr;
        else if (typeid(*piece) == typeid(modele::Pion)) nomFichier = "Pion_" + couleurStr;
        else return;

        QPixmap image(":/ressources/ressources/" + nomFichier + ".png");
        if (!image.isNull()) {
            caseEchiquier->setPixmap(image.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
        else {
            qWarning("Image non trouvée : %s", qUtf8Printable(nomFichier));
        }

        caseEchiquier->setAlignment(Qt::AlignCenter);
    }

    void ProjetJeuxEchecs::repositionnerPieces()
    {
        echiquier_ = modele::Echiquier();

        // Vider toutes les cases visuellement
        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                afficherPiece(cases[i][j], { i, j });
            }
        }

        // Remettre les pièces noires
        echiquier_.placerPiece({ 0, 0 }, std::make_shared<modele::Tour>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 1 }, std::make_shared<modele::Cavalier>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 2 }, std::make_shared<modele::Fou>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 3 }, std::make_shared<modele::Dame>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 4 }, std::make_shared<modele::Roi>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 5 }, std::make_shared<modele::Fou>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 6 }, std::make_shared<modele::Cavalier>(modele::Couleur::Noir));
        echiquier_.placerPiece({ 0, 7 }, std::make_shared<modele::Tour>(modele::Couleur::Noir));
        for (int i = 0; i < 8; ++i)
            echiquier_.placerPiece({ 1, i }, std::make_shared<modele::Pion>(modele::Couleur::Noir));

        // Remettre les pièces blanches
        echiquier_.placerPiece({ 7, 0 }, std::make_shared<modele::Tour>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 1 }, std::make_shared<modele::Cavalier>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 2 }, std::make_shared<modele::Fou>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 3 }, std::make_shared<modele::Dame>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 4 }, std::make_shared<modele::Roi>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 5 }, std::make_shared<modele::Fou>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 6 }, std::make_shared<modele::Cavalier>(modele::Couleur::Blanc));
        echiquier_.placerPiece({ 7, 7 }, std::make_shared<modele::Tour>(modele::Couleur::Blanc));
        for (int i = 0; i < 8; ++i)
            echiquier_.placerPiece({ 6, i }, std::make_shared<modele::Pion>(modele::Couleur::Blanc));

        // Réafficher les pièces sur toutes les cases
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 8; ++j)
                afficherPiece(cases[i][j], { i, j });
    }


    void ProjetJeuxEchecs::initialiserEchiquier()
    {
        QGridLayout* grille = new QGridLayout(ui->echiquierWidget);
        grille->setSpacing(0);
        grille->setContentsMargins(0, 0, 0, 0);
        ui->echiquierWidget->setLayout(grille);

        for (int ligne = 0; ligne < 8; ++ligne) {
            for (int colonne = 0; colonne < 8; ++colonne) {
                CaseCliquable* caseLabel = new CaseCliquable(ui->echiquierWidget);
                caseLabel->setFixedSize(60, 60);
                caseLabel->setAlignment(Qt::AlignCenter);

                QColor couleur = (ligne + colonne) % 2 == 0 ? QColor("#FDE2E4") : QColor("#F7B6C2");
                caseLabel->setStyleSheet(QString("background-color: %1;").arg(couleur.name()));

                grille->addWidget(caseLabel, ligne, colonne);
                cases[ligne][colonne] = caseLabel;

                connect(caseLabel, &CaseCliquable::clic, this, [this, ligne, colonne]() {
                    gererClicCase(ligne, colonne);
                    });

                caseLabel->installEventFilter(this);
            }
        }
    }

    void ProjetJeuxEchecs::surlignerSurvolPossible(int ligne, int colonne)
    {
        if (!selectionActive_) return;

        modele::Position destination = { ligne, colonne };
        if (!mouvementPossible(positionSelectionnee_, destination, true)) {
            cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 2px solid red;");
            return;
        }

        modele::Couleur couleur = estTourDuBlanc_ ? modele::Couleur::Blanc : modele::Couleur::Noir;
        {
            modele::DeplacementTemporaire simulation(echiquier_, positionSelectionnee_, destination);
            if (echiquier_.estEnEchec(couleur)) {
                cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 2px solid red;");
                return;
            }
        }

        cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 2px solid green;");
    }

    bool ProjetJeuxEchecs::eventFilter(QObject* watched, QEvent* event)
    {
        for (int ligne = 0; ligne < 8; ++ligne) {
            for (int colonne = 0; colonne < 8; ++colonne) {
                if (cases[ligne][colonne] == watched) {
                    if (event->type() == QEvent::Enter && selectionActive_) {
                        surlignerSurvolPossible(ligne, colonne);
                    }
                    if (event->type() == QEvent::Leave && selectionActive_) {
                        modele::Position dest = { ligne, colonne };
                        QColor couleur = (ligne + colonne) % 2 == 0 ? QColor("#FDE2E4") : QColor("#F7B6C2");
                        QString style = QString("background-color: %1;").arg(couleur.name());

                        bool estLegal = mouvementPossible(positionSelectionnee_, dest, true);
                        if (estLegal) {
                            modele::DeplacementTemporaire simulation(echiquier_, positionSelectionnee_, dest);
                            if (!echiquier_.estEnEchec(estTourDuBlanc_ ? modele::Couleur::Blanc : modele::Couleur::Noir)) {
                                style += "border: 2px dashed green;";
                            }
                        }

                        if (positionSelectionnee_ == dest) {
                            style += "border: 3px solid yellow;";
                        }

                        cases[ligne][colonne]->setStyleSheet(style);
                    }
                }
            }
        }
        return QMainWindow::eventFilter(watched, event);
    }

    void ProjetJeuxEchecs::afficherDeplacementsPossibles(modele::Position source)
    {
        for (int ligne = 0; ligne < 8; ++ligne) {
            for (int colonne = 0; colonne < 8; ++colonne) {
                modele::Position dest = { ligne, colonne };
                if (mouvementPossible(source, dest, true)) {
                    modele::DeplacementTemporaire simulation(echiquier_, source, dest);
                    if (!echiquier_.estEnEchec(estTourDuBlanc_ ? modele::Couleur::Blanc : modele::Couleur::Noir)) {
                        cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 2px dashed green;");
                    }
                }
            }
        }
    }

    bool ProjetJeuxEchecs::mouvementPossible(modele::Position source, modele::Position dest, bool forSurvol)
    {
        auto piece = echiquier_.lirePiece(source);
        auto cible = echiquier_.lirePiece(dest);

        if (!piece)
            return false;

        if (cible && cible->getCouleur() == piece->getCouleur())
            return false;

        if (!piece->mouvementValide(source, dest))
            return false;

        if (!piece->nom().starts_with("Cavalier") && echiquier_.cheminBloque(source, dest))
            return false;

        if (piece->nom().starts_with("Pion")) {
            int dx = dest.first - source.first;
            int dy = std::abs(dest.second - source.second);

            if (cible) {
                if (!(std::abs(dx) == 1 && dy == 1))
                    return false;
            }
            else {
                if (dy != 0)
                    return false;
            }
        }

        return true;
    }

    void ProjetJeuxEchecs::gererClicCase(int ligne, int colonne)
    {
        auto piece = echiquier_.lirePiece({ ligne, colonne });

        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                QColor couleur = (i + j) % 2 == 0 ? QColor("#FDE2E4") : QColor("#F7B6C2");
                cases[i][j]->setStyleSheet(QString("background-color: %1;").arg(couleur.name()));
            }
        }

        if (!selectionActive_) {
            if (!piece) return;

            if ((estTourDuBlanc_ && piece->getCouleur() != modele::Couleur::Blanc) ||
                (!estTourDuBlanc_ && piece->getCouleur() != modele::Couleur::Noir)) {
                return;
            }

            cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 3px solid yellow;");
            positionSelectionnee_ = { ligne, colonne };
            selectionActive_ = true;
            afficherDeplacementsPossibles(positionSelectionnee_);
        }
        else {
            if (piece &&
                ((estTourDuBlanc_ && piece->getCouleur() == modele::Couleur::Blanc) ||
                    (!estTourDuBlanc_ && piece->getCouleur() == modele::Couleur::Noir))) {

                cases[ligne][colonne]->setStyleSheet(cases[ligne][colonne]->styleSheet() + "border: 3px solid yellow;");
                positionSelectionnee_ = { ligne, colonne };
                afficherDeplacementsPossibles(positionSelectionnee_);
                return;
            }

            modele::Position nouvellePosition = { ligne, colonne };

            {
                modele::DeplacementTemporaire simulation(echiquier_, positionSelectionnee_, nouvellePosition);
                modele::Couleur couleur = estTourDuBlanc_ ? modele::Couleur::Blanc : modele::Couleur::Noir;

                if (echiquier_.estEnEchec(couleur)) {
                    selectionActive_ = false;
                    return;
                }
            }

            if (echiquier_.deplacerPiece(positionSelectionnee_, nouvellePosition)) {
                afficherPiece(cases[ligne][colonne], nouvellePosition);
                afficherPiece(cases[positionSelectionnee_.first][positionSelectionnee_.second], positionSelectionnee_);
                estTourDuBlanc_ = !estTourDuBlanc_;
                auto piecePlacee = echiquier_.lirePiece(nouvellePosition);
                if (piecePlacee->nom().starts_with("Pion") &&
                    (nouvellePosition.first == 0 || nouvellePosition.first == 7))
                {
                    PromotionChoix choix = demanderPromotion(piecePlacee->getCouleur());

                    std::shared_ptr<modele::Piece> nouvellePiece;
                    switch (choix) {
                    case PromotionChoix::Dame:
                        nouvellePiece = std::make_shared<modele::Dame>(piecePlacee->getCouleur());
                        break;
                    case PromotionChoix::Tour:
                        nouvellePiece = std::make_shared<modele::Tour>(piecePlacee->getCouleur());
                        break;
                    case PromotionChoix::Fou:
                        nouvellePiece = std::make_shared<modele::Fou>(piecePlacee->getCouleur());
                        break;
                    case PromotionChoix::Cavalier:
                        nouvellePiece = std::make_shared<modele::Cavalier>(piecePlacee->getCouleur());
                        break;
                    }

                    echiquier_.placerPiece(nouvellePosition, nouvellePiece);
                    afficherPiece(cases[nouvellePosition.first][nouvellePosition.second],
                        nouvellePosition);
                }
                verifierEchecEtMat();
            }
            selectionActive_ = false;
        }
    }

    void ProjetJeuxEchecs::verifierEchecEtMat()
    {
        modele::Couleur joueur = !estTourDuBlanc_ ? modele::Couleur::Noir : modele::Couleur::Blanc;

        for (int i = 0; i < 8; ++i) {
            for (int j = 0; j < 8; ++j) {
                modele::Position source = { i, j };
                auto piece = echiquier_.lirePiece(source);
                if (!piece || piece->getCouleur() != joueur) continue;

                for (int x = 0; x < 8; ++x) {
                    for (int y = 0; y < 8; ++y) {
                        modele::Position dest = { x, y };

                        if (!mouvementPossible(source, dest)) continue;

                        {
                            modele::DeplacementTemporaire simulation(echiquier_, source, dest);
                            if (!echiquier_.estEnEchec(joueur)) {
                                return;
                            }
                        }
                    }
                }
            }
        }
        // Aucun coup légal : échec et mat si le roi est attaqué, sinon pat (partie nulle).
        const bool mat = echiquier_.estEnEchec(joueur);
        QMessageBox::StandardButton reponse = QMessageBox::question(
            this,
            mat ? "Échec et mat" : "Pat",
            mat ? "La partie est terminée. Échec et mat !\nVoulez-vous recommencer ?"
                : "La partie est terminée. Pat : partie nulle.\nVoulez-vous recommencer ?",
            QMessageBox::Yes | QMessageBox::No
        );

        if (reponse == QMessageBox::Yes) {
            repositionnerPieces();
            ui->stackedWidget->setCurrentWidget(ui->pageMenu);
        }
    }

    PromotionChoix ProjetJeuxEchecs::demanderPromotion(modele::Couleur couleur)
    {
        QDialog dlg(this);
        dlg.setWindowTitle("Promotion");
        QHBoxLayout layout(&dlg);

        struct Option { QString nomFichier; PromotionChoix choix; };
        QList<Option> options = {
            {QString("Dame_%1").arg(couleur == modele::Couleur::Blanc ? "blanc" : "noir"),
             PromotionChoix::Dame},
            {QString("Tour_%1").arg(couleur == modele::Couleur::Blanc ? "blanc" : "noir"),
             PromotionChoix::Tour},
            {QString("Fou_%1").arg(couleur == modele::Couleur::Blanc ? "blanc" : "noir"),
             PromotionChoix::Fou},
            {QString("Cavalier_%1").arg(couleur == modele::Couleur::Blanc ? "blanc" : "noir"),
             PromotionChoix::Cavalier}
        };

        PromotionChoix choisi = PromotionChoix::Dame;
        for (const auto& opt : options) {
            QPushButton* b = new QPushButton;
            b->setIcon(QIcon(":/ressources/ressources/" + opt.nomFichier + ".png"));
            b->setIconSize(QSize(64, 64));
            connect(b, &QPushButton::clicked, [&] {
                choisi = opt.choix;
                dlg.accept();
                });
            layout.addWidget(b);
        }

        dlg.exec();
        return choisi;
    }


} // namespace interface
