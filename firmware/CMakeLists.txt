# Firmware du capteur Sobrio pour ESP32 (ESP-IDF 5.1 ou plus).
#
#   idf.py set-target esp32 && idf.py build flash monitor
#
# Pas de carte ? Le mode simulé tourne sur PC : voir host/CMakeLists.txt.
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(sobrio_capteur)
