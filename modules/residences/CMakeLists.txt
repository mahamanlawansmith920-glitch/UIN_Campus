add_library(uincampus_residences
    src/residences.cpp
)
add_library(uin::residences ALIAS uincampus_residences)

target_include_directories(uincampus_residences
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(uincampus_residences
    PUBLIC uin::core
    PRIVATE uincampus_options)