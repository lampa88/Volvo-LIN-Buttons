# Tekniska beslut – Volvo LIN Buttons

| Datum | Beslut eller verifierad grund | Källa |
| --- | --- | --- |
| 2026-12-04 | Behåll bänkskissen v0.2 med RMT-header och UART1-mottagning. Använd separata eko- och svarsuppgifter. | [Skiss](lin-ratt-bankprov-v0_2/) · [Testresultat](docs/testresultat.md) |
| 2026-12-04 | Knappstatus avläses vid 19 200 baud i ID `0x07`, PID `0x47`, med sju databyte och utökad checksumma. | [Knappmappning](docs/knappmappning.md) |
| 2026-12-05 | Eget publikt GitHub-repo för LIN-arbetet. MIT för projektets egen kod. Gemensam arbetsstandard via `AGENTS.md`, `STATUS.md` och detta beslutsregister. | Projektägarens instruktion |
