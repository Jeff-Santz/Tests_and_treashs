# Teste de 1 IRLZ44N por vez (ESP32-S3)

## Pinagem do IRLZ44N (de frente: texto pra voce, pernas pra baixo)
G (gate) | D (dreno) | S (source). A aba de metal e o DRENO.

## Montagem (fica fixa; so troque o transistor)
- 3V3 -> resistor 330 ohm -> anodo do LED (perna maior).
- Catodo do LED -> DRENO do transistor.
- DRENO tambem -> GPIO17 (leitura).
- GPIO6 -> resistor 100 ohm -> GATE.
- GATE -> resistor 10k -> GND.
- SOURCE -> GND do ESP.
Tudo em 3,3 V, sem fonte externa.

## Rodar
    idf.py set-target esp32s3
    idf.py build flash monitor

## Cada rodada (a cada ~3 s)
1. Gate em 0 V: transistor desligado, LED apagado, dreno le 1.
2. Gate em 3,3 V: transistor ligado, LED aceso, dreno le 0.
3. Imprime OK ou RUIM com o motivo.
Troque o transistor e leia a proxima linha.

## Leitura dos resultados
- OK: chaveia como esperado.
- RUIM, dreno em 0 com gate desligado: dreno-source em curto.
- RUIM, nao liga: gate queimado, transistor mal encaixado ou G/D/S trocados. (Sem transistor nenhum, tambem aparece este.)

Limite: mede se chaveia, nao mede Rds(on) nem corrente.
