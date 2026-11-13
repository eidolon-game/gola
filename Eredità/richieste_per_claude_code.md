# Richieste di Brendon per Claude Code (aggiornato a ogni nuova richiesta)

Brendon le ha dette nella chat di claude.ai dopo il passaggio a Claude Code. Applicale e, quando una è fatta, segnala qui con [FATTO] e la data.

## Stato (aggiornato da Claude Code, 8 nov 2026 mattina)
- 1 mappa città: patch applicata in GolaHUD.cpp — da verificare nella foto 09g.
- 2 cappello negli interni: camera più lontana e di lato — da verificare nelle foto 09c/09d.
- 5 + 7 padroni: scritto (GolaBossVita.cpp): restano nella tana fino a 12 piani di uccisioni nel blocco, 2 comparse al sesto piano (la prima fissa), una sola caccia poi tornano nella tana e ci restano, 3 evoluzioni (in giro / mostri divorati / cristalli di minerale nella tana, raccoglibili dal giocatore), umani divorati → Vuoto; compaiono ad almeno 250 m. Prova 95 nel collaudo.
- Struttura dei piani e armi: decisioni in `Docs\DECISIONI_DUNGEON_E_ARMI.md`. Menu negozio/armi: riferimento del video in `Docs\RIFERIMENTO_MENU_NEGOZIO.md`.
- 3 minimappa rotonda: [FATTO 8 nov] disco che ruota con la visuale, cornice per bioma, punti cardinali, stile pergamena, baratro scuro.
- 6 Kelpie/Coro: non è un bug di colpi; il Kelpie è "furbo" (schiva, imboscate) e tutti e due hanno molta vita per un personaggio di livello 1 nel giro invulnerabile.
- 8 alcol: [FATTO 8 nov] Locanda, Casa del Peccato, il Velluto (69) e la taverna; camera che ondeggia, aberrazione, colori sbavati, passo incerto; passa col tempo.
- 9–11 tossici, Lenzo, medici: [FATTO 8 nov] GolaBassifondi.cpp; ospedale (tenda) e carri medici, medico nella Gola (1/5, 1/50 nei piani dei padroni) a prezzi ×5, compra a metà.
- Padroni: 2 barre, cutscene di evoluzione a fine barra, fase 3 a metà (Docs\DECISIONI_DUNGEON_E_ARMI.md).
- Struttura dei piani: anello sul vuoto con ponti, forma per bioma, mappa del piano, orme del portachiavi, portachiavi speciale (in prova).
- Da fare: 4 iperrealismo (asset Fab in corso in un'altra sessione), 12–13 armi e armature (catalogo in preparazione in un'altra sessione), voci con Piper (altra sessione).

