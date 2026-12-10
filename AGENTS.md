# Gemensamma arbetsregler – Lampas Hotrod Garage

Gäller Codex, ChatGPT och andra medverkande agenter i detta repository. GitHub är gemensam källa för publicerat projektarbete. Följ även mer specifika instruktioner i underkataloger, samt användarens aktuella uppdrag.

## Före arbetet
1. Kontrollera aktuell gren, arbetskatalog och lokala ändringar. Hämta senaste publicerade läget om nätåtkomst finns. Skriv inte över, återställ eller kasta andras arbete.
2. Läs `STATUS.md`, `DECISIONS.md`, `README.md` och de befintliga dokument som länkas där. Kontrollera kod och tester, öppna issues, pull requests och publicerade arbetsgrenar. Utgå inte enbart från tidigare chattar.
3. Kontrollera om uppgiften redan är klar, pågående eller blockerad. Återanvänd befintlig implementation. Om annan arbetar på samma uppgift: samordna innan parallella ändringar.
4. Använd ett befintligt GitHub-issue för uppgiften om det finns, annars skapa ett för arbete som behöver samordning. Markera pågående arbete med kommentar: ansvarig/agent, omfattning, gren och nästa kontroll. Om GitHub inte går att nå, ange det tydligt; anta inte att uppgiften är ledig.

## Under och efter arbetet
- Ändra bara det som ingår i uppdraget. Behåll befintliga tekniska beslut tills de uttryckligen ändras av användaren; dokumentera nya beslut med datum, källa och eventuell ersatt lösning.
- Håll befintlig test-/arbetslista uppdaterad i stället för att duplicera den. STATUS.md är en kort aktuell sammanfattning och pekar på detaljerna; DECISIONS.md är ett beslutsregister eller index till den befintliga beslutskällan.
- Efter varje arbetsuppgift: uppdatera STATUS.md, relevant test-/arbetslista och vid behov DECISIONS.md tillsammans med ändringen. Skriv vad som faktiskt gjorts, vad som har testats (metod, resultat, miljö), vad som inte testats, ansvarig, blockerare och nästa steg. Ange datum och referens till issue/PR eller commit när möjligt.
- Skilj på verifierad kod, simulering, bänktest och verklig maskin-/fordonsverifiering. Skilj också på uppmätt värde, tillverkarspecifikation, uppskattning, inköp, leverans och installation. Markera inte något som klart utan belägg.
- Publicera godkända ändringar inklusive dokumentation på den avsedda delade grenen eller i PR enligt projektets arbetsflöde. Lämna inte en uppgift som rapporterat publicerad om den bara finns lokalt. Pusha inte orelaterade lokala ändringar, hemligheter eller ej godkända ändringar. Ingen automatisk merge av andras arbete utan godkännande.
- Uppdatera issue med resultat och kvarstående prov; stäng först när dess kriterier är uppfyllda. Återrapportera med kort sammanfattning, testresultat, länkar och eventuell väntan på användaren.

Säkerhetskritisk styrning kräver separat verifiering; simulering eller lyckad kompilering är inte godkännande för drift.

## Gemensamma regler för projektarbetet

1. Läs `STATUS.md` och `DECISIONS.md` innan du påbörjar nytt arbete.
2. Kontrollera befintliga arbetsgrenar, issues och pull requests för att undvika dubbelarbete.
3. Uppdatera `STATUS.md` i samma arbetsgren som implementationen.
4. Dokumentera konstruktionsbeslut i `DECISIONS.md` eller i det beslutsregister som filen hänvisar till.
5. Ändra tidigare fastställda beslut endast efter godkännande.
6. Skilj uppmätta värden, tillverkarspecifikationer, beräkningar och uppskattningar åt.
7. Skilj simulering, kompilering, kodtest, bänkprov och fysisk verifiering åt.
8. Dokumentera lokalt arbete som ännu inte publicerats och ange var det finns.
9. Skilj planerade inköp, beställt material och mottaget material åt.
10. Redovisa blockerare, nästa prioriterade steg och vad Christoffer behöver göra.
11. Gör inga automatiska sammanfogningar utan godkännande.
