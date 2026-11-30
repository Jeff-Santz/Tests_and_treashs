# Teste de 1 diodo 1N4007 (ESP32-S3)

## Montagem
- GPIO7 -> resistor 330 ohm -> anodo do diodo (perna SEM faixa).
- Do mesmo no (resistor + anodo) -> GPIO6 (le a tensao no ADC).
- Catodo do diodo (perna COM faixa cinza) -> GPIO15.
Tudo em 3,3 V. Sem fonte externa.

## Rodar
    idf.py set-target esp32s3
    idf.py build flash monitor

## O que o teste faz (a cada ~2,5 s)
1. Direto: GPIO7=3,3 V, GPIO15=0 V. Corrente de ~8 mA do anodo pro catodo. V_A = Vf (~0,6 a 0,8 V se bom).
2. Reverso: GPIO7=0 V, GPIO15=3,3 V. Diodo bloqueia, V_A ~0 V se bom.
3. Imprime OK, RUIM (curto, aberto ou conduz no reverso) ou SUSPEITO.

## Limites
O ADC do ESP32-S3 nao e de precisao (dezenas de mV de erro, pior perto de 0 V).
Nao testa tensao de ruptura (1000 V) nem corrente maxima; so se conduz num sentido e bloqueia no outro.

## RGB embutido
Se o diodo der OK, o LED RGB (GPIO48) pisca em verde. Se sua placa tiver o RGB em outro pino (ex.: GPIO38), mude `RGB_GPIO` no main.c.
A primeira compilacao baixa o componente led_strip (precisa de internet).

## Verificacao da propria montagem (sem diodo)
- Sem o diodo: direto ~3300 mV, reverso ~0.
- Com um fio no lugar do diodo: direto ~0, reverso ~3300 mV.
Se isso nao bater, a fiacao (GPIO6 no no A, resistor no GPIO7) esta errada.
