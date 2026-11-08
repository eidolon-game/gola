# La Gola — mondo, "tutto è vivo", armi/armature/abilità, piano di marcia (documenti del 2–5 nov, riuniti)

Nota: alcuni punti sono superati (classi tolte, Visual Studio ora installato, abilità ora alla Cyberpunk). Quando c'è conflitto valgono i documenti più recenti.

## A. Mondo, città e sistemi (2–3 nov)
- Si gioca **una sola zona isolata: la città Soglia + la Gola**. Le altre regioni di Varnhal esistono solo nella lore.
- **Gilda dei Discensori a ranghi F→E→D→C→B→A→S**: il rango decide fin dove puoi scendere ufficialmente e quali missioni vedi; si sale con punti gilda ed **esame di promozione**; rango alto = sconti, compagni migliori, +1 punto perk a ogni promozione. Scendere oltre il rango è illegale (niente ricompense, reputazione giù).
- Fucina (Brannoc), negozi (armaiolo, armature, erborista/alchimista, materiali, archibugiere), locanda, Tempio del Concilio, quartiere degli esuli (discriminazione visibile), stalla, Argano della Gola. Il Grigiore cambia la città nel tempo.
- **Piani sempre diversi con range fisso** (allora 64×64, oggi 157×157 ad aree stile Monster Hunter) ed elementi base: porta d'ingresso/uscita, portatore della Chiave del Piano, forzieri e casse grandi, torce, spawn rate costante, bivacco ogni 5, fonte benedetta ogni 3, stanza del boss sui ×10.
- **Livello del personaggio (XP)** separato dall'ABS delle armi. La Lacerazione non scende salendo di livello.
- **Sete alla Dark Cloud** con **Acqua benedetta** (J, max 5 fiasche): casse, erborista, fonti ogni 3 piani (mai nella Caldera), fuoco del bivacco.
- **Visuale prima e terza persona** (V); parry uguale in entrambe.
- **Cavalcature** per popolo: cavallo (umani), cervo bianco (elfi), cinghiale (orchi), ariete (nani), "incubo" di cenere (demoni); rara: grifone/ippogrifo. In città e nei piani grandi; il Vuoto la spaventa.
- **Trascinare oggetti stile Skyrim**: afferri, ruoti, lanci (anche contro i nemici).
- **Natura rovesciata**: 31–40 Caldera Bianca (criovulcano, fuoco freddo); 41–50 Mare Pensile/Sepolto (oceano sul soffitto); 51–60 Selva di Pietra Viva; 61–70 Sole Nero (luce che fa buio, ombre staccate); 71–80 Rovescio del Tempo; 81–90 Il Ventre (carne, organi, respiro); 91–100 La Bocca (ci si cala con l'argano). Dal piano 6 sassi e cristalli che ignorano la gravità, dall'11 anche piante.
- Motore Unreal 5.8 su D:, progetto D:\LaGola; asset provvisori gratuiti, quelli iperrealistici dopo con GPU migliore, conservando immagini, prompt e impostazioni di ogni asset.

## B. "Tutto è vivo" — richieste del 3 nov notte
- **100 piani** in blocchi da 10 (vedi sopra), range di grandezza fisso + elementi base.
- **Ecologia**: tabella di ostilità tra famiglie (Bestia, Non morto, Spirito, Demone, Drago, Errante) e catena alimentare; predatori che cacciano, contendono territorio, **mangiano i cadaveri** (dopo 3 pasti diventano élite); branchi; codardi che fuggono; rancore; **collisioni tra mob**. Fauna e vegetazione: erbivori che brucano piante che ricrescono, piante carnivore, funghi del Vuoto che attirano spiriti, carogne che richiamano predatori; cicli prede/predatori.
- **NPC vivi**: personalità stabili ed emozioni complesse (paura, rabbia, tristezza, gioia, fiducia, disgusto, sorpresa, attesa; lutto, rancore, gratitudine, invidia); **memoria individuale** (cosa hai detto, quest, aiuto a parenti e amici); **rete sociale** con voci che si propagano; consapevolezza del mondo; **pregiudizio di specie** (la specie scelta cambia l'atteggiamento; alcuni si ricredono, altri no, alcuni con motivi "validi" come un parente ucciso); non contano solo l'onore; **routine su cicli di più giorni** (mercato, lutto, tempio, viaggi, malattie, litigi, feste); **romance** lenta con conseguenze.
- **Mondo che reagisce**: onore/reputazione, Vigilanza con ricercato/arresto/multa/prigione/fuga, decisioni che cambiano il mondo; asse **abbracciare o ripudiare la Gola** che pesa solo su alcuni NPC.
- Creatore del personaggio stile Cyberpunk/Aion 2 con range molto ampi; specie: umano, elfo, elfo scuro, orco, nano, demone (fate non giocabili).

## C. Armi, armature, danno e abilità — struttura (5 nov)
- **Niente classi**: il personaggio diventa quello che usa (Skyrim), la forza sta nell'arma (Dark Cloud).
- **Armi**: Attacco, Resistenza, Velocità, Magia; WHP (a 0 l'arma si rompe e si perde, tranne l'iniziale); 6 elementi 0–99 (oggi 8); 6 "ammazza-famiglia" 0–99; 0–2 abilità innate (Assorbi vita, Critico, ABS su, Furto, Veleno, Non si spezza, Riflessi, Ruba anima…); 1–6 slot. ABS → livelli con assorbimento degli accessori; evoluzione a rami con soglie (alla fucina, riparte da +0); sfera di sintesi dal +5 (60%); accessori (pietre elementali +3, sigilli +3, rinforzi +1/+3, gemme, polveri).
- **Armature**: Elmo, Corpo, Guanti, Stivali, 2 Anelli, Amuleto; difesa, peso leggero/pesante, resistenze, effetti (Rigenerazione, Spine, Assorbi magia, Passo silenzioso, Ultimo respiro), 1–2 slot gemme; migliorabili +1/+5 alla fucina.
- **Danno** (struttura del 5 nov, poi sostituita dalla formula di Brendon ×2/×1/×0,25 in la-gola-debolezze.md): fisico × bonus; elementale × debolezza; +1% per punto ammazza-famiglia; difesa danno×100/(100+Difesa); critico base 5% ×2; assorbi vita; stordimento.
- **Abilità alla Skyrim** (poi sostituite dagli attributi alla Cyberpunk): 16 abilità che crescono usandole.
- **Menu armi e negozio identici a Dark Cloud**: griglia armi con barre WHP, modello che ruota, barre e anelli ABS/WHP, elementi, slot, Evolvi ad albero; negozio con ritratto del mercante, Compra/Vendi, anteprima dei valori sull'arma (verde sale, rosso scende).
- Gemme provvisorie: Granato (Att +5, Fuoco +10, anti-Bestia +10), Perla (Res +10, Tuono +10, anti-Non morto +10), Rubino (Vel +10, Fuoco +10, anti-Demone +10), Zaffiro (Magia +10, Vento +10, anti-Drago +10), Ametista (Magia +10, Gelo +10, anti-Spirito +10), Opale (Res +10, Sacro +10, anti-Errante +10), Topazio (Att +5, Vel +10, Tuono +10), Ossidiana (Att +5, Vuoto +10, anti-Spirito +10), Diamante (+5 a tutti gli ammazza-famiglia).

## D. Piano di marcia 6–15 nov (deciso il 5 nov alle 22:10)
- Prima il **gameplay** divertente; niente lore/diario per ora; niente bilanciamento (numeri a sentimento, li regola Brendon giocando); niente classi; armi e negozio identici a Dark Cloud.
- Turni: giorno (08–24) cloud con codice, dati e prove; notte (00–08) sul PC con compilazione, collaudo, partita automatica e import.
- Giorni: 1 armi Dark Cloud; 2 danno; 3 armature; 4 abilità; 5 talenti; 6 menu armi; 7 negozio e fucina; 8 costellazioni; 9 bottino e mostri; 10 rifinitura (rinculo, pause all'impatto, scintille per elemento) e partita 1–30.
- Se arriva la GPU: produzione dei personaggi nelle notti. Se arriva un video di gameplay: analisi la notte dopo.
