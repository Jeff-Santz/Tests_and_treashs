// Teste de um diodo 1N4007 (troque o diodo e leia a nova linha).
// Montagem:
//   GPIO7 -> [330R] -> no A ; no A -> anodo do diodo ; no A -> GPIO6 (ADC)
//   catodo do diodo (faixa) -> GPIO15
#include <stdio.h>
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "led_strip.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define GPIO_A    GPIO_NUM_7    // alimenta o lado do anodo (via resistor)
#define GPIO_K    GPIO_NUM_15   // alimenta o lado do catodo
#define ADC_UNIT  ADC_UNIT_1
#define ADC_CANAL ADC_CHANNEL_5 // GPIO6 = ADC1_CH5 no ESP32-S3
#define RGB_GPIO  GPIO_NUM_48   // LED RGB embutido (WS2812); em algumas placas e o GPIO38
#define BRILHO    40

static adc_oneshot_unit_handle_t adc;
static adc_cali_handle_t cali = NULL;
static led_strip_handle_t led;

// Media de 16 leituras, em mV.
static int ler_mv(void)
{
    int soma = 0;
    for (int i = 0; i < 16; i++) {
        int raw = 0;
        adc_oneshot_read(adc, ADC_CANAL, &raw);
        int mv = 0;
        if (cali) adc_cali_raw_to_voltage(cali, raw, &mv);
        else      mv = raw * 3100 / 4095;   // aproximacao se nao houver calibracao
        soma += mv;
        vTaskDelay(pdMS_TO_TICKS(2));
    }
    return soma / 16;
}

void app_main(void)
{
    gpio_config_t o = {0};
    o.pin_bit_mask = (1ULL << GPIO_A) | (1ULL << GPIO_K);
    o.mode = GPIO_MODE_OUTPUT;
    gpio_config(&o);
    gpio_set_level(GPIO_A, 0);
    gpio_set_level(GPIO_K, 0);

    adc_oneshot_unit_init_cfg_t unit_cfg = {0};
    unit_cfg.unit_id = ADC_UNIT;
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc));

    adc_oneshot_chan_cfg_t ch_cfg = {0};
    ch_cfg.atten = ADC_ATTEN_DB_12;         // faixa ~0 a 3,1 V
    ch_cfg.bitwidth = ADC_BITWIDTH_DEFAULT;
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, ADC_CANAL, &ch_cfg));

#if ADC_CALI_SCHEME_CURVE_FITTING_SUPPORTED
    adc_cali_curve_fitting_config_t cali_cfg = {0};
    cali_cfg.unit_id = ADC_UNIT;
    cali_cfg.atten = ADC_ATTEN_DB_12;
    cali_cfg.bitwidth = ADC_BITWIDTH_DEFAULT;
    if (adc_cali_create_scheme_curve_fitting(&cali_cfg, &cali) != ESP_OK) cali = NULL;
#endif

    // LED RGB: zera as structs e preenche campo a campo (compila com -Werror no IDF 6)
    led_strip_config_t strip_cfg = {};
    strip_cfg.strip_gpio_num = RGB_GPIO;
    strip_cfg.max_leds = 1;
    strip_cfg.led_pixel_format = LED_PIXEL_FORMAT_GRB;
    strip_cfg.led_model = LED_MODEL_WS2812;
    led_strip_rmt_config_t rmt_cfg = {};
    rmt_cfg.resolution_hz = 10 * 1000 * 1000;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_cfg, &rmt_cfg, &led));
    led_strip_clear(led);

    vTaskDelay(pdMS_TO_TICKS(500));
    int rodada = 0;

    for (;;) {
        rodada++;

        // DIRETO: GPIO7 = 3,3 V, GPIO15 = 0 V -> corrente do anodo pro catodo
        gpio_set_level(GPIO_K, 0);
        gpio_set_level(GPIO_A, 1);
        vTaskDelay(pdMS_TO_TICKS(100));
        int v_dir = ler_mv();

        // REVERSO: GPIO7 = 0 V, GPIO15 = 3,3 V -> diodo polarizado ao contrario
        gpio_set_level(GPIO_A, 0);
        gpio_set_level(GPIO_K, 1);
        vTaskDelay(pdMS_TO_TICKS(100));
        int v_rev = ler_mv();

        gpio_set_level(GPIO_K, 0);   // repouso

        printf("[%d] direto: V_A=%d mV (bom: ~600-800) | reverso: V_A=%d mV (bom: ~0)  =>  ",
               rodada, v_dir, v_rev);

        int ok = 0;
        int diff = v_dir > v_rev ? v_dir - v_rev : v_rev - v_dir;
        if (diff < 100) {
            printf("FIACAO: a leitura nao acompanha o GPIO7/GPIO15 (confira o fio do GPIO6 no no A e o resistor)\n");
        } else if (v_dir < 150) {
            printf("RUIM: em curto (nao segura tensao no sentido direto)\n");
        } else if (v_dir > 2500) {
            printf("RUIM: aberto (nao conduz) ou mal encaixado\n");
        } else if (v_rev > 1000) {
            printf("RUIM: conduz tambem no reverso (danificado)\n");
        } else if (v_dir >= 400 && v_dir <= 1000 && v_rev <= 300) {
            printf("OK: conduz no direto e bloqueia no reverso\n");
            ok = 1;
        } else {
            printf("SUSPEITO: valores fora do esperado, repita ou confira a montagem\n");
        }

        if (ok) {
            // OK: pisca o RGB em verde
            led_strip_set_pixel(led, 0, 0, BRILHO, 0);
            led_strip_refresh(led);
            vTaskDelay(pdMS_TO_TICKS(500));
            led_strip_clear(led);
            vTaskDelay(pdMS_TO_TICKS(1500));
        } else {
            led_strip_clear(led);
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}
