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
- [ ] SOGLIA A IMBUTO (Brendon, 22 nov notte): 1) terreno a spirale che scende verso la Gola; 2) molo della Gilda dei Discensori sul vuoto (gru, gabbia, catene, banco); 3) piazzola delle corde (arrivo della risalita); 4) Bassifondi sull orlo (baracche, palafitte, panni, lanterne). Ogni pezzo verificato in foto.
  - 22 nov 03:50: scritti (da provare in foto) stagno del Sale (GolaStagno.cpp: conca nel terreno, riva, giunchi, pontile, barche), molo dei Discensori (GolaMolo.cpp: pontile a sbalzo, portale, gabbia, verricello, cavi), balza delle corde (GolaMolo.cpp, arrivo dalla corda del piano 1), baracche dei Bassifondi (GolaBaracche.cpp). -fotozona accetta piu zone separate da ;
  - ORDINE DI BRENDON (22 nov): Soglia completa -> per ogni 10 piani mostri+padrone poi ambiente -> fino al 100 -> covo della setta, intermezzi, rifugio-villaggio degli avventurieri.
  - 22 nov 09:00: FATTI e provati in foto: case vere Megascans (175, un solo mulino), strade a spirale a nastro, molo con gabbia, balza delle corde, stagno, baracche, luci dell abisso. Camminata 30-38 fps. DIFETTI APERTI: (a) la Gola vista di sbieco dall orlo sembra ancora un fondo scuro; (b) edifici speciali (Gilda, Locanda, chiesa, castello) ancora col vecchio kit liscio; (c) lastre di selciato chiare sparse sul prato (piazze/aree aperte); (d) fps da riportare sopra 45: NON e la paglia delle case (provato -nopaglia: 30-36 uguale); GPU 10-12 ms, collo di bottiglia CPU (gioco 15-21 ms + disegno).
  - 22 nov 10:35 MOSTRI 1-10 (fase 2 dell ordine): FATTO il ratto vero (street_rat Poly Haven + animazione procedurale, GolaFoe.cpp). PRONTA la catena Mixamo per i mostri umanoidi: Tools/Blender/mixamo_nemico.py (FBX di un personaggio + sue animazioni -> Content_Raw/Nemici/<Nome>, poi gola_nemici_import.py). BLOCCATO: serve il login Mixamo di Brendon nel pannello browser (banner mostrato). Candidati Mixamo: Goblin D Shareyko (goblin, hobgoblin, berretto rosso, re), Skeletonzombie (scheletri, Capitano d Ossa, Gashadokuro x2.6), zombie/Parasite (ghoul), Knight/Paladin (soldato di Aurenne, esploratore). Launcher Epic inutilizzabile finche resta appesa l inizializzazione del Medieval Village (servirebbero 16 GB). Barghest/Capobranco: cercare lupi realistici (Animal Variety Pack via launcher).
  - 22 nov 11:00 AMBIENTE 1-10: FATTO l assemblatore delle sezioni (GolaSezioni.cpp, -nosezioni per tornare indietro): i piani 1-10 sono una griglia di 21 sezioni a mano di sezioni_cripte.txt (8 varianti ciascuna), collegate da strettoie dove serve; cartina e camminata ok. DA FARE: intermezzi veri tra sezioni (frana, galleria bassa, cengia), soffitti e muri da cripta (pareti a nicchie, sale, cristalli) al posto dei blocchi del kit, simboli ~ = ^ V C * R M K E U ancora trattati come pavimento o roccia semplice, griglia troppo regolare (sfalsare le sezioni).
  - 22 nov 12:15: FATTI arredi veri (altare, sarcofago di pietra, statue, candelabri del kit Medieval Dungeon), muri decorati della serie Crypt e pilastri agli angoli; RAM: texture del villaggio a 2K (gioco 4,5 GB in camminata, 6,2 nella prova foto). Restano: intermezzi, salamoia/ponti/affacci/alberi di sale delle piante, griglia regolare.
  - 22 nov 12:45: le piante guidano alberi di sale (*), salamoia (~) e colonna di sale (C, rupe bianca con luce fredda). Log ok (10 alberi, 10 pozze); colonna e alberi VERIFICATI in foto (-fotozonapiano=1 -fotozona=C,0,2500), bianchi di sale.
  - 22 nov 13:40: sezioni sfalsate (passo 23, sfalsamento 0-3) con passaggi porta a porta nella fascia di roccia: cartina verificata. DIFETTO NUOVO: un paio di corridoi lunghi e sottili che finiscono contro la roccia al bordo del piano (da capire se vengono dai collegamenti attorno al baratro del generatore vecchio).
  - 22 nov 14:05 LAUNCHER: tolta dalla coda (DownloadState in C:ProgramDataEpic...DownloadManager, copia in _to_delete) l installazione appesa del Medieval Village: il launcher si apre, ma non riceve la tastiera e a tratti ignora i clic. fab.com nel pannello browser chiede il login Epic. Per Paragon: Minions serve il login Epic (o Mixamo) di Brendon: banner mostrato.
  - 22 nov 14:35 PROSSIMO AMBIENTE (11-20, Bosco Rovesciato), stato visto in foto (-fotozonapiano=11): muri a secco con mossy_stone_wall ripetuta (sembrano staccionate), grandi zone nere di vuoto, palme e funghi luminosi a caso, suolo color sabbia; niente che dica "bosco capovolto" (radici che pendono dall alto, alberi a testa in giu, terra sopra la testa). Da fare come le Cripte: sezioni_bosco.txt (8 sezioni gia scritte) con l assemblatore, arredi e materiali del bioma. NOTA RAM: il launcher Epic aperto costa ~1,4 GB: chiuderlo prima delle prove.
  - 22 nov 14:50: scritto (NON compilato, Brendon usa il PC) l assemblatore anche per 11-20 e GolaSezioniArredaBosco (felci f, radici r, alberi a testa in giu Y). Al prossimo PC libero: compila.ps1 -Paralleli 1, poi -fotozonapiano=11 -fotozona=Y,0,2500;r,0,1500;f,0,1500.
