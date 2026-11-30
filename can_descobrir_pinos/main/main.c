// Descobre qual par (TX, RX) do ESP esta ligado ao modulo CAN (transceiver "burro").
// Usa o modo de auto-teste do TWAI: o ESP transmite um frame com "self-reception"
// e confere se ele proprio recebe o frame de volta pelo pino RX. Isso so acontece se
//   TX do ESP -> TXD do transceiver  e  RXD do transceiver -> RX do ESP.
// Nao precisa de outro no CAN na rede nem de multimetro.
#include <stdio.h>
#include "driver/twai.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Pinos candidatos. Comece com os dois pinos suspeitos; se nao achar, acrescente mais
// (cuidado: nao use pinos que ja tem outra funcao na placa, como saidas/entradas dos LEDs).
static const int CAND[] = { 17, 18 };
#define NCAND ((int)(sizeof(CAND) / sizeof(CAND[0])))

// Retorna 1 = recebeu o proprio frame (par OK), 0 = nao recebeu, -1 = falha ao iniciar.
static int tentar(int tx, int rx)
{
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)tx, (gpio_num_t)rx, TWAI_MODE_NO_ACK);
    twai_timing_config_t  t = TWAI_TIMING_CONFIG_500KBITS();
    twai_filter_config_t  f = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    if (twai_driver_install(&g, &t, &f) != ESP_OK) return -1;
    if (twai_start() != ESP_OK) { twai_driver_uninstall(); return -1; }

    int recebeu = 0;
    for (int i = 0; i < 5 && !recebeu; i++) {
        twai_message_t m = {0};
        m.identifier = 0x123;
        m.data_length_code = 2;
        m.data[0] = 0xAA;
        m.data[1] = (uint8_t)i;
        m.flags = TWAI_MSG_FLAG_SS | TWAI_MSG_FLAG_SELF;   // single shot + self-reception
        twai_transmit(&m, pdMS_TO_TICKS(100));

        twai_message_t r;
        if (twai_receive(&r, pdMS_TO_TICKS(200)) == ESP_OK && r.identifier == 0x123) recebeu = 1;
    }

    twai_status_info_t s;
    twai_get_status_info(&s);
    printf("    erros TX=%lu RX=%lu, erros de barramento=%lu, estado=%d\n",
           (unsigned long)s.tx_error_counter, (unsigned long)s.rx_error_counter,
           (unsigned long)s.bus_error_count, (int)s.state);

    twai_stop();
    twai_driver_uninstall();
    return recebeu;
}

void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(1000));
    for (;;) {
        printf("\n===== procurando TX/RX do modulo CAN =====\n");
        int achou = 0;
        for (int a = 0; a < NCAND; a++) {
            for (int b = 0; b < NCAND; b++) {
                if (a == b) continue;
                int tx = CAND[a], rx = CAND[b];
                printf("TX=GPIO%d, RX=GPIO%d ...\n", tx, rx);
                int r = tentar(tx, rx);
                if (r == 1)       { printf("  >>> FUNCIONOU: TX=GPIO%d, RX=GPIO%d <<<\n", tx, rx); achou = 1; }
                else if (r == 0)  printf("  nao recebeu o proprio frame\n");
                else              printf("  falha ao iniciar o TWAI nesses pinos\n");
                vTaskDelay(pdMS_TO_TICKS(200));
            }
        }
        if (!achou) printf("Nenhum par funcionou. Confira alimentacao do modulo, GND e pinos candidatos.\n");
        vTaskDelay(pdMS_TO_TICKS(4000));
    }
}
