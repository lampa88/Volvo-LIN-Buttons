# Testresultat

## Värddator · 2026-12-05

Det befintliga C++-testet kördes på Windows med GCC och `-std=c++11 -Wall -Wextra -Werror`. Resultat `SIMULATED host checks: PID, checksum, header and echo passed.`

```bash
g++ -std=c++11 -Wall -Wextra -Werror lin-ratt-bankprov-v0_2/tests/test_protocol.cpp -o lin-test
./lin-test
```

## Isolerat bänkprov · 2026-12-04

- Adapterns [ekoprov](logs/adapter-eko.txt) utan knappblock gav `ECHO_ONLY` på `0x12`. Med knappblocken matade gav [ID-sökningen](logs/id-sokning-19200.txt) svar efter ekot på bland annat `0x07`, `0x09` och `0x10`. Uppföljande avläsning visade utökad checksumma med 7, 4 respektive 7 databyte.
- Varje knapp trycktes, hölls inne och släpptes separat. Två cykler per knapp syns i de byte och bitar som anges i [mappningen](knappmappning.md). Checksummor och bitövergångar kontrollerades om från fångsterna vid inventeringen.
- [Belysningsprov](logs/pwm-under-avlasning.txt). Multimetern visade 0 V DC på PWM-ledaren. `0x07` gav 67 svar med giltig utökad checksumma och ett ensamt header-eko.

| Block | Knapp | Svar på `0x07` med giltig utökad checksumma | Verifierade cykler |
| --- | --- | ---: | ---: |
| Vänster | Plus | 130 | 2 |
| Vänster | Minus | 132 | 2 |
| Vänster | Pil vänster | 196 | 2 |
| Vänster | Pil höger | 166 | 2 |
| Vänster | Farthållarknapp (mitten) | 250 | 2 |
| Vänster | Övre knappen (två streck) | 126 | 2 |
| Vänster | Tre streck | 126 | 2 |
| Höger | Pil vänster | 133 | 2 |
| Höger | Pil höger | 169 | 2 |
| Höger | Pil upp | 125 | 2 |
| Höger | Pil ner | 163 | 2 |
| Höger | Mittenknapp (ring) | 129 | 2 |
| Höger | Tal | 123 | 2 |
| Höger | Meny | 123 | 2 |

Loggutdragen bevarar relativa tider, provfaser, ID, PID, råbytes och checksummeuppgifter. Endast strukturerade LIN-rader ingår. Lokala klockslag och terminalrader har tagits bort.

## Återstår

- [ ] Identifiera och verifiera eventuell styrning av knappbelysningen på den isolerade bänken.
- [ ] Verifiera integration med MaxxECU som ett separat prov.
- [ ] Utvärdera installation och kablage i en separat uppgift.
