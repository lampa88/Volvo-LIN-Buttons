# Projektstatus – Volvo LIN Buttons

Uppdaterad 2026-12-05 av Codex efter inventering av den färdiga bänkskissen och lokala loggar.

- **Verifierat på bänken 2026-12-04.** De sammankopplade knappblocken svarade vid 19 200 baud. Alla 14 knappar kartlades med två tryck, håll och släpp per knapp i ID `0x07`/PID `0x47`, sju databyte med utökad checksumma. [Knappmappning](docs/knappmappning.md)
- **Verifierat på värddatorn 2026-12-05.** Det befintliga C++-testet passerade för PID, checksumma, headertiming och ekotolkning. De publicerade svarens checksummor och båda knappcyklerna kontrollerades om från loggarna. [Testresultat](docs/testresultat.md)
- **Öppet.** Belysningskommandot är okänt. Ingen synlig startblinkning observerades och multimetern visade 0 V DC på PWM-ledaren under vanlig knappavläsning. Nästa isolerade prov kräver identifiering av LED-drivningen eller en verifierad logg för samma block. MaxxECU-integration och prov i fordon återstår.

## Gemensamma arbetsregler 2026-12-10

De gemensamma arbetsreglerna har kompletterats i [AGENTS.md](AGENTS.md). Förslaget gäller projektets arbetssätt. Nästa steg är Christoffers granskning av ändringen.

## Gemensam ESP32-S3-bänk 2026-12-10

V0.2 har ett opt-in-bygge för RMT TX GPIO4, UART2 RX GPIO5 och EN GPIO16. Ordinarie bygge använder den provade kopplingen på GPIO17/18 och UART1. GCC-protokollprovet och Arduino-byggena för båda stiftprofilerna passerade på Linux. Christoffer provar omkopplad LIN separat och sedan tillsammans med GPS och CAN. [Testlista](docs/testresultat.md) · [Arbetsärende #2](https://github.com/lampa88/Volvo-LIN-Buttons/issues/2).
