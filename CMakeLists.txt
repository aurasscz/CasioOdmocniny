# Sestaveni: fxsdk build-fx   (vysledek: Mocniny.g1a)
cmake_minimum_required(VERSION 3.15)
project(Mocniny C)

include(GenerateG1A)
find_package(Gint 2.9 REQUIRED)

add_executable(mocniny src/main.c)
target_compile_options(mocniny PRIVATE -Wall -Wextra -Os)
target_link_libraries(mocniny Gint::Gint)

if("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G)
  generate_g1a(TARGET mocniny OUTPUT "Mocniny.g1a"
    NAME "Mocniny" ICON assets-fx/icon.png)
else()
  message(FATAL_ERROR "Tento doplnek je jen pro fx-9860G (fxsdk build-fx)")
endif()
