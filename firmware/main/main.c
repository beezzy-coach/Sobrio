/*
 * Capteur Sobrio sur ESP32 : mesure le courant d'une machine avec une pince ampèremétrique branchée sur
 * l'ADC (GPIO34 = ADC1 canal 6) et calcule sa puissance toutes les 5 secondes.
 *
 * Pour l'instant, le message est affiché sur le port série (idf.py monitor). L'envoi Wi-Fi + MQTT vers
 * le broker de Sobrio fait l'objet du ticket SOB-063.
 */
#include <time.h>

#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"
#include "sobrio_capteur.h"

#define CANAL_PINCE ADC_CHANNEL_6
#define NB_ECHANTILLONS 400       /* 400 × 0,5 ms = 200 ms, soit 10 périodes du secteur à 50 Hz */
#define PAS_ECHANTILLON_US 500
#define PERIODE_MESURE_MS 5000
#define SEUIL_VEILLE_KW 0.3

static const char *TAG = "sobrio";

void app_main(void)
{
    adc_oneshot_unit_handle_t adc;
    const adc_oneshot_unit_init_cfg_t unite = {.unit_id = ADC_UNIT_1};
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unite, &adc));
    const adc_oneshot_chan_cfg_t canal = {.atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_12};
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, CANAL_PINCE, &canal));

    /* TODO: À implémenter par le développeur (SOB-063) — connexion Wi-Fi, heure par SNTP et publication MQTT
     * (composant esp-mqtt) sur le sujet sobrio/<atelier>/<machine>/power */
    /* TODO: À implémenter par le développeur (SOB-065) — mise à jour du firmware à distance (OTA) */

    static uint16_t echantillons[NB_ECHANTILLONS];
    char message[96];
    while (true) {
        for (int i = 0; i < NB_ECHANTILLONS; i++) {
            int brut = 0;
            ESP_ERROR_CHECK(adc_oneshot_read(adc, CANAL_PINCE, &brut));
            echantillons[i] = (uint16_t)brut;
            esp_rom_delay_us(PAS_ECHANTILLON_US);
        }
        const double courant = capteur_courant_rms(echantillons, NB_ECHANTILLONS, CAPTEUR_AMPERES_PAR_PAS);
        const double kw = capteur_puissance_kw(courant, CAPTEUR_TENSION_V, CAPTEUR_COS_PHI);
        if (capteur_message(message, sizeof message, time(NULL), kw) > 0) {
            ESP_LOGI(TAG, "%s%s", message, capteur_a_vide(kw, SEUIL_VEILLE_KW) ? " (à vide)" : "");
        }
        vTaskDelay(pdMS_TO_TICKS(PERIODE_MESURE_MS));
    }
}
