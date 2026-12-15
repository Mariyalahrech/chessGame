// Fichier       : TestJeuxEchecs.cpp
// Description   : Contient les tests unitaires pour vérifier le bon fonctionnement
//                 des pièces, de l'échiquier (déplacements, chemin bloqué, échec)
//                 et de la classe RAII DeplacementTemporaire.
//                 Utilise le framework Google Test.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025

#include "Pieces.h"
#include "Exceptions.h"
#include "DeplacementTemporaire.h"
#include "Echiquier.h"

#include <memory>

#if __has_include("gtest/gtest.h")
#include "gtest/gtest.h"
#endif

#ifdef TEST

using modele::Couleur;

// --- Pièces ----------------------------------------------------------------

TEST(RoiTest, LancerExceptionSiTropDeRois)
{
    modele::Roi r1(Couleur::Blanc);
    modele::Roi r2(Couleur::Noir);

    EXPECT_THROW(modele::Roi r3(Couleur::Blanc), modele::TropDeRoisException);
}

TEST(RoiTest, CompteurLibereALaDestruction)
{
    {
        modele::Roi r1(Couleur::Blanc);
        modele::Roi r2(Couleur::Noir);
    }
    // Les deux rois précédents sont détruits : on peut en recréer deux.
    EXPECT_NO_THROW({
        modele::Roi r3(Couleur::Blanc);
        modele::Roi r4(Couleur::Noir);
    });
}

TEST(RoiTest, MouvementValideDuRoi)
{
    modele::Roi roi(Couleur::Noir);

    EXPECT_TRUE(roi.mouvementValide({ 4, 4 }, { 5, 4 }));
    EXPECT_TRUE(roi.mouvementValide({ 4, 4 }, { 4, 5 }));
    EXPECT_FALSE(roi.mouvementValide({ 4, 4 }, { 6, 4 }));
}

TEST(FouTest, DeplacementDiagonal)
{
    modele::Fou fou(Couleur::Blanc);

    EXPECT_TRUE(fou.mouvementValide({ 2, 0 }, { 5, 3 }));
    EXPECT_FALSE(fou.mouvementValide({ 2, 0 }, { 4, 3 }));
}

TEST(TourTest, MouvementVerticalOuHorizontal)
{
    modele::Tour tour(Couleur::Noir);

    EXPECT_TRUE(tour.mouvementValide({ 0, 0 }, { 0, 5 }));
    EXPECT_TRUE(tour.mouvementValide({ 4, 4 }, { 7, 4 }));
    EXPECT_FALSE(tour.mouvementValide({ 4, 4 }, { 5, 5 }));
}

TEST(CavalierTest, DeplacementEnL)
{
    modele::Cavalier cavalier(Couleur::Blanc);

    EXPECT_TRUE(cavalier.mouvementValide({ 7, 1 }, { 5, 2 }));
    EXPECT_TRUE(cavalier.mouvementValide({ 4, 4 }, { 5, 6 }));
    EXPECT_FALSE(cavalier.mouvementValide({ 4, 4 }, { 6, 6 }));
    EXPECT_FALSE(cavalier.mouvementValide({ 4, 4 }, { 4, 6 }));
}

TEST(DameTest, LigneEtDiagonale)
{
    modele::Dame dame(Couleur::Noir);

    EXPECT_TRUE(dame.mouvementValide({ 3, 3 }, { 3, 7 }));
    EXPECT_TRUE(dame.mouvementValide({ 3, 3 }, { 0, 0 }));
    EXPECT_FALSE(dame.mouvementValide({ 3, 3 }, { 5, 4 }));
}

TEST(PionTest, AvanceSelonLaCouleur)
{
    modele::Pion blanc(Couleur::Blanc);
    modele::Pion noir(Couleur::Noir);

    // Les blancs montent (ligne qui diminue), les noirs descendent.
    EXPECT_TRUE(blanc.mouvementValide({ 6, 4 }, { 5, 4 }));
    EXPECT_FALSE(blanc.mouvementValide({ 6, 4 }, { 7, 4 }));
    EXPECT_TRUE(noir.mouvementValide({ 1, 4 }, { 2, 4 }));
    EXPECT_FALSE(noir.mouvementValide({ 1, 4 }, { 0, 4 }));
}

