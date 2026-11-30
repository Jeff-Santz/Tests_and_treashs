// Teste de UM IRLZ44N por vez (troque o transistor e leia o novo resultado).
// Montagem (veja o README):
//   3V3 -> [330R] -> LED(anodo) ; LED(catodo) -> DRENO
//   DRENO -> GPIO_DRENO (leitura)
//   GPIO_GATE -> [100R] -> GATE ; GATE -> [10k] -> GND
//   SOURCE -> GND
#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define GPIO_GATE  GPIO_NUM_6
#define GPIO_DRENO GPIO_NUM_17

void app_main(void)
{
    gpio_config_t g = {0};
    g.pin_bit_mask = 1ULL << GPIO_GATE;
    g.mode = GPIO_MODE_OUTPUT;
    gpio_config(&g);
    gpio_set_level(GPIO_GATE, 0);

    gpio_config_t d = {0};
    d.pin_bit_mask = 1ULL << GPIO_DRENO;
    d.mode = GPIO_MODE_INPUT;       // sem pull-up: quem puxa o dreno pra cima e' o LED+resistor
    gpio_config(&d);

    vTaskDelay(pdMS_TO_TICKS(500));
    int rodada = 0;

    for (;;) {
        rodada++;

        // Passo 1: gate em 0 V -> transistor DESLIGADO -> dreno sobe (le 1), LED apagado
        gpio_set_level(GPIO_GATE, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
        int dreno_off = gpio_get_level(GPIO_DRENO);

        // Passo 2: gate em 3,3 V -> transistor LIGADO -> dreno desce (le 0), LED aceso
        gpio_set_level(GPIO_GATE, 1);
        vTaskDelay(pdMS_TO_TICKS(1000));
        int dreno_on = gpio_get_level(GPIO_DRENO);

        gpio_set_level(GPIO_GATE, 0);

        printf("[%d] gate=0 -> dreno=%d (esperado 1) | gate=3,3V -> dreno=%d (esperado 0)  =>  ",
               rodada, dreno_off, dreno_on);

        if (dreno_off == 1 && dreno_on == 0) {
            printf("OK: desliga e liga\n");
        } else if (dreno_off == 0) {
            printf("RUIM: dreno em 0 mesmo com gate desligado (dreno-source em curto)\n");
        } else {
            printf("RUIM: nao liga (gate queimado, transistor ausente ou fiacao G/D/S errada)\n");
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
