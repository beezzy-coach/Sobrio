# Composant ESP-IDF (le même fichier source est compilé pour le PC par host/CMakeLists.txt)
idf_component_register(SRCS "sobrio_capteur.c" INCLUDE_DIRS "include")
