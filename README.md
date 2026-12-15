# Jeu d'échecs (C++ / Qt)

[![tests](https://github.com/mariyalahrech/chessgame/actions/workflows/tests.yml/badge.svg)](https://github.com/mariyalahrech/chessgame/actions/workflows/tests.yml)

Projet du cours INF1015 (Programmation orientée objet avancée) à Polytechnique Montréal,
réalisé par Yasmine Ghellache et Mariya Lahrech (avril 2025).

Le code suit une séparation **modèle / interface** : toute la logique du jeu est en C++ standard,
sans dépendance à Qt, ce qui permet de la tester avec Google Test.

## Ce que le projet contient

- **Pièces** (`Roi`, `Tour`, `Fou`) qui héritent d'une classe abstraite `Piece` et valident
  chacune leurs propres déplacements (polymorphisme).
- **Limite de deux rois** : un compteur de classe lance `TropDeRoisException` si on tente
  d'en créer un troisième.
- **Échiquier** basé sur une `std::map` de positions vers des `std::shared_ptr<Piece>`.
- **`DeplacementTemporaire`** : classe RAII qui déplace une pièce et la remet automatiquement
  à sa place (avec la pièce éventuellement capturée) à la fin de sa portée.
- **Interface Qt** qui affiche l'erreur dans une boîte de dialogue quand l'exception est lancée.
- **Tests unitaires** Google Test, lancés automatiquement par GitHub Actions.

## Structure

```
src/
  modele/      logique du jeu (pièces, échiquier, exceptions, RAII)
  interface/   fenêtre Qt et point d'entrée (main.cpp)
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
