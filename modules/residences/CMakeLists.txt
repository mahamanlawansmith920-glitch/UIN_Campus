add_library(uincampus_residences
    src/attributeur.cpp
    src/batiment.cpp
    src/chambre.cpp
    src/criteres.cpp
    src/demande.cpp
    src/loyer.cpp
    src/montant.cpp
    src/parc.cpp
    src/politique.cpp
    src/registre_demandes.cpp
    src/residence.cpp
    src/sejour.cpp
    src/Csv.cpp
    src/PersistanceCsv.cpp
    src/Rapports.cpp
    src/dates.cpp
    src/gestion.cpp
    src/suivi.cpp
)
add_library(uin::residences ALIAS uincampus_residences)

target_include_directories(uincampus_residences
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(uincampus_residences
    PUBLIC uin::core
    PRIVATE uincampus_options)

add_executable(uin-residences
    app/main.cpp
)

target_link_libraries(uin-residences
    PRIVATE uincampus_residences uincampus_options
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/verification.cpp")
    add_executable(uin_residences_verification
        tests/verification.cpp
    )
    target_link_libraries(uin_residences_verification PRIVATE
        uincampus_residences
        uincampus_options
    )
    if(COMMAND enable_testing)
        enable_testing()
    endif()
    add_test(NAME residences_verification COMMAND uin_residences_verification)
endif()