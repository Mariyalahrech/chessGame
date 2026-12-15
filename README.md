# Jeu d'échecs (C++ / Qt)

[![tests](https://github.com/mariyalahrech/chessgame/actions/workflows/tests.yml/badge.svg)](https://github.com/mariyalahrech/chessgame/actions/workflows/tests.yml)

Projet du cours INF1015 (Programmation orientée objet avancée) à Polytechnique Montréal,
réalisé par Yasmine Ghellache et Mariya Lahrech (avril 2025).

Jeu d'échecs complet à deux joueurs avec interface graphique Qt. Le code suit une séparation
**modèle / interface** : toute la logique du jeu est en C++ standard, sans dépendance à Qt,
ce qui permet de la tester avec Google Test.

![Capture du jeu : la dame noire est sélectionnée et ses coups possibles sont surlignés](docs/capture.png)

## Fonctionnalités

- **Les 6 pièces** (`Roi`, `Dame`, `Tour`, `Fou`, `Cavalier`, `Pion`) héritent d'une classe
  abstraite `Piece` et valident chacune leurs propres déplacements (polymorphisme).
- **Règles du jeu** : tour par tour, chemins bloqués, captures (le pion seulement en diagonale),
  double avance du pion, **promotion** avec choix de la pièce.
- **Échec, échec et mat et pat** : un coup qui laisserait son propre roi en échec est refusé.
- **Coups possibles surlignés** quand on sélectionne une pièce, et au survol de la souris.
- **`DeplacementTemporaire`** : classe RAII qui simule un coup puis remet automatiquement
  l'échiquier dans son état d'origine (avec la pièce capturée) à la fin de sa portée.
  C'est elle qui permet de vérifier si un coup met son roi en échec.
- **Limite de deux rois** : un compteur de classe lance `TropDeRoisException` au-delà.
- **21 tests unitaires** Google Test, lancés automatiquement par GitHub Actions.

Non gérés : le roque et la prise en passant.

## Structure

```
src/
  modele/      logique du jeu (pièces, échiquier, exceptions, RAII)
  interface/   fenêtre Qt, cases cliquables, images des pièces, main.cpp
tests/         tests unitaires Google Test
CMakeLists.txt
```

## Compiler et lancer

Prérequis : CMake 3.16+, un compilateur C++20 et Qt 6 (pour l'interface).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure   # tests
./build/JeuEchecs                              # interface Qt
```

Sous Windows, ouvrir le dossier dans Visual Studio (« Ouvrir un dossier ») ou Qt Creator
suffit : CMake est détecté automatiquement. Si Qt 6 n'est pas trouvé, seuls le modèle et les
tests sont construits. Google Test est téléchargé automatiquement s'il n'est pas installé.