TEST(PionTest, DoubleAvanceSeulementDepuisLaCaseDeDepart)
{
    modele::Pion blanc(Couleur::Blanc);

    EXPECT_TRUE(blanc.mouvementValide({ 6, 0 }, { 4, 0 }));
    EXPECT_FALSE(blanc.mouvementValide({ 5, 0 }, { 3, 0 }));
}

TEST(PieceTest, HorsEchiquierOuSurPlace)
{
    modele::Tour tour(Couleur::Blanc);
    modele::Fou fou(Couleur::Noir);

    EXPECT_FALSE(tour.mouvementValide({ 0, 0 }, { 0, -1 }));
    EXPECT_FALSE(tour.mouvementValide({ 7, 7 }, { 8, 7 }));
    EXPECT_FALSE(fou.mouvementValide({ 3, 3 }, { 3, 3 }));
}

// --- Échiquier -------------------------------------------------------------

TEST(EchiquierTest, PlacerLireEtRetirer)
{
    modele::Echiquier echiquier;
    auto tour = std::make_shared<modele::Tour>(Couleur::Blanc);

    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
    echiquier.placerPiece({ 0, 0 }, tour);
    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), tour);
    echiquier.retirerPiece({ 0, 0 });
    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
}

TEST(EchiquierTest, CheminBloqueParUnePiece)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 0, 0 }, std::make_shared<modele::Tour>(Couleur::Blanc));
    echiquier.placerPiece({ 0, 3 }, std::make_shared<modele::Fou>(Couleur::Blanc));

    EXPECT_TRUE(echiquier.cheminBloque({ 0, 0 }, { 0, 5 }));
    EXPECT_FALSE(echiquier.cheminBloque({ 0, 0 }, { 0, 3 }));
    EXPECT_FALSE(echiquier.deplacerPiece({ 0, 0 }, { 0, 5 }));
}

TEST(EchiquierTest, CaptureUnePieceAdverse)
{
    modele::Echiquier echiquier;
    auto tour = std::make_shared<modele::Tour>(Couleur::Blanc);
    echiquier.placerPiece({ 0, 0 }, tour);
    echiquier.placerPiece({ 0, 5 }, std::make_shared<modele::Fou>(Couleur::Noir));

    EXPECT_TRUE(echiquier.deplacerPiece({ 0, 0 }, { 0, 5 }));
    EXPECT_EQ(echiquier.lirePiece({ 0, 5 }), tour);
    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
}

TEST(EchiquierTest, PasDeCaptureDeSonPropreCamp)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 0, 0 }, std::make_shared<modele::Tour>(Couleur::Blanc));
    echiquier.placerPiece({ 0, 5 }, std::make_shared<modele::Fou>(Couleur::Blanc));

    EXPECT_FALSE(echiquier.deplacerPiece({ 0, 0 }, { 0, 5 }));
}

TEST(EchiquierTest, PionCaptureEnDiagonaleSeulement)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 6, 4 }, std::make_shared<modele::Pion>(Couleur::Blanc));
    echiquier.placerPiece({ 5, 4 }, std::make_shared<modele::Pion>(Couleur::Noir));
    echiquier.placerPiece({ 5, 5 }, std::make_shared<modele::Cavalier>(Couleur::Noir));

    EXPECT_FALSE(echiquier.deplacerPiece({ 6, 4 }, { 5, 4 }));  // tout droit sur une pièce
    EXPECT_FALSE(echiquier.deplacerPiece({ 6, 4 }, { 5, 3 }));  // diagonale vide
    EXPECT_TRUE(echiquier.deplacerPiece({ 6, 4 }, { 5, 5 }));   // capture en diagonale
}

TEST(EchiquierTest, CavalierSauteParDessusLesPieces)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 7, 1 }, std::make_shared<modele::Cavalier>(Couleur::Blanc));
    echiquier.placerPiece({ 6, 1 }, std::make_shared<modele::Pion>(Couleur::Blanc));
    echiquier.placerPiece({ 6, 2 }, std::make_shared<modele::Pion>(Couleur::Blanc));

    EXPECT_TRUE(echiquier.deplacerPiece({ 7, 1 }, { 5, 2 }));
}

