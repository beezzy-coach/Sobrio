#include "sobrio_capteur.h"

#include <math.h>
#include <stdio.h>

double capteur_courant_rms(const uint16_t *echantillons, size_t n, double amperes_par_pas)
{
    if (n == 0) {
        return 0.0;
    }
    double somme = 0.0;
    for (size_t i = 0; i < n; i++) {
        somme += echantillons[i];
    }
    const double milieu = somme / (double)n;
    double carres = 0.0;
    for (size_t i = 0; i < n; i++) {
        const double ecart = ((double)echantillons[i] - milieu) * amperes_par_pas;
        carres += ecart * ecart;
    }
    /* TODO: À implémenter par le développeur (SOB-066) — moyenne glissante sur plusieurs fenêtres et
     * envoi seulement si la valeur change de plus d'une « bande morte » */
    return sqrt(carres / (double)n);
}

double capteur_puissance_kw(double courant_rms_a, double tension_v, double cos_phi)
{
    /* TODO: À implémenter par le développeur (SOB-067) — triphasé (trois pinces) et cos φ mesuré avec la tension */
    return tension_v * courant_rms_a * cos_phi / 1000.0;
}

bool capteur_a_vide(double puissance_kw, double seuil_kw)
{
    return puissance_kw < seuil_kw;
}

int capteur_message(char *tampon, size_t taille, time_t horodatage, double puissance_kw)
{
    struct tm utc;
#if defined(_WIN32)
    gmtime_s(&utc, &horodatage);
#else
    gmtime_r(&horodatage, &utc);
#endif
    char date[24];
    strftime(date, sizeof date, "%Y-%m-%dT%H:%M:%SZ", &utc);
    const int n = snprintf(tampon, taille, "{\"ts\": \"%s\", \"power_kw\": %.2f}", date,
                           puissance_kw < 0.0 ? 0.0 : puissance_kw);
    return (n < 0 || (size_t)n >= taille) ? -1 : n;
}

int capteur_sujet(char *tampon, size_t taille, const char *prefixe, const char *atelier, const char *machine)
{
    const int n = snprintf(tampon, taille, "%s/%s/%s/power", prefixe, atelier, machine);
    return (n < 0 || (size_t)n >= taille) ? -1 : n;
}
