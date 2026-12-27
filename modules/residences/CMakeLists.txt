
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
    src/Csv.cpp 
    src/PersistanceCsv.cpp
    src/Rapports.cpp
)

target_include_directories(uincampus_residences
    PUBLIC include
)

target_compile_features(uincampus_residences
    PUBLIC cxx_std_23
)

target_link_libraries(uincampus_residences
    PUBLIC uincampus_core
    PRIVATE uincampus_options
)

add_executable(uin-residences
    app/main.cpp
)

target_link_libraries(uin-residences
    PRIVATE uincampus_residences uincampus_options
)