// Teste go/no-go de 3 MOSFETs IRLZ44N com ESP32-S3.
// Ligacao de cada transistor (veja o README):
//   GATE  -> [100R] -> GPIO_GATE
//   GATE  -> [10k]  -> GND        (gate nunca fica flutuando)
//   SOURCE-> GND
//   DRAIN -> GPIO_DRENO           (o pull-up INTERNO faz o papel de carga)
#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "TESTE";

#define N 3
// Pinos livres no ESP32-S3 (nao usa strapping 0/3/45/46, nem USB 19/20, nem CAN 4/5)
static const gpio_num_t GATE[N]  = { GPIO_NUM_6,  GPIO_NUM_7,  GPIO_NUM_15 };
static const gpio_num_t DRENO[N] = { GPIO_NUM_17, GPIO_NUM_18, GPIO_NUM_8  };

static void configurar(void)
{
    for (int i = 0; i < N; i++) {
        gpio_config_t g = {0};
        g.pin_bit_mask = 1ULL << GATE[i];
        g.mode = GPIO_MODE_OUTPUT;
        gpio_config(&g);
        gpio_set_level(GATE[i], 0);

        gpio_config_t d = {0};
        d.pin_bit_mask = 1ULL << DRENO[i];
        d.mode = GPIO_MODE_INPUT;
        d.pull_up_en = GPIO_PULLUP_ENABLE;   // dreno "sobe" sozinho quando o MOSFET esta desligado
        gpio_config(&d);
    }
}

// Retorna 1 se OK. Imprime o diagnostico.
static int testar(int i)
{
    // 1) Gate em 0: o MOSFET deve estar DESLIGADO -> dreno sobe (le 1)
    gpio_set_level(GATE[i], 0);
    vTaskDelay(pdMS_TO_TICKS(50));
    int dreno_off = gpio_get_level(DRENO[i]);

    // 2) Gate em 1 (3,3 V): o MOSFET deve LIGAR -> dreno vai a GND (le 0)
    gpio_set_level(GATE[i], 1);
    vTaskDelay(pdMS_TO_TICKS(50));
    int dreno_on = gpio_get_level(DRENO[i]);

    gpio_set_level(GATE[i], 0);

    if (dreno_off == 1 && dreno_on == 0) {
        ESP_LOGI(TAG, "Transistor %d: OK (desliga e liga)", i + 1);
        return 1;
    }
    if (dreno_off == 0) {
        ESP_LOGE(TAG, "Transistor %d: RUIM - dreno em 0 com gate desligado (dreno-source em curto?)", i + 1);
    } else {
        ESP_LOGE(TAG, "Transistor %d: RUIM - nao liga com 3,3 V no gate (gate/oxido queimado, aberto ou fiacao errada)", i + 1);
    }
    return 0;
}

void app_main(void)
{
    configurar();
    vTaskDelay(pdMS_TO_TICKS(500));
    for (;;) {
        printf("\n===== teste IRLZ44N =====\n");
        int ok = 0;
        for (int i = 0; i < N; i++) ok += testar(i);
        printf("Resultado: %d/%d OK\n", ok, N);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