- [x] Motore delle storie: compilato e provato il 22 nov. Prova automatica di 34 storie in una volta: 22 fino all esito, le altre ferme al loro evento (corretto un errore: il ladro gentile non faceva partire il pedinamento). Prova automatica `-storia=nozze -storiaprova=nozze:0` (prova_leggera, camminata, 480 s): dialoghi con comparsa e personaggi, scelte condizionate nascoste, fasi 1-2-3-5, attesa dell evento. Resta da vedere in una partita lunga: esiti finali e battute.
- [ ] Prestazioni di Soglia (22 nov): il colpevole erano gli aghi degli abeti vicini (fino a 19 ms di scheda). Abeti in città dal LOD2, un abete su due diventa cespuglio, nuvole a 0,3: tratto vicino alla Gola da 25 a 29 fps. Restano: render thread a 29 ms (2800 chiamate), aghi ancora 5-10 ms, personaggi animati 2,6 ms.
- [ ] Rimisurare gli fps con bosco a 2600 alberi e al massimo 85 abeti veri (obiettivo: almeno quelli di stanotte, 45-65).
- [ ] Cascate nella Gola: una sporge ancora sopra la staccionata come un telo bianco (foto camminata del 22 nov, a sinistra dell argano). Verificare anche foschia nel pozzo, prato in città, monti col materiale a pendenza.
- [ ] Il collaudo completo (134/137 stanotte) con le correzioni della Pietra del Ritorno e del primo passo.
- [ ] Il materiale dell'erba resta grigio al primo avvio dopo una modifica: scaldare la cache degli shader con una camminata lunga dopo ogni cambio di materiale.
- [ ] Case: muri piatti e sfocati, aspetto da cartone.
- [ ] Gola vista da lontano: resta un disco piatto. Idee: rilievo vero sulla parete opposta, cascate visibili, luce radente.
- [ ] Corpo del giocatore: nel creatore il volto è bianco al primo scatto, e il corpo di prova (demone col sombrero) è rozzo.
- [ ] Scheda DIARIO nel menu (quinta scheda: storie in corso e concluse con l esito). Tocca GolaHUD.h e l input dei menu: va fatta quando si può provare.

