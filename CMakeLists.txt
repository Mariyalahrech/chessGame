cmake_minimum_required(VERSION 3.16)
project(JeuEchecs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)   # les fichiers sont encodés en UTF-8
endif()

# --- Modèle : la logique du jeu, sans Qt -----------------------------------
add_library(modele STATIC
    src/modele/Pieces.cpp
    src/modele/Echiquier.cpp
    src/modele/DeplacementTemporaire.cpp)
target_include_directories(modele PUBLIC src/modele)

# --- Tests unitaires (Google Test : installé, sinon téléchargé) ----------
option(CONSTRUIRE_TESTS "Construire les tests unitaires" ON)
if(CONSTRUIRE_TESTS)
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    enable_testing()
    add_executable(tests_echecs tests/TestJeuxEchecs.cpp)
    target_link_libraries(tests_echecs PRIVATE modele GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(tests_echecs)
endif()

# --- Interface graphique Qt (construite seulement si Qt 6 est installé) ---
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)
    add_executable(JeuEchecs
        src/interface/main.cpp
        src/interface/ProjetJeuxEchecs.cpp
        src/interface/ProjetJeuxEchecs.h
        src/interface/ProjetJeuxEchecs.ui
        src/interface/ProjetJeuxEchecs.qrc
        src/interface/CaseCliquable.h)
    target_link_libraries(JeuEchecs PRIVATE modele Qt6::Widgets)
    set_target_properties(JeuEchecs PROPERTIES WIN32_EXECUTABLE ON)
else()
    message(STATUS "Qt 6 introuvable : seule la partie modèle et les tests sont construits.")
endif()
