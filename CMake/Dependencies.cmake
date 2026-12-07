# --- Raylib embarqué dans le projet (external/raylib) ---
# Pas de téléchargement : les sources sont livrées avec le projet.

set(RAYLIB_DIR "${PROJECT_SOURCE_DIR}/external/raylib")

if(NOT EXISTS "${RAYLIB_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Raylib introuvable dans ${RAYLIB_DIR}\n"
        "Le fichier ${RAYLIB_DIR}/CMakeLists.txt doit exister.")
endif()

# On ne veut pas compiler les exemples de Raylib (gain de temps énorme)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Compile Raylib comme une partie du projet
add_subdirectory("${RAYLIB_DIR}" "${CMAKE_BINARY_DIR}/external/raylib" SYSTEM)

# --- Vérification : la cible raylib doit exister ---
if(NOT TARGET raylib)
    message(FATAL_ERROR "La cible 'raylib' n'a pas été créée.")
endif()

message(STATUS "Raylib embarqué prêt.")