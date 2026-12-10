# Mode simulé et tests du capteur, sur PC (Linux, macOS, WSL) — aucune carte nécessaire.
#
#   cmake -S host -B build-host && cmake --build build-host
#   ./build-host/capteur-simule            # affiche un message toutes les 5 s
#   ctest --test-dir build-host --output-on-failure
cmake_minimum_required(VERSION 3.16)
project(sobrio_capteur_host LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)
add_compile_definitions(_POSIX_C_SOURCE=200809L)

add_library(sobrio_capteur ../components/sobrio_capteur/sobrio_capteur.c)
target_include_directories(sobrio_capteur PUBLIC ../components/sobrio_capteur/include)
target_link_libraries(sobrio_capteur PUBLIC m)

add_executable(capteur-simule simulation.c)
target_link_libraries(capteur-simule PRIVATE sobrio_capteur)

enable_testing()
add_executable(capteur_tests test_capteur.c)
target_link_libraries(capteur_tests PRIVATE sobrio_capteur)
add_test(NAME capteur_tests COMMAND capteur_tests)
