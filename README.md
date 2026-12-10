# Volvo LIN Buttons

Isolerat bänkprov av Volvo-rattknappar med ESP32-S3 och NCV7329. Vänsterblock **31443498** och högerblock **31443499** sitter ihop via den vita 4-poliga länken. Alla 14 knappar kunde avläsas repeterbart på bänken. [Knappmappning](docs/knappmappning.md) · [Testresultat](docs/testresultat.md) · [Projektstatus](STATUS.md)

## Hårdvara på den provade bänken

| Anslutning | Provad koppling |
|---|---|
| ESP32-S3 → NCV7329 | GPIO17 → TXD, GPIO18 ← RXD, GPIO16 → EN |
| RXD | 10 kΩ pull-up till 3,3 V. 3,3 V uppmätt i vila. |
| Vänsterblockets lösa 3-poliga kontakt | Röd/vit +12 V, grå/brun LIN, gul jord på det uppmätta exemplaret |
| Matning | USB till Waveshare ESP32-S3-DEV-KIT-N16R8, strömbegränsad 12 V till knappblock och transceiver, gemensam jord |

Utgå från märkning och uppmätta funktioner på det egna exemplaret. Håll bilens nät och SRS utanför bänkprovet. LIN och 12 V ansluts via transceivern. [Volvo SPA-schema, PDF-sida 107](https://static.nhtsa.gov/odi/tsbs/2023/MC-10236766-9999.pdf#page=107) · [NCV7329 MASTER](https://docs.soldered.com/ncv7329/hardware/)

## Bygg och läs knappstatus

Öppna `lin-ratt-bankprov-v0_2/lin-ratt-bankprov-v0_2.ino` i Arduino IDE. Välj **ESP32S3 Dev Module**, 16 MB flash och USB CDC On Boot av för CH343. Skissen använder RMT från Espressifs ESP32-kortpaket med ESP-IDF 5.

Öppna seriell terminal vid 115 200 baud med LF. `poll 7 7 10 100` skickar tio LIN-headrar till decimal-ID 7 med antagen svarslängd sju databyte. LIN kör vid 19 200 baud. `stop` avbryter serien. Headern innehåller break, synkbyte och PID. Skissen skickar headrar och lyssnar på svar. Den skiljer `ECHO_ONLY` från byte som följer efter ekot i `RESPONSE_CANDIDATE` och skriver ut resultat för klassisk och utökad checksumma.

Det befintliga Python-verktyget `tools/lin-button-capture.py` använder pyserial och COM4 och sparar i `work/<namn>/`. Skapa `work/` och kör `python tools/lin-button-capture.py <nytt-namn>` från reporoten. Verktyget läser `0x07`, `0x09` och `0x10`, loggar etappen från `phase.txt` i fångstmappen och stannar vid etappen `slut` eller efter högst tre minuter.

Projektets egen kod omfattas av [MIT-licensen](LICENSE).

## Prova den gemensamma stiftplanen separat

Bygg den fristående skissen med profilen `LAMPAS_SHARED_S3_LIN` för att prova RMT TX på GPIO4, UART2 RX på GPIO5 och EN på GPIO16. Ordinarie bygge använder fortfarande de bänkverifierade GPIO17/18 med UART1. Välj kortalternativen från byggavsnittet ovan. Exempel med Arduino CLI från repots rot.

```sh
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=16M,CDCOnBoot=default,PSRAM=disabled \
  --build-property compiler.cpp.extra_flags=-DLAMPAS_SHARED_S3_LIN lin-ratt-bankprov-v0_2
```

Stäng av bänkmatningen innan TXD/RXD flyttas. Använd samma pull-up, matning och jord som i den tidigare bänkkopplingen. Kör först adaptereko, därefter `poll 7 7 10 100` med knappblocken anslutna. Jämför PID, datalängd, utökad checksumma och byte/bit för varje knapp mot [knappmappningen](docs/knappmappning.md). Kör sedan [CAN-Dash:s gemensamma bänkbygge](https://github.com/lampa88/Can-dash/pull/3) för prov med GPS och CAN samtidigt. Fysisk stiftning återstår att bekräfta. [Arbetsärende #2](https://github.com/lampa88/Volvo-LIN-Buttons/issues/2).
