// Fichier       : tests.cpp
// Description   : Contient les tests unitaires pour vérifier le bon fonctionnement
//                 des classes Piece, Roi, Tour, Fou, DeplacementTemporaire et Echiquier.
//                 Utilise le framework Google Test.
// Auteurs       : Yasmine Ghellache et Mariya Lahrech
// Matricules    : 2285357 et 2356953
// Date          : 14 Avril 2025



// Fichier de test pour le projet Jeux d'échecs
// Ce fichier contient les tests unitaires pour le projet Jeux d'échecs.
// Pour le moment, il y a seulement des tests d'exemple.
// Vous devez ajouter vos propres tests pour vérifier le bon fonctionnement de votre code.
// 
//
//
// Include ici les headers de votre partie de code à tester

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

TEST(Test, exempleDeTest)
{
	EXPECT_EQ(1, 1);
}

TEST(Test, exempleDeTest2)
{
	EXPECT_FALSE(1 == 2);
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

#endif


