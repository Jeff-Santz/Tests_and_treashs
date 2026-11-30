# Teste de 3 MOSFETs IRLZ44N (ESP32-S3)

## Pinagem do IRLZ44N (TO-220, de frente, texto voltado pra voce, pernas pra baixo)
G (gate) | D (dreno) | S (source). A aba metalica e ligada ao DRENO.

## Ligacao (repita para cada transistor)
| Transistor | GATE (via 100 ohm) | DRENO (direto) |
|---|---|---|
| 1 | GPIO6  | GPIO17 |
| 2 | GPIO7  | GPIO18 |
| 3 | GPIO15 | GPIO8  |

Para cada um:
- GATE -> resistor 100 ohm -> GPIO de gate. Tambem GATE -> resistor 10k -> GND.
- SOURCE -> GND do ESP.
- DRENO -> GPIO de dreno (sem resistor: o pull-up interno ja serve).
- Nao precisa de fonte externa nem de carga. Tudo fica em 3,3 V.

## Como rodar
    idf.py set-target esp32s3
    idf.py build flash monitor

## Resultado esperado (cada transistor)
- `OK` = desliga com gate em 0 e liga com 3,3 V.
- `RUIM - dreno em 0 com gate desligado` = dreno e source em curto.
- `RUIM - nao liga` = gate queimado/aberto ou fiacao errada. Antes de descartar, confira o G/D/S.

## Limites do teste
Ele so diz se o transistor *chaveia*. Nao mede Rds(on) nem corrente.
E um teste go/no-go, bom para separar um transistor morto de um vivo.

## Mecanismo (resumo)
O MOSFET e uma chave controlada por TENSAO. Quando Vgs (gate menos source) passa de ~1-2 V (Vgs(th)), forma-se um canal condutor entre dreno e source. O IRLZ44N e "logic level": com 3,3 V ja conduz forte. Sem tensao no gate, o canal some e o dreno fica isolado. O gate quase nao puxa corrente (e um capacitor), por isso o resistor de 100 ohm so limita o pico de carga e o de 10k garante que o gate descarregue.
