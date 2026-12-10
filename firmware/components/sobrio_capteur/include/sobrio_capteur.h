/*
 * Cœur de calcul du capteur Sobrio, en C portable : il compile pour l'ESP32 (ESP-IDF) comme pour un PC
 * (mode simulé, tests). Aucune dépendance au matériel ici.
 *
 * Principe : une pince ampèremétrique (ex. SCT-013) entoure un des fils d'alimentation de la machine.
 * L'ESP32 échantillonne la tension de la pince avec son ADC, on en déduit le courant efficace (RMS),
 * puis la puissance active P = U × I × cos φ.
 */
#ifndef SOBRIO_CAPTEUR_H
#define SOBRIO_CAPTEUR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Réseau électrique français, monophasé (voir le wiki, page « Passerelle et capteur (C/C++) »). */
#define CAPTEUR_TENSION_V 230.0
/* Facteur de puissance supposé : il dépend de la machine (moteurs ≈ 0,8 ; résistances ≈ 1). */
#define CAPTEUR_COS_PHI 0.85
/* Pince 30 A / 1 V sur un ADC 12 bits à 3,3 V : ampères par pas d'ADC (à étalonner, SOB-062). */
#define CAPTEUR_AMPERES_PAR_PAS (30.0 / (4095.0 / 3.3))

/* Courant efficace (A) d'une série d'échantillons bruts de l'ADC. La composante continue (point milieu
 * du montage) est retirée en soustrayant la moyenne. Renvoie 0 si n == 0. */
double capteur_courant_rms(const uint16_t *echantillons, size_t n, double amperes_par_pas);

/* Puissance active en kW pour un courant efficace donné. */
double capteur_puissance_kw(double courant_rms_a, double tension_v, double cos_phi);

/* Vrai si la machine consomme sous le seuil de veille (elle tourne « à vide »). */
bool capteur_a_vide(double puissance_kw, double seuil_kw);

/* Écrit le message MQTT au format Sobrio : {"ts": "2026-12-01T08:00:00Z", "power_kw": 12.50}.
 * Renvoie le nombre de caractères écrits, ou -1 si le tampon est trop petit. */
int capteur_message(char *tampon, size_t taille, time_t horodatage, double puissance_kw);

/* Sujet MQTT : <préfixe>/<atelier>/<machine>/power. Renvoie -1 si le tampon est trop petit. */
int capteur_sujet(char *tampon, size_t taille, const char *prefixe, const char *atelier, const char *machine);

#ifdef __cplusplus
}
#endif

#endif /* SOBRIO_CAPTEUR_H */
