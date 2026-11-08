# La Gola — resoconti giornalieri (2–7 novembre 2026, riuniti e accorciati)

Il resoconto più recente e più importante è l'ultimo (7 nov). Per il dettaglio originale vedi l'export ufficiale dei dati di claude.ai.

## 7 novembre (notte e giornata)
- Collaudo 113–115 prove su 115; l'unica che a volte cade è quella dei boss (Surtr nel test a volte non compare: problema del test).
- **Scoperta: il gioco era tutto grigio.** Due materiali base non compilavano con DirectX 11 e Unreal usava il grigio di riserva: M_GolaSkin3 → creato **M_GolaSkin4**; M_GolaTriplanar → creato **M_GolaTriplanar2** (24 materiali riagganciati); **M_Gola** abilitato per le mesh istanziate (moquette del Velluto). Nessun asset vecchio cancellato.
- Entrati: albero abilità alla Cyberpunk; 8 elementi e danno ×2/×1/×0,25; resistenze solo dalle armature; luccicanza solo dai mostri Sacro, disperazione solo dai Vuoto; polvere salvarma tolta; 43 modelli veri del Velluto e della Casa del Peccato; armi nuove e mani; mossa speciale; 16 modalità; menu a schede ARMI · OGGETTI · EQUIPAGGIAMENTO · MAPPA; mappa della città e minimappa; manina del negozio.
- Risolti: il Velluto generava 886 succubi (ora 40–90); gonne "a ombrello"; uscita appesa a fine collaudo; prove sbagliate (arco, schivata, affondo, borseggio, boss); trasferimento file con cartella nuova e verifica.
- Sera: ciclo 15 con foto; Brendon ha chiesto di guardare **sempre tutte le foto** e correggere i difetti visibili. Correzioni (ciclo 16): terra fuori dalla piazza, mappa città (foto, nord in alto, etichette), barre sopra il suggerimento, ritratto e 7 righe dell'equipaggiamento, pedana del creatore, macchia sul petto, piani più luminosi, Velluto non bruciato, cappello negli interni. Compilazione ciclo 16 riuscita alle 00:06 dell'8 nov (quasi 2 ore per la RAM piena e UBA bloccato).

## 6 novembre
- Famiglia: Isaia, Eva, Mira, Abel (prima Pio). Erebo e Nyx amanti, dei della Gola, boss del piano 100 e causa del buio. Setta al 75 evoca Rahu. Finale in tre fasi (vedi la-gola-finale.md).
- Città attorno alla Gola stile Made in Abyss, ~1600 abitanti; mura solo attorno alla Corte; Gendarmeria con campo d'addestramento, tiro con l'arco e Scuola dei Discensori.
- Sacro e Vuoto si annullano sull'arma; uccidere col Vuoto abbassa il karma, col Sacro lo alza; morti diverse (spirito che ascende / mani d'ombra); scia del fendente del colore dell'elemento.
- Texture vere ambientCG (CC0) e kit Quaternius (196 materiali); folla aggiornata a turni; menù a 60 fps; ~160 nemici al piano 1.
- Guardiano installato: i cicli partono da soli quando Claude scrive `Saved\avvia_ciclo.txt`.
- Sera: stati alterati, volto del karma, piano 69, menù alla Dark Cloud, polveri, pesca; corretto lo scudo (ogni colpo diventava guardia perfetta).

## 5 novembre
- Animazioni vere (Universal Animation Library, CC0) retargettate su MakeHuman (`Tools/Blender/retarget_ual.py`).
- Combattimento: colpo a fine preavviso, schivata perfetta (critico ×2,2), affondo (×1,8), micro-fermo sulle uccisioni.
- `D:\LaGola\GIOCA.bat` avvia il gioco (registra un fotogramma ogni 2 s in `Saved\Registrazioni`).
- **Smart App Control** bloccava la DLL (errore 4551/0xc0e90002): disattivato con `DISATTIVA_SMART_APP_CONTROL.bat`; da rifare sul PC nuovo. Il ciclo chiude Unreal se resta appeso oltre 15 minuti (`Tools\esegui.ps1`).
- Hardware: 4 core, 16 GB; un desktop usato 6–8 core, 32 GB e RTX 3060 (600–800 €) dimezzerebbe i tempi.
- Morte "a caso" = sete (ora più lenta, avvisi); risveglio sdraiato corretto; texture su personaggi (M_GolaSkin3, poi Skin4); bottega di Maud alla Dark Cloud; 134 battute doppiate (Piper); miglior TTS gratuito: Qwen3-TTS 1.7B (serve GPU); stili di lotta per famiglia.
- Criterio di Brendon: lavorando da soli, precedenza a ciò che non andrà rifatto con una GPU buona.

## Notte 4→5 novembre
- Edifici in cui si entra; monete (nemici le lasciano, si perdono metà alla morte); cavalcature da comprare (cavallo 60, cinghiale 140, cervo 180, tasto 1); mira morbida, fendente caricato, aggancio del bersaglio (Tab/rotellina); parata non più a raffica; niente colpi attraverso i muri.
- Gilda: bacheca con 7 offerte (taglia, caccia, recupero, discesa), max 3 attive, esame di promozione (E 100, D 300, C 700, B 1500, A 3000, S 6000).
- Chiave del piano su un mostro a caso con tintinnio; regola di sicurezza: se dopo 12 uccisioni non è uscita, la fa cadere il dodicesimo.
- IA che trova la strada (il navmesh non c'era mai stato!), torna indietro se trascinata lontano, schiva di lato.
- 14 pagine del Diario di un Discensore; giorno e notte; menu di prova F10; partita automatica di 3 minuti (`Saved\partita.txt`).

## Pomeriggio 4 novembre
- Ciclo prova/correggi con foto automatiche. `GIOCA.bat` (1280×720, DX11 più stabile sulla Vega 10), `GIOCA_SALTA_MENU.bat`, `Tools\ciclo.bat`.
- Titolo, introduzione in 5 pagine, creatore in 4 schede, pausa, schermata Comandi (F1) con tastiera e controller; controller completo; obiettivo sempre visibile con segnalino dorato.
- Bug gravi corretti: "lastra" gigante in piazza (capelli scalati ×97), personaggio che volava (anello di cura solido), camera nei muri, modelli fuori scala, vestiti neri.

## Notte 3→4 novembre
- Corrette le morph MakeHuman (tutte a 1.0) e lo scheletro; 125 modelli riggati di mostri (folklore adattato: Annis, Leshy, Bukavac, Grootslang, Hafgufa, Camazotz, Bakunawa, Falag, Qalupalik, Nuckelavee…); cavalcature riggate; 13 NPC di Soglia; kit modulari per 10 biomi + Soglia; 32 armi e 19 VFX; 31 WAV procedurali (il gioco era muto); IA con percezione, bande e gerarchie (goblin → hobgoblin → re), Nemesi.

## 2–3 novembre (prima delle sessioni sul PC)
- Tornate notturne saltate perché il PC era occupato o la cartella non era collegata.
- Prima ancora (29 ott – 2 nov) il progetto era "Covo di Abdul" in Unity (D:\CyberPusher): battle game Malavita vs Polizia stile Clash Royale + Piante contro Zombie, robot poliziotti dai disegni di Brendon (Robot A-1 "Propellant", Robot B-2 "Vortex-Spin"), negozio di Abdul, prototipo online 1v1 UDP; 4 demo Unity (Survivors, Flipper, Territory, DarkCloud). Il 2 nov Brendon ha cambiato direzione verso La Gola in Unreal.
