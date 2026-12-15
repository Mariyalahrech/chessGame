// Fichier       : TestJeuxEchecs.cpp
// Description   : Contient les tests unitaires pour vérifier le bon fonctionnement
//                 des classes Piece, Roi, Tour, Fou, DeplacementTemporaire et Echiquier.
//                 Utilise le framework Google Test.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025



#include "Pieces.h"
#include "Exceptions.h"

#include "DeplacementTemporaire.h"

#include "Echiquier.h"



#if __has_include("gtest/gtest.h")
#include "gtest/gtest.h"



#endif
#ifdef TEST

TEST(DeplacementTemporaireTest, DeplacementEtRetourAutomatique)
{
    modele::Echiquier echiquier;
    auto roi = std::make_shared<modele::Roi>();

    modele::Position posOrigine = { 4, 4 };
    modele::Position posTemporaire = { 5, 5 };

    echiquier.placerPiece(posOrigine, roi);

    // Avant déplacement
    EXPECT_EQ(echiquier.lirePiece(posOrigine), roi);
    EXPECT_EQ(echiquier.lirePiece(posTemporaire), nullptr);

    {
        modele::DeplacementTemporaire deplacement(echiquier, posOrigine, posTemporaire);

        // Pendant déplacement
        EXPECT_EQ(echiquier.lirePiece(posOrigine), nullptr);
        EXPECT_EQ(echiquier.lirePiece(posTemporaire), roi);
    }

    // Après destruction automatique de deplacement
    EXPECT_EQ(echiquier.lirePiece(posOrigine), roi);
    EXPECT_EQ(echiquier.lirePiece(posTemporaire), nullptr);
}

TEST(RoiTest, LancerExceptionSiTropDeRois)
{
    modele::Roi r1;
    modele::Roi r2;

    EXPECT_THROW(modele::Roi r3, modele::TropDeRoisException);
}

TEST(RoiTest, MouvementValideDuRoi)
{
    modele::Roi roi;

    EXPECT_TRUE(roi.mouvementValide({ 4, 4 }, { 5, 4 })); 
    EXPECT_TRUE(roi.mouvementValide({ 4, 4 }, { 4, 5 })); 
    EXPECT_FALSE(roi.mouvementValide({ 4, 4 }, { 6, 4 })); 
}

TEST(FouTest, DeplacementDiagonal)
{
    modele::Fou fou;

    EXPECT_TRUE(fou.mouvementValide({ 2, 0 }, { 5, 3 }));
    EXPECT_FALSE(fou.mouvementValide({ 2, 0 }, { 4, 3 }));
}

TEST(TourTest, MouvementVerticalOuHorizontal)
{
    modele::Tour tour;

    EXPECT_TRUE(tour.mouvementValide({ 0, 0 }, { 0, 5 }));
    EXPECT_TRUE(tour.mouvementValide({ 4, 4 }, { 7, 4 }));
    EXPECT_FALSE(tour.mouvementValide({ 4, 4 }, { 5, 5 }));
}

TEST(EchiquierTest, PlacerLireEtRetirer)
{
    modele::Echiquier echiquier;
    auto tour = std::make_shared<modele::Tour>();

    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
    echiquier.placerPiece({ 0, 0 }, tour);
    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), tour);
    echiquier.retirerPiece({ 0, 0 });
    EXPECT_EQ(echiquier.lirePiece({ 0, 0 }), nullptr);
}

TEST(DeplacementTemporaireTest, PieceCaptureeRemiseEnPlace)
{
    modele::Echiquier echiquier;
    auto tour = std::make_shared<modele::Tour>();
    auto fou = std::make_shared<modele::Fou>();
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

TEST(RoiTest, CompteurLibereALaDestruction)
{
    {
        modele::Roi r1;
        modele::Roi r2;
    }
    // Les deux rois précédents sont détruits : on peut en recréer deux.
    EXPECT_NO_THROW({
        modele::Roi r3;
        modele::Roi r4;
    });
}

TEST(PieceTest, HorsEchiquierOuSurPlace)
{
    modele::Roi roi;
    modele::Tour tour;
    modele::Fou fou;

    EXPECT_FALSE(roi.mouvementValide({ 7, 7 }, { 8, 7 }));
    EXPECT_FALSE(tour.mouvementValide({ 0, 0 }, { 0, -1 }));
    EXPECT_FALSE(fou.mouvementValide({ 3, 3 }, { 3, 3 }));
}

TEST(PieceTest, Noms)
{
    modele::Roi roi;
    EXPECT_EQ(roi.nom(), "Roi");
    EXPECT_EQ(modele::Tour().nom(), "Tour");
    EXPECT_EQ(modele::Fou().nom(), "Fou");
}

#endif