## Corsia B — senza RAM (in ordine)
- [x] Incontri per bioma, piani 51-100 (10 incontri, 21 nov).
- [x] Storie per Ghorza, Nerys, Tam, Hilde, Vedova Irma (21 nov).
- [x] Confidenze per Orwen, Padre Aldo, Sela, Brannock, Hilde (21 nov).
- [x] Battute per gli esiti della seconda e terza serie, dei personaggi e degli incontri (21 nov).
- [ ] Meccaniche vere al posto dei ripieghi (codice): tutte scritte (da compilare e provare): prezzi, oggetti nascosti, segni di gesso, orme, pedinamento, furtività, duello non mortale.
- [x] Storie in corso nell interfaccia, sotto l OBIETTIVO (21 nov, da verificare in foto).
- [x] Dungeon a sezioni, Cripte in testo (`Content_Raw\Dati\sezioni_cripte.txt`): standard delle porte, 14 sezioni, 6 intermezzi (21 nov).
- [x] Dungeon a sezioni: assemblatore (Cripte provate, Bosco scritto), sezioni in testo di Cripte, Bosco e Lago (8 sezioni, 22 nov, validate: 20x20 e porte giuste). Caldera (31-40, 8 sezioni, validate, lava l = non calpestabile) fatta il 22 nov. Mare Sepolto (41-50, 8 sezioni, validate, relitti N e ossa O ostacoli) fatto. Pietra che Respira (51-60, 8 sezioni, validate, costole Z e cuore u ostacoli) fatta. Sole Nero (61-70 senza il 69, 8 sezioni, validate, specchi X e obelischi Q ostacoli) fatto. Tempo Rotto (71-80, 8 sezioni, validate, clessidre I ostacoli) fatto. Ventre (81-90, 8 sezioni, validate, denti W ostacoli) fatto. Bocca (91-100, 8 sezioni, validate; F pellegrini calpestabili in pianta, collisione dall arredo) fatta: TUTTI i biomi hanno le sezioni in testo. Da fare a PC libero: compilare, attivare un bioma alla volta (GolaGameMode bMzSezioni) e provarlo in foto, poi gli arredi dei simboli propri di ogni bioma.
- [ ] Altre storie, sempre diverse: ogni personaggio della folla con un mestiere può averne una. Fatte (22 nov): lavandaie, cordaio, fornaio, levatrice, becchino, cortigiana, guardia delle mura (Il turno che non finisce), medico della peste (Il becco vuoto). pescatore dello stagno (Il pesce con gli occhi), campanaro (Le campane per nessuno). bambini di strada (La banda dei Topi d Orlo), scrivano (Le lettere che nessuno ritira). mendicante cieco (Quello che vede col naso), boia (La mano del boia). conciatore (La pelle che non si concia), sarta (Il vestito per la discesa). armaiola (La spada che pesa di più), stalliere (Il mulo che conosce la strada). Prossimi: ostessa, mugnaio, cantastorie, guaritrice, cartografo.
- [x] Lettere della posta del rifugio: tre lettere successive (21 nov).
- [x] Seguiti: il seme d oro, il nome della diga, Pippo è sceso, Ilwen sulle mura (21 nov).

## Fatto
- [x] 21 nov: struttura delle storie, 14 storie, 25 eventi e incontri, 4 confidenze, battute; motore scritto (da compilare).
- [x] 21 nov: estetica di Soglia, prima parte (nuvole, erba viva, prato, monti, Gola a fasce, cascate, personaggi con un nome su MakeHuman).
