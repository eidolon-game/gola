# La Gola — il finale (idea di Brendon, 6 nov 2026)

Si arriva al finale scendendo dopo aver ucciso Erebo e Nyx al piano 100. Il finale ha **tre fasi**: la prima al piano 101, le altre due fuori. Tra la prima e la seconda c'è il villaggio.

## Fase 1 — Piano 101, il fondo
- In fondo alla Gola non c'è il Cuore del Patto: c'è una culla di sale. Accanto c'è **Abel**, il tuo fratellino, alto come un uomo: è il Signore dello Xilabà.
- Se Mira è viva (karma positivo), Abel l'ha portata giù con sé e la **pugnala** davanti a te.
- **Lo scontro.** Abel attacca con:
  - pugnalate rapide;
  - un pugnale d'ossidiana lanciato;
  - uno scatto dall'ombra;
  - un colpo imparabile "dall'angolo non spazzato".
- **A un terzo della vita rivela la verità.** La parte finale della Gola è un **gigante** addormentato, e lui lo sta risvegliando per dominare il mondo. Ha già **infettato tutto il villaggio**: sono suoi servi. Poi sale nel buio.

## Il villaggio
- Torni a Soglia. Tutti gli abitanti e gli NPC hanno gli occhi neri e ti attaccano. **Devi sconfiggerli tutti.**
- Arrivano a ondate. Ogni tanto compare il conto dei servi rimasti.
- **Karma positivo:** a un terzo dei servi sconfitti, tuo padre **Isaia** si para davanti a tua madre **Eva** per salvarla dalla folla.
  - Provi a raggiungerli, ma sono troppi e non fai in tempo: quando arrivi Isaia è a terra sulla soglia di casa.
  - Eva si salva: è scappata verso il Tempio.

## Fase 2 — Il gigante (fuori)
- Quando il villaggio è caduto, Abel tira fuori il gigante dalla Gola: esce dal pozzo in mezzo alla piazza, con Abel sulla spalla.
- **Scontro a tasti a tempo (quick time event).** Sette prompt di fila, sempre più veloci:
  - ATTACCA (clic sinistro);
  - SCHIVA (spazio);
  - AFFERRA (E).
- Se sbagli o sei troppo lento, il colpo ti prende e il prompt si ripete.
- All'ultimo affondi la lama nell'occhio: il gigante cade all'indietro nel pozzo, a bocca aperta.

## Fase 3 — Dentro il gigante (fuori)
- Gli scivoli dentro dalla gola: dentro è caldo e batte.
- **Squarci tre vene grosse come tronchi**, poi **dai fuoco al cuore**. Il gigante brucia da dentro.
- **Abel esce dal fuoco**, nero, con il pugnale fuso alla mano: lo finisci.
- Muore: per un momento ha di nuovo la faccia di un neonato, poi si sbriciola in sale nero.

## Dopo
- Se Mira è stata pugnalata, la porti in braccio e ti ricorda la zuppa: «...me l'avevi promesso...». Le dici di sì e muore tra le tue braccia.
- Se Eva si è salvata, ti aspetta sui gradini del Tempio: è l'unica cosa rimasta di casa.

## Nel codice
- **File:** `GolaFinale.cpp`.
- **Collegamenti:**
  - la porta del piano 100 porta al finale;
  - i tasti a tempo compaiono al centro dello schermo con una barra del tempo.
- **Collaudo:** prova 83 (finale completo).
- **Da fare:**
  - modelli veri per Abel e per il gigante (ora c'è un modello segnaposto per Abel e forme semplici per il gigante);
  - vere animazioni per la cutscene e per i tasti a tempo;
  - il finale con karma negativo.
