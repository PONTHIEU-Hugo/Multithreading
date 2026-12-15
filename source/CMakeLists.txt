# Ici, CMAKE_CURRENT_SOURCE_DIR = <racine>/source

# --- Récupération automatique des sources ---
# CONFIGURE_DEPENDS : CMake revérifie la liste à chaque build,
# donc un nouveau fichier est pris en compte sans reconfigurer à la main.
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# --- Shaders (séparés : ils ne se compilent pas, ils se copient) ---
file(GLOB_RECURSE PROJECT_SHADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.vs"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.fs"
)

if(NOT PROJECT_SOURCES)
    message(FATAL_ERROR "Aucun fichier source trouvé dans ${CMAKE_CURRENT_SOURCE_DIR}")
endif()

# --- Exécutable ---
# Les shaders sont ajoutés uniquement pour être visibles dans l'IDE
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} ${PROJECT_SHADERS})

# Empêche l'IDE d'essayer de les compiler
set_source_files_properties(${PROJECT_SHADERS} PROPERTIES HEADER_FILE_ONLY TRUE)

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

# --- Copie des shaders dans <dossier de l'exe>/shaders après chaque build ---
# Le code les charge via GetApplicationDirectory() : indépendant du dossier de lancement,
# et l'exe reste portable tant qu'il est livré avec son dossier shaders/.
if(PROJECT_SHADERS)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${PROJECT_SHADERS}
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
        COMMENT "Copie des shaders dans le dossier de l'executable..."
    )
endif()