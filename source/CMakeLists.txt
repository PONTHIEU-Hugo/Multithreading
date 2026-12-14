# Ici, CMAKE_CURRENT_SOURCE_DIR = <racine>/source

# --- Récupération automatique des sources ---
# CONFIGURE_DEPENDS : CMake revérifie la liste à chaque build,
# donc un nouveau fichier est pris en compte sans reconfigurer à la main.
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

if(NOT PROJECT_SOURCES)
    message(FATAL_ERROR "Aucun fichier source trouvé dans ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

# --- Exécutable ---
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} "Projectile.h"  "Projectile.cpp" "ProjectileManager.h" "ProjectileManager.cpp")

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# --- Warnings selon le compilateur ---
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Copie du dossier data à côté de l'exécutable après chaque build ---
# PROJECT_DATA_FOLDER vient du CMakeLists racine (les variables descendent)
#add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#    COMMAND ${CMAKE_COMMAND} -E copy_directory
#            "${PROJECT_DATA_FOLDER}"
#            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/data"
#   COMMENT "Copie du dossier data..."
#)