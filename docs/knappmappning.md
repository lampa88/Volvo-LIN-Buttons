# Volvo LIN-rattknappar – uppmätt mappning

Isolerat bänkprov den 4 december 2026 med vänsterblock **31443498** och högerblock **31443499**, sammanlänkade via den vita 4-poliga kontakten.

Alla 14 knappar avläses i samma LIN-svar vid **19 200 baud**, med **ID 0x07**, **PID 0x47**, **7 databyte** och **utökad checksumma**. Första databyten är **byte 1** i tabellen och **data[0]** i kod. Bitar räknas från **0** inom varje byte, där bit 0 har mask 0x01. Knappbiten är 1 vid tryck och under håll, och 0 i vila och efter släpp.

| Block | Knapp | LIN-databyte (1–7) | Bit (0–7) | Hexmask | Rålogg |
|---|---|---:|---:|---|---|
| Vänster | Plus | 7 | 4 | 0x10 | [Logg](logs/Volvo-LIN-vansterblock-plus-19200.txt) |
| Vänster | Minus | 2 | 5 | 0x20 | [Logg](logs/Volvo-LIN-vansterblock-minus-19200.txt) |
| Vänster | Pil vänster | 2 | 4 | 0x10 | [Logg](logs/Volvo-LIN-vansterblock-vansterpil-19200.txt) |
| Vänster | Pil höger | 5 | 6 | 0x40 | [Logg](logs/Volvo-LIN-vansterblock-hogerpil-19200.txt) |
| Vänster | Farthållarknapp (mitten) | 4 | 4 | 0x10 | [Logg](logs/Volvo-LIN-vansterblock-farthallare-mitten-19200.txt) |
| Vänster | Övre knappen (två streck) | 2 | 6 | 0x40 | [Logg](logs/Volvo-LIN-vansterblock-ovre-tva-streck-19200.txt) |
| Vänster | Tre streck | 2 | 7 | 0x80 | [Logg](logs/Volvo-LIN-vansterblock-tre-streck-19200.txt) |
| Höger | Pil vänster | 4 | 6 | 0x40 | [Logg](logs/Volvo-LIN-vansterpil-19200.txt) |
| Höger | Pil höger | 4 | 7 | 0x80 | [Logg](logs/Volvo-LIN-hogerpil-19200.txt) |
| Höger | Pil upp | 5 | 1 | 0x02 | [Logg](logs/Volvo-LIN-uppatpil-19200.txt) |
| Höger | Pil ner | 5 | 0 | 0x01 | [Logg](logs/Volvo-LIN-nedatpil-19200.txt) |
| Höger | Mittenknapp (ring) | 4 | 5 | 0x20 | [Logg](logs/Volvo-LIN-mittenknapp-ring-19200.txt) |
| Höger | Tal | 5 | 2 | 0x04 | [Logg](logs/Volvo-LIN-talknapp-19200.txt) |
| Höger | Meny | 5 | 3 | 0x08 | [Logg](logs/Volvo-LIN-menyknapp-19200.txt) |

Varje mask verifierades mot två separata cykler med tryck, håll och släpp. Testa masken inom respektive byte eftersom övriga bitar kan variera. Exempel för knappen med tre streck: (data[1] & 0x80) != 0.

Tabellen beskriver den uppmätta LIN-signalen. MaxxECU-integrationen återstår.
