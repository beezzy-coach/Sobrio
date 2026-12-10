/* Tests du cœur de calcul du capteur : ctest --test-dir build-host --output-on-failure */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "sobrio_capteur.h"

static int echecs = 0;

#define VERIFIE(cond)                                                    \
    do {                                                                 \
        if (!(cond)) {                                                   \
            printf("ÉCHEC ligne %d : %s\n", __LINE__, #cond);            \
            echecs++;                                                    \
        }                                                                \
    } while (0)

static void test_courant_continu_nul(void)
{
    uint16_t plat[100];
    for (int i = 0; i < 100; i++) {
        plat[i] = 2048;
    }
    VERIFIE(capteur_courant_rms(plat, 100, 1.0) == 0.0);
    VERIFIE(capteur_courant_rms(plat, 0, 1.0) == 0.0);
}

static void test_courant_carre(void)
{
    /* Signal carré ±10 pas autour du milieu : RMS = 10 pas, soit 1 A avec 0,1 A par pas */
    uint16_t carre[100];
    for (int i = 0; i < 100; i++) {
        carre[i] = (i % 2) ? 2058 : 2038;
    }
    VERIFIE(fabs(capteur_courant_rms(carre, 100, 0.1) - 1.0) < 1e-9);
}

static void test_puissance(void)
{
    /* 10 A sous 230 V avec cos φ = 0,85 → 1,955 kW */
    VERIFIE(fabs(capteur_puissance_kw(10.0, 230.0, 0.85) - 1.955) < 1e-9);
    VERIFIE(capteur_a_vide(0.2, 0.3));
    VERIFIE(!capteur_a_vide(1.0, 0.3));
}

static void test_message(void)
{
    char buf[96];
    VERIFIE(capteur_message(buf, sizeof buf, (time_t)1796112000, 12.5) > 0);
    VERIFIE(strcmp(buf, "{\"ts\": \"2026-12-01T08:00:00Z\", \"power_kw\": 12.50}") == 0);
    VERIFIE(capteur_message(buf, sizeof buf, (time_t)1796112000, -0.4) > 0);
    VERIFIE(strstr(buf, "\"power_kw\": 0.00") != NULL);
    char petit[8];
    VERIFIE(capteur_message(petit, sizeof petit, (time_t)0, 1.0) == -1);
}

static void test_sujet(void)
{
    char buf[64];
    VERIFIE(capteur_sujet(buf, sizeof buf, "sobrio", "USI", "TOUR-01") > 0);
    VERIFIE(strcmp(buf, "sobrio/USI/TOUR-01/power") == 0);
}

int main(void)
{
    test_courant_continu_nul();
    test_courant_carre();
    test_puissance();
    test_message();
    test_sujet();
    printf(echecs == 0 ? "Tous les tests passent\n" : "%d test(s) en échec\n", echecs);
    return echecs == 0 ? 0 : 1;
}
