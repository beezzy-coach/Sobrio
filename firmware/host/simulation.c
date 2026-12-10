/*
 * Mode simulé du capteur : remplace la pince et l'ADC par un signal sinusoïdal à 50 Hz dont l'amplitude
 * suit le cycle d'une machine (en marche, puis à vide). Le reste du calcul est exactement celui de l'ESP32.
 *
 *   ./build-host/capteur-simule [atelier] [machine] [courant_max_A]
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "sobrio_capteur.h"

#define NB_ECHANTILLONS 400
#define PAS_S 0.0005
#define MILIEU_ADC 2048.0
#define PI 3.14159265358979323846

static double bruit(void)
{
    return ((double)rand() / RAND_MAX - 0.5) * 6.0; /* ± 3 pas d'ADC */
}

/* Fabrique ce que l'ADC lirait pour un courant efficace donné. */
static void simuler_adc(uint16_t *echantillons, double courant_rms_a)
{
    const double amplitude_pas = courant_rms_a * sqrt(2.0) / CAPTEUR_AMPERES_PAR_PAS;
    for (int i = 0; i < NB_ECHANTILLONS; i++) {
        const double v = MILIEU_ADC + amplitude_pas * sin(2.0 * PI * 50.0 * i * PAS_S) + bruit();
        echantillons[i] = (uint16_t)(v < 0 ? 0 : (v > 4095 ? 4095 : v));
    }
}

int main(int argc, char **argv)
{
    const char *atelier = argc > 1 ? argv[1] : "USI";
    const char *machine = argc > 2 ? argv[2] : "TOUR-01";
    const double courant_max = argc > 3 ? atof(argv[3]) : 25.0;
    srand(7); /* graine fixe : toute l'équipe voit les mêmes valeurs */

    char sujet[96];
    char message[96];
    static uint16_t echantillons[NB_ECHANTILLONS];
    capteur_sujet(sujet, sizeof sujet, "sobrio", atelier, machine);
    printf("Capteur simulé : %s (Ctrl+C pour arrêter)\n", sujet);

    for (int cycle = 0;; cycle++) {
        /* 6 mesures en marche, 4 à vide : un cycle d'usinage de 50 s */
        const double courant = (cycle % 10 < 6) ? courant_max * 0.8 : courant_max * 0.12;
        simuler_adc(echantillons, courant);
        const double rms = capteur_courant_rms(echantillons, NB_ECHANTILLONS, CAPTEUR_AMPERES_PAR_PAS);
        const double kw = capteur_puissance_kw(rms, CAPTEUR_TENSION_V, CAPTEUR_COS_PHI);
        capteur_message(message, sizeof message, time(NULL), kw);
        /* TODO: À implémenter par le développeur (SOB-064) — publier aussi sur MQTT pour alimenter Sobrio */
        printf("%s %s\n", sujet, message);
        fflush(stdout);
        sleep(5);
    }
    return 0;
}
