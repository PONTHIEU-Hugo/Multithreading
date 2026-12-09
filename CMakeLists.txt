cmake_minimum_required(VERSION 3.25)

# --- Interdire le build dans le dossier source (évite de polluer le repo) ---
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "Build dans le dossier source interdit.\n"
        "Utilise : cmake --preset debug   (ou cmake -B build)")
endif()

project(Multithreading
    VERSION 0.1.0
    DESCRIPTION "Projet C++ portable avec Raylib"
    LANGUAGES C CXX   # C est nécessaire : Raylib est écrit en C
)

# --- Chemins partagés (visibles dans les sous-dossiers) ---
# set(PROJECT_DATA_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/data")

# --- Standard C++ (s'applique à toutes les cibles du projet) ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Génère compile_commands.json (utile pour clangd / VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type par défaut pour les générateurs mono-config (Ninja, Makefiles)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Type de build" FORCE)
endif()

# --- Dépendances (avant add_subdirectory : la cible raylib doit exister) ---
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(Dependencies)

# --- Sous-dossiers ---
add_subdirectory(source)

# --- Visual Studio : projet de démarrage ---
# Doit être défini sur le dossier racine, là où est généré le .sln
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})