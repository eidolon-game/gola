# Miglioramenti continui (elenco vivo)

Brendon, 21 nov: «Trova il modo per migliorare perennemente il gioco con le risorse che hai.»

## Il metodo
1. **Due corsie, mai ferme.**
   - **Corsia A, con la RAM libera** (almeno 5-6 GB, di notte o quando Brendon non usa il PC): compilazione, prove da giocatore (`prova_umana.ps1`), foto, prestazioni, grafica.
   - **Corsia B, con la RAM occupata**: storie, dialoghi, eventi, sezioni del dungeon in testo, codice da compilare dopo, documenti.
2. **Un ciclo ogni 30 minuti** (promemoria della sessione):
   - guardo la RAM e scelgo la corsia;
   - prendo la prima voce non fatta della corsia, la porto in fondo per bene e la segno fatta;
   - aggiungo qui i difetti nuovi trovati nelle foto e nei registri.
3. **Ogni prova produce voci nuove**: guardo tutte le foto; ogni difetto visibile diventa una riga qui, in cima alla corsia A.
4. **Un lavoro alla volta, finito bene**: una voce si chiude solo se è verificata (foto, registro o collaudo), non quando il codice è scritto.
5. **Di notte** (turno delle 01:03) la corsia A ha la precedenza: il PC è libero.
6. Ogni voce chiusa va in commit. Ogni tanto mando a Brendon un prima/dopo.

## Corsia A — serve la RAM (in ordine)
- [ ] Compilare il motore delle storie (`GolaStorie.cpp`) e provarlo: storie che partono, comparse, scelte, esiti, battute, oggetti nascosti.
- [ ] Prestazioni di Soglia: ombre del sole a 11,5 ms (stanotte 3 ms). Una prova breve con `-dpcvars=r.EmitMeshDrawEvents=1` dice quali modelli pesano. Sospetti: abeti in città con aghi mascherati, capelli MakeHuman, terreno più fine.
- [ ] Rimisurare gli fps con bosco a 2600 alberi e al massimo 85 abeti veri (obiettivo: almeno quelli di stanotte, 45-65).
- [ ] Verificare in foto: cascate nella Gola (non devono sporgere dall'orlo), foschia nel pozzo, prato in città, monti col materiale a pendenza.
- [ ] Il collaudo completo (134/137 stanotte) con le correzioni della Pietra del Ritorno e del primo passo.
- [ ] Il materiale dell'erba resta grigio al primo avvio dopo una modifica: scaldare la cache degli shader con una camminata lunga dopo ogni cambio di materiale.
- [ ] Case: muri piatti e sfocati, aspetto da cartone.
- [ ] Gola vista da lontano: resta un disco piatto. Idee: rilievo vero sulla parete opposta, cascate visibili, luce radente.
- [ ] Corpo del giocatore: nel creatore il volto è bianco al primo scatto, e il corpo di prova (demone col sombrero) è rozzo.

## Corsia B — senza RAM (in ordine)
- [ ] Incontri per bioma, piani 51-100: Pietra che Respira, Sole Nero, Tempo Rotto, Ventre, Bocca (2 per bioma).
- [ ] Storie per i personaggi rimasti senza: Ghorza, Nerys, Tam, Hilde, Vedova Irma (senza svelare la Badessa).
- [ ] Confidenze per Orwen, Padre Aldo, Sela, Brannock, Hilde.
- [ ] Battute dei personaggi per gli esiti della seconda e terza serie e degli incontri per bioma.
- [ ] Meccaniche vere al posto dei ripieghi (codice): pedinamento, orme da seguire, furtività, duello non mortale, segni di gesso, prezzi delle botteghe dai segni `stoprezzi`.
- [ ] Diario delle storie nell'interfaccia: storie in corso, obiettivo della fase, storie concluse con l'esito.
- [ ] Dungeon a sezioni (dopo Soglia), in testo: standard delle porte e prime 14 sezioni delle Cripte (`Docs\DUNGEON_SEZIONI.md`).
- [ ] Lettere della posta del rifugio ogni 10 giorni, ognuna scritta.
- [ ] Storie del seguito: il seme d'oro di Sylvareth, casa Lanzi e la diga, Pippo che scende da solo, Ilwen sulle mura.

## Fatto
- [x] 21 nov: struttura delle storie, 14 storie, 25 eventi e incontri, 4 confidenze, battute; motore scritto (da compilare).
- [x] 21 nov: estetica di Soglia, prima parte (nuvole, erba viva, prato, monti, Gola a fasce, cascate, personaggi con un nome su MakeHuman).