## 8 novembre 2026
1. **Mappa della città: la foto dall'alto è vuota** (si vede solo il colore del terreno). Correzione pronta in `patch_mappa_hud.patch`: cattura in prospettiva da 200 m invece che ortografica, colori finali (SCS_FinalColorLDR) invece del solo colore base. Da verificare nella foto 09g_mappa_citta.
2. **Interni: il cappello del personaggio copre il centro in basso** (foto 09c, 09d). Alzare/allontanare la camera negli interni o nascondere il cappello quando la camera è vicina.
3. **Minimappa nuova, rotonda**: riferimenti in `Riferimenti_minimappa\`. Minimappa circolare con cornice decorata, che **ruota con la visuale**, punti cardinali sul bordo, icone di luoghi e nemici, stile disegnato (come "Remnants Minimap" ed Elder Scrolls Online).
4. **Iperrealismo**: leggi `note_iperrealismo.md` (Fab/Megascans, MetaHuman, IA 3D Meshy/Tripo3D/Rodin + retopology, shader HLSL/Master Material, ottimizzazione). **Obiettivo dichiarato: anche PS5 a 60 FPS.**
5. **Padroni che ti seguono**: leggi `note_boss_inseguimento.md`. Un padrone comincia a seguirti solo dopo che hai ucciso tanti nemici quanti se ne trovano in media in 12 piani; deve trovarsi al sesto piano della sua area **2 volte** (boss del 20 al 16, del 10 al 6...), e la **prima delle due è già scelta e fissa** dalla prima partita; **non per i boss finali oltre il 96**.
6. (Da controllare, segnalato da Claude in chat) Nella partita automatica al Lago degli Annegati (piani 21–26) il robot resta per minuti a 1 m da Kelpie e Coro degli Annegati senza quasi ucciderli: verificare che quei mostri si possano colpire normalmente.
7. **Padroni: 3 evoluzioni esistenziali, 1 in giro e 2 nella tana.** Oggi un padrone evolve una sola volta (a 60 Punti Evoluzione: mostri divorati, ti uccide, sopravvive sotto il 30%, tempo al massimo dell'Inquietudine). Nuova regola di Brendon, stesso meccanismo:
   - **mentre vaga** (wandering) il padrone può fare **1 evoluzione**;
   - **se non lo uccidi subito, torna nella sua stanza e ci rimane** (non vaga più);
   - nella tana può fare **altre 2 evoluzioni**, ognuna con una causa diversa:
     - una perché **mangia tanti mostri** del piano;
     - l'altra perché **mangia minerali magici** (da mettere nelle tane/nei piani: cristalli o pietre magiche che il padrone divora);
       con questa evoluzione il padrone **cambia colore in base al colore e all'attributo (elemento) dei minerali** che ha mangiato (es. minerali di Fuoco → rosso/arancio e attacchi di Fuoco; di Gelo → azzurro e Gelo, ecc.);
       **i minerali esistono per tutti gli elementi tranne Vuoto e Sacro** (quindi Fuoco, Gelo, Tuono, Vento, Acqua, Erba);
       **chi ha mangiato un minerale viene comunque rinforzato anche col Sacro**, qualunque fosse il minerale (oltre all'elemento del minerale);
       il Vuoto invece un padrone lo prende solo mangiando gli umani;
   - **se il padrone mangia gli umani** (Erranti, Esploratori Smarriti, Soldati, Discensori e altri umani della Gola) **aumenta il suo Vuoto**: più umani divora, più cresce il suo attributo Vuoto (più colpi di Vuoto, più disperazione su di te, più vulnerabile al Sacro);
   - se aveva già fatto l'evoluzione mentre vagava, quando arrivi nella stanza del boss senza averlo battuto **lo trovi già evoluto, intento a mangiare altri mostri**.
   - A ogni stadio: nome, aspetto, statistiche e attacchi nuovi (oggi esiste solo il primo nome evoluto per ogni padrone: gli altri due vanno inventati).
8. **Alcol.** Aggiungere bevande alcoliche, **solo nei locali in cui ha senso bere**: la Locanda e i posti simili: taverne, la **tana delle succubi** (il Velluto, piano 69) e il **bordello** (Casa del Peccato); mai in negozi o per strada: bevendo, la **visuale diventa un po' distorta** come in The Witcher o GTA (ondeggiamento della camera, sfocatura/doppia immagine leggera, colori un po' sbavati, movimento meno preciso); l'effetto cresce con quanto bevi e passa col tempo.
9. **Bassifondi: i tossici di cenere.** Nei bassifondi di Soglia ci sono persone dipendenti dalla **cenere bianca** (la sostanza della storia di Mira): figure smagrite e spente agli angoli: **alcuni seduti, altri un po' sdraiati per terra** contro i muri, che chiedono monete o cenere, frasi biascicate; danno l'idea del degrado del quartiere. Raccontato per allusioni, come il resto della cenere bianca nel gioco.
10. **Missione dei bassifondi: le monete al tossico.** Uno dei tossici di cenere ti chiede del denaro.
   - Se **non** glielo dai, non succede niente (resta lì).
   - Se **glielo dai**, la volta dopo che ripassi lo trovi ancora vivo ma **visibilmente alterato**. Ci parli:
     1. lui ti ringrazia per i soldi;
     2. tu gli chiedi se li ha spesi per la cenere, perché si vede che è fatto;
     3. lui fa finta di niente e dice che "è l'ultima volta";
     4. **gli cola il sangue dal naso**.
   - Tu **vai a chiamare un medico** (vedi punto 11); quando torni **lo ritrovi morto per terra, con la gente attorno**.
   - Tono come il resto del gioco: niente dettagli espliciti dell'uso, solo allusioni; nessuna scena grafica.
11. **Medici, ospedale e furgoncini medici.**
   - **Medici a Soglia** (oggi non ci sono): figure **cupe**, vestite **tutte di nero** (lungo mantello, cappello a tesa larga, guanti, bastone) con la **maschera a becco bianca**, come i medici della peste. Servono per la missione del tossico (punto 10) e girano per i quartieri, soprattutto i bassifondi.
   - **Ospedale** in città, dove stanno i medici.
   - **Furgoncini medici** sparsi qua e là per la città.
   - **Nei dungeon**: ogni tanto, a caso, compare un medico in una zona con pochi mostri. Probabilità: **1 su 5** per piano normale, **1 su 50** nei piani del boss.
   - Il **medico nel dungeon fa da negozio**: vende materiale per curarsi ma a **prezzo 5 volte** quello del medico in città; puoi anche vendergli oggetti, ma ti paga **la metà** rispetto ai negozi in città. Al medico si possono vendere **tutti gli oggetti tranne le armi base** che hai a inizio gioco. (A inizio gioco il giocatore ha **1 arma base per ogni categoria** di arma, con le **statistiche più basse di tutto il gioco**.)
   - Se il giocatore porta i mostri fino al medico, i mostri **attaccano il medico**: lui si difende ma **può morire**.

12. **Armi: 10 per elemento per categoria, con albero delle evoluzioni.**
   - Per **ogni categoria** di arma (spada, arco, ecc.) e per **ogni elemento** ci sono **10 armi di partenza** (es. 10 spade Vuoto, 10 spade Vento, 10 archi Vuoto, ecc.).
   - Ogni arma ha un **albero delle evoluzioni** che la fa evolvere in altre armi.
   - Schema chiesto da Brendon: i livelli si alternano tra **1 sola evoluzione** e **2 diramazioni** (un livello sì e uno no l'arma si divide in 2). Per ogni elemento di ogni categoria: **10 di partenza → 20 → 20 → 40**.
   - Lo schema **continua allo stesso modo** oltre le 40 (→ 40 → 80 → 80 → 160 …). Il numero massimo di livelli non è ancora fissato: proporlo a Brendon prima di generarle tutte.
   - Ogni evoluzione crea una **variante unica**: si sceglie il ramo in base alle **statistiche** e agli **effetti desiderati** (es. un ramo più danno, l'altro più velocità o un effetto elementale diverso), non semplici copie più forti.
   - **Armi diverse hanno abilità diverse**: ogni arma (e ogni sua evoluzione) ha le sue abilità proprie, non le stesse abilità condivise da tutta la categoria.
   - Tipi di evoluzione possibili: armi semplicemente **più potenti**, armi con **effetti speciali**, oppure armi con **danni maggiorati contro una certa categoria di mostri** (es. contro i **boss**, **solo contro gli scheletri**, non-morti, bestie, demoni…), oppure con **vampirismo**: assorbono **vita**, **mana**, **vigore** o altre caratteristiche del nemico.
   - **Tutto questo punto 12 vale solo per le armi** (non per armature, accessori o altri oggetti).

13. **Armature: incastonature sì, evoluzioni no.** Le armature **non si evolvono** (niente albero delle evoluzioni), ma si possono **incastonare** (gemme/pietre/minerali negli slot) per migliorarle.
   - **Eccezione: gli scudi sì**, gli scudi **possono evolversi** (con albero delle evoluzioni come le armi). Bilanciamento: chi usa un'**arma a 2 mani** (anche una pistola a 2 mani) rinuncia allo scudo, quindi fa **molti più danni** e ha **più portata**, proprio perché è **più scoperto** e difendersi è più difficile; chi usa arma + scudo fa meno danni ma è più protetto. Chi usa le **doppie pistole** (una per mano) è **più veloce**. Chi usa **pistola o spada a una mano con l'altra mano libera** è **più lento** delle doppie pistole e **simile a chi ha lo scudo**, perché con la mano libera può usare la **magia**: creare uno **scudo magico** e **lanciare incantesimi**. Lo **scudo magico è meno forte dello scudo normale**, perché lo scudo normale può **evolversi** e **incastonare pietre**: bilanciare le due opzioni (lo scudo magico compensa con la libertà di lanciare incantesimi, ma protegge meno). Regola: anche aumentando la **magia**, a parità di investimento lo **scudo normale protegge sempre di più** (se alzi lo scudo in egual misura a quanto alzi la magia, vince lo scudo normale).
   - **Arco**: chi usa l'arco **non può fare il parry**, quindi in compenso è **più veloce**: **bonus alle rotolate** (schivate) **e alla corsa**.
   - **Pistola**: non è un'arma da fuoco normale ma una **pistola magica** che **funziona tramite pietre magiche** (la pietra è una **fonte fissa** incastonata nella pistola). Le **munizioni infinite** si ottengono **solo sbloccando dall'albero delle abilità le rune di mana** sulla pistola, che la rendono infinita; prima si usano **proiettili normali** (limitati).
   - **Frecce**: la **faretra magica che genera frecce infinite** si ottiene **solo sbloccandola nell'albero delle abilità**; prima si usano **frecce normali** (limitate).
   - **Albero delle abilità come chiave**: le varie possibilità di combattimento vanno **sbloccate dall'albero delle abilità** (es. **usare lo scudo**, doppie pistole, arma a 2 mani, scudo magico + incantesimi con la mano libera, munizioni infinite, ecc.); all'inizio non sono tutte disponibili.
   - **Potenziamento a distanza**: si può **potenziare la forza dei proiettili e delle frecce** (munizioni), mentre **l'arco e la pistola** si potenziano **facendoli evolvere** con l'albero delle evoluzioni, **come le altre armi**.
