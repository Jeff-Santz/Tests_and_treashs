# Descobrir TX/RX do modulo CAN "burro" (ESP32-S3)

## O que faz
Testa cada par (TX, RX) entre os pinos candidatos (padrao: GPIO17 e GPIO18) em modo de
auto-teste (TWAI_MODE_NO_ACK). O ESP envia um frame e confere se recebe o mesmo frame de volta
pelo RX. So funciona no par certo. Nao precisa de outro no na rede, nem de multimetro.

## Antes de ligar
- Confira a tensao do modulo: SN65HVD230 (3,3 V) ou TJA1050 (5 V). O pino VCC do footprint
  pode estar em 5 V (era para o MCP2515). 5 V num transceiver de 3,3 V queima, e RX de 5 V
  entrando no ESP tambem e perigoso.
- Se o seu modulo tem o resistor de 120 ohm no proprio modulo, deixe.

## Rodar
    idf.py set-target esp32s3
    idf.py build flash monitor

## Resultado
`>>> FUNCIONOU: TX=GPIOx, RX=GPIOy <<<` -> use esses pinos no firmware do semaforo
(no componente can_bus, onde ficam TX/RX).
Se nenhum funcionar: modulo sem alimentacao/GND, pino candidato errado (acrescente em CAND[])
ou modulo com problema.