TEST(EchiquierTest, DetecteLEchec)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 7, 4 }, std::make_shared<modele::Roi>(Couleur::Blanc));
    echiquier.placerPiece({ 0, 4 }, std::make_shared<modele::Tour>(Couleur::Noir));

    EXPECT_TRUE(echiquier.estEnEchec(Couleur::Blanc));

    // Une pièce qui s'interpose bloque l'échec.
    echiquier.placerPiece({ 4, 4 }, std::make_shared<modele::Fou>(Couleur::Blanc));
    EXPECT_FALSE(echiquier.estEnEchec(Couleur::Blanc));
}

TEST(EchiquierTest, PionNAttaquePasToutDroit)
{
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 4, 4 }, std::make_shared<modele::Roi>(Couleur::Blanc));
    echiquier.placerPiece({ 3, 4 }, std::make_shared<modele::Pion>(Couleur::Noir));
    EXPECT_FALSE(echiquier.estEnEchec(Couleur::Blanc));

    echiquier.placerPiece({ 3, 3 }, std::make_shared<modele::Pion>(Couleur::Noir));
    EXPECT_TRUE(echiquier.estEnEchec(Couleur::Blanc));
}

// --- DeplacementTemporaire (RAII) ------------------------------------------

TEST(DeplacementTemporaireTest, DeplacementEtRetourAutomatique)
{
    modele::Echiquier echiquier;
    auto roi = std::make_shared<modele::Roi>(Couleur::Blanc);

    modele::Position posOrigine = { 4, 4 };
    modele::Position posTemporaire = { 5, 5 };

    echiquier.placerPiece(posOrigine, roi);

    EXPECT_EQ(echiquier.lirePiece(posOrigine), roi);
    EXPECT_EQ(echiquier.lirePiece(posTemporaire), nullptr);

    {
        modele::DeplacementTemporaire deplacement(echiquier, posOrigine, posTemporaire);

        EXPECT_EQ(echiquier.lirePiece(posOrigine), nullptr);
        EXPECT_EQ(echiquier.lirePiece(posTemporaire), roi);
    }

    EXPECT_EQ(echiquier.lirePiece(posOrigine), roi);
    EXPECT_EQ(echiquier.lirePiece(posTemporaire), nullptr);
}

TEST(DeplacementTemporaireTest, PieceCaptureeRemiseEnPlace)
{
    modele::Echiquier echiquier;
    auto tour = std::make_shared<modele::Tour>(Couleur::Blanc);
    auto fou = std::make_shared<modele::Fou>(Couleur::Noir);
    echiquier.placerPiece({ 0, 0 }, tour);
    echiquier.placerPiece({ 0, 5 }, fou);

    {
        modele::DeplacementTemporaire deplacement(echiquier, { 0, 0 }, { 0, 5 });
        EXPECT_EQ(echiquier.lirePiece({ 0, 5 }), tour);
        EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
    }

    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), tour);
    EXPECT_EQ(echiquier.lirePiece({ 0, 5 }), fou);
}

TEST(DeplacementTemporaireTest, SimulationQuiMetSonRoiEnEchec)
{
    // Le fou blanc protège son roi : le déplacer exposerait le roi à la tour noire.
    modele::Echiquier echiquier;
    echiquier.placerPiece({ 7, 4 }, std::make_shared<modele::Roi>(Couleur::Blanc));
    echiquier.placerPiece({ 5, 4 }, std::make_shared<modele::Fou>(Couleur::Blanc));
    echiquier.placerPiece({ 0, 4 }, std::make_shared<modele::Tour>(Couleur::Noir));

    EXPECT_FALSE(echiquier.estEnEchec(Couleur::Blanc));
    {
        modele::DeplacementTemporaire simulation(echiquier, { 5, 4 }, { 4, 3 });
        EXPECT_TRUE(echiquier.estEnEchec(Couleur::Blanc));
    }
    EXPECT_FALSE(echiquier.estEnEchec(Couleur::Blanc));
}

#endif
