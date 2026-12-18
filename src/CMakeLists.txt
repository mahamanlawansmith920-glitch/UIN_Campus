add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    personne.cpp
    etudiant.cpp
    enseignant.cpp
    administratif.cpp
    promotion.cpp
    matricule.cpp
    evaluation.cpp 
    semestre.cpp 
    persistence.cpp 
)

add_library(uin::core ALIAS uincampus_core)

configure_file(
    config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/uincampus/config.hpp
    @ONLY
)

target_include_directories(uincampus_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_BINARY_DIR}
)
target_link_libraries(uincampus_core
    PRIVATE
        uincampus_options
        nlohmann_json::nlohmann_json
)

target_compile_features(uincampus_core PUBLIC cxx_std_23)
