add_library(uincampus_residences
    src/attributeur.cpp
    src/batiment.cpp
    src/chambre.cpp
    src/criteres.cpp
    src/demande.cpp
    src/montant.cpp
    src/parc.cpp
    src/politique.cpp
    src/registre_demandes.cpp
    src/residence.cpp
)
add_library(uin::residences ALIAS uincampus_residences)

target_include_directories(uincampus_residences
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(uincampus_residences
    PUBLIC uin::core
    PRIVATE uincampus_options)
add_executable(verification_residences tests/verification.cpp)
target_link_libraries(verification_residences PRIVATE uincampus_residences uincampus_options)
