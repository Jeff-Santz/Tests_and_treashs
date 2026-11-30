# Tests and Treashs

Testes de bancada (ESP32-S3 + ESP-IDF 6) para componentes e placas do Projeto Integrativo. Cada pasta e um projeto ESP-IDF independente:

| Pasta | O que testa |
|---|---|
| `irlz44n_1_transistor/` | 1 IRLZ44N por vez: LED + leitura do dreno (liga/desliga) |
| `irlz44n_3_transistores/` | 3 IRLZ44N de uma vez, sem LED (pull-up interno) |
| `diodo_1n4007/` | Diodo 1N4007: tensao direta/reversa pelo ADC, RGB pisca verde se OK |
| `can_descobrir_pinos/` | Descobre qual par TX/RX do ESP esta ligado ao modulo CAN (auto-teste TWAI) |

Esquemas em `docs/`.

Cada projeto: `idf.py set-target esp32s3 && idf.py build flash monitor` (veja o README de cada pasta).
Nada aqui foi validado alem do uso na bancada; sao testes go/no-go, nao medicoes de precisao.
