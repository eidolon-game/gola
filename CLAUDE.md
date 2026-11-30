# La Gola — istruzioni per Claude Code

Gioco di Brendon: action-RPG fantasy cupo, Unreal Engine 5.8, C++. Progetto in `D:\LaGola`, motore in `D:\Epic Games\UE_5.8`, Visual Studio 2026 in `D:\Program Files\Microsoft Visual Studio\18\Community`, Blender su D:.
Parla sempre **italiano**. Brendon fa il tester e dà review; il codice lo scrive Claude (al 99%).

## Regole fisse di Brendon
- Installa e salva **solo su D:** (C: va tenuto libero). Niente acquisti. Non cancellare file suoi (sposta in `_to_delete/` se serve).
- Quando lui usa il PC: niente mouse/schermo; lavora senza disturbare. Il PC ha **16 GB di RAM**: la compilazione con UBA a volte si blocca o va in swap → chiudi `UbaHost.exe` / `UbaCli.exe` e ricompila senza UBA (`-NoUBA`); se la RAM è piena, chiedi di chiudere Chrome/Steam/Xbox.
- Notifica solo quando serve un'azione sua o quando il gioco è pronto da provare.
- Niente contenuti sessuali espliciti (il Velluto è sensuale ma mai porno: sempre vestite, scene in dissolvenza).
- Negli aggiornamenti descrivi i contenuti, non i numeri di versione.
- **A ogni ciclo guarda TUTTE le foto di prova** (`Saved\Foto`), elenca i difetti visibili e correggili ("gli occhi li hai anche tu"). Prima i difetti visibili, poi le priorità che dà lui.
- **Modus operandi (26 nov)**: prima gameplay e pattern su modelli provvisori (anche stilizzati) ma riggati; logica separata dal modello (tabella di ruoli delle animazioni), poi si cambia solo il modello. Se Brendon chiede il contrario, faglielo notare.
- Carta bianca per aggiunte, ma dai precedenza a ciò che non andrà rifatto quando arriverà una GPU migliore.
- Ogni tanto ricordagli che volevamo spostare il lavoro su Claude Code (fatto!) e chiedi come si trova.

## Come si lavora sul codice
- Sorgenti: `Source\LaGola\*.cpp/.h` (GolaCharacter, GolaGameMode, GolaHUD (UI su Canvas), GolaGear, GolaModi, GolaTest, GolaBorgo, GolaCity, …).
- Compilazione: `"D:\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" LaGolaEditor Win64 Development -Project="D:\LaGola\LaGola.uproject" -WaitMutex -NoHotReload -NoUBA -NoUBALocal -MaxParallelActions=4` (in 5.8 senza -NoUBALocal i compilatori restano fermi per decine di minuti).
- Trappole note:
  - gli avvisi diventano errori: **niente variabili locali che oscurano altre** (rinomina, es. prefisso `Mz`);
  - un commento `//` messo a metà riga si mangia il codice dopo: usa `/* */`;
  - cambiare un `.h` fa ricompilare quasi tutto (lento con 16 GB);
  - in UE 5.8 per leggere il log del gioco usa `FGenericPlatformOutputDevices::GetAbsoluteLogFilename()`;
  - il gioco gira dall'editor (`UnrealEditor.exe -game`): le animazioni possono essere ancora in compressione → prima di `PlayAnimation` chiama `WaitOnExistingCompression(true)` e controlla `IsCompressedDataValid()` (dentro `#if WITH_EDITOR`), altrimenti crash a 0xffffffffffffffff;
  - in unity build due funzioni `static` con lo stesso nome in due .cpp vanno in conflitto: dai nomi diversi (es. `_Body`);
  - un crash in `Saved\Crashes` senza nomi di funzione: `Tools\simboli_crash.ps1 -Dll D:\LaGola\Binaries\Win64\UnrealEditor-LaGola.dll -Offsets "b18e2,b91b2"` (gli offset dopo `UnrealEditor-LaGola`).
- **Compilazione "riuscita" ma codice vecchio** (14 nov): un `cmd` di una compilazione precedente rimasto aperto tiene `Saved\cc_compila.log`; le nuove falliscono subito e il log mostra ancora il vecchio "Result: Succeeded" (un pomeriggio di prove col codice delle 15:21). Prima di compilare cancella il log; dopo, controlla che `Binaries\Win64\UnrealEditor-LaGola.dll` abbia l'ora nuova.
- **Trappola (28 nov)**: un errore di collegamento (LNK) CANCELLA `UnrealEditor-LaGola.dll` e il gioco non parte piu: dopo una compilazione fallita ricompila subito, mai lasciare il gioco senza DLL.
- **Usa `Toolsmpila.ps1`** (19 nov): chiude UBT/cmd rimasti appesi, rilegge il PCH in streaming, cancella il log e controlla che la DLL sia nuova ("DLL NUOVA" / "DLL VECCHIA").
- **Soglia sta sul terreno a conca** (19 nov): ogni cosa piazzata a quota fissa in città va alzata con `GolaTerrenoAltezza(x, y)` (piazza e chiesa sono su un ripiano a ~7,2 m). La mesh `SM_Soglia_Chiesa` ha l'origine sul lato del portale e la collisione specchiata: è girata di 180° e ha un blocco di collisione suo (`House` in GolaGameMode.cpp). Diagnosi: `-diagpiazza` (log `[PIAZZA]`); le foto scrivono nel log cosa hanno davanti (`[FOTO] ... davanti`).
- **Usa `Tools\compila.ps1`** (19 nov): chiude UBT/cmd rimasti appesi, rilegge il PCH in streaming, cancella il log e controlla che la DLL sia nuova ("DLL NUOVA" / "DLL VECCHIA").
- **Compilatori "fermi" (19 nov)**: in 5.8 `-NoUBALocal` è deprecato e le azioni passano comunque dall'esecutore UBA, ma il blocco vero è un altro: il PCH condiviso (`Intermediate\Build\Win64\x64\LaGolaEditor\Development\UnrealEd\SharedPCH...pch`, 2,4 GB) sta sul disco meccanico e i cl.exe lo leggono a pagine sparse (~2 MB/s, CPU quasi zero). Prima di compilare rileggilo di fila (`cat ...pch > /dev/null`, ~30 s): resta in cache e i cl partono subito.
- **Animazioni Mixamo sul giocatore** (19 nov): zip in `D:\Fab_Download\Mixamo`; scegli i file in `LISTA` di `Tools\Blender\mixamo_retarget.py` → `blender -b --python mixamo_retarget.py -- <cartella fbx> D:/LaGola/Content_Raw/Creatures/SK_Gola_Corpo_Mixamo.fbx` (pochi secondi; anteprima con `mixamo_anteprima.py`) → `Content\Python\gola_mixamo_import.py` (commandlet) → `A_Gola_Corpo_<Nome>`. Blender: `D:\SteamLibrary\steamapps\common\Blender\blender.exe`.
- Giro completo senza guardiano (materiali, collaudo, foto, partita): `Tools\giro_claude.ps1` (stato in `Saved\cc_giro.txt`; `-SoloCollaudo` per il solo collaudo, ~11 min).
- Partita automatica lunga per stanare i crash: aggiungi `-partitasec=1200 -partitapiani=30` agli argomenti di `-partita` (il resoconto `Saved\partita.txt` si salva a ogni nota).
- Giro dei biomi: `-partita -partitasec=1260 -partitainizio=41 -partitapiani=100 -partitadio` → invulnerabile, scende di un piano ogni 75 s (16 piani in 21 minuti; il timeout di `esegui.ps1` va dato largo: ogni discesa costa ~1 minuto di caricamento). Notte dell'8 nov: piani 11-94 senza crash. In godmode `Die()` non uccide più e la sete non scende sotto 30.
- Materiali buoni: `M_GolaSkin4`, `M_GolaTriplanar2` (i vecchi Skin3/Triplanar non compilano con DX11 → grigio di riserva). `M_Gola` deve avere `used_with_instanced_static_meshes`. Script: `Content\Python\gola_mat_flags.py` (usa `unreal.log_warning`, `print` non si vede nei commandlet).

## Ciclo automatico (già esistente)
- `Tools\guardiano.bat` (lanciato ogni 2 min da `guardiano.vbs`): se esiste `Saved\avvia_ciclo.txt` e `Saved\pc_libero.txt` (o è notte 0–8) lancia `Tools\ciclo.bat` → compila, aggiorna i comandi, collaudo (`-collaudo`, timeout 1800 s, log `collaudo_run.log`), partita automatica (`partita.txt`), foto (`-foto`, in `Saved\Foto`). Stato in `Saved\ciclo_stato.txt` (`COMPILA_OK`, `GUARDIANO_FINE`).
- Mentre esiste `Saved\ciclo_in_corso.txt` **non modificare** `guardiano.bat`/`ciclo.bat` (cmd li legge mentre girano).
- Con Claude Code puoi anche lanciare tu compilazione e test direttamente, senza il guardiano.
- Il gioco per Brendon: `D:\LaGola\GIOCA.bat`.

## Design (dettagli in `Eredità\` — leggi prima `Eredità\LEGGIMI.md` — e `Docs\LA_GOLA_descrizione_completa.txt`)
- Città **Soglia** (borgo medievale, sei piazze, Gilda a ranghi F→S, culto della Fiamma Vigile) sull'orlo della **Gola**: 100 piani procedurali (blocchi da 10 con bioma), chiave del piano, padroni ogni 10, avamposti a 20,5/40,5/60,5/80,5, Velluto al 69, finale al 101 (Abel, il fratellino, Signore dello Xilabà).
- Armi alla Dark Cloud (ABS, WHP, evoluzione a rami, sfere, gemme); armature a 7 posti con resistenze elementali; 8 elementi (Fuoco, Gelo, Tuono, Vento, Sacro, Vuoto, Acqua, Erba), danno ×2 / ×1 / ×0,25.
- Abilità alla Cyberpunk: 5 attributi (fasce 4/9/15/20). Modalità L3+R3 legate agli alberi (Berserk, Furtiva, Attimo Eterno…), mossa speciale L1+R1 che cambia con l'arma.
- Mani: armi a due mani escludono scudo e magia; magia in una o due mani. Patto: danni del tuo elemento, vulnerabile all'opposto; Tradimento: elemento contrario al karma, vulnerabile a quello tradito; il karma non cambia.
- Riferimenti per gli asset 3D (da replicare quando ci sarà una GPU): `Docs\Riferimenti_Asset\`.

## Priorità di Brendon (8 nov 2026)
- **Prima modalità di gioco e bug, l'estetica per ultima**: vuole una grafica iperrealistica, quindi niente lavoro grafico provvisorio se c'è altro da fare. Dopo: struttura dei piani del dungeon e grafica (proposte in `Docs\PROPOSTE_DUNGEON_E_GRAFICA.md`, da decidere con lui).

## Fatto nella notte dell'8 nov (Claude Code)
- Modalità rare complete: Tempesta prende l'elemento a cui il nemico è più debole (anche con la magia), Eco ripete ogni colpo a metà forza dopo 0,3 s, Sangue Rubato e Santa già c'erano. Patto/Tradimento ora aggiungono davvero il loro elemento al colpo; la Danza delle Lame fa ruotare gli elementi. Prova 94 "Modalità rare" nel collaudo.
- Bug: crash quando un mostro diventava élite mangiando (Build dentro il Tick → PlayAnim); collaudo che si incastrava (ora c'è una guardia: log `[TEST] passo N` e KO dopo 120 s senza avanzare di fase); materiali padre del kit senza flag per le mesh istanziate (città grigia: `gola_mat_flags.py` ora li sistema tutti); camera dentro l'arco della Pietra del Ritorno all'arrivo (si arriva 2 caselle avanti); interni spostati a X = 200000 (a 40000 c'era la campagna: un albero nella Casa del Peccato); prova del boss che a volte non trovava Surtr (cerca il padrone per nome, anche evoluto).
- Minimappa: finestra di 52 caselle attorno al giocatore (prima tutto il piano in 170 px: all'arrivo sembrava vuota), freccia verso l'uscita già vista.
- Crash della partita automatica risolti: élite che si ricostruisce dentro il Tick; animazioni dei mostri liberate dal GC mentre in uso (PlayAnimation → SetAnimationAsset → IsChildOf a 0xffff…): ora le animazioni caricate vanno in `AddToRoot` (come le texture). Partita di 20 minuti senza crash. Padroni vaganti: compaiono ad almeno 30 m dall'arrivo e dal giocatore. `AGolaFoe::FellOutOfWorld`: padroni, capi e Nemesi caduti sotto il mondo tornano su una casella calpestabile (prima sparivano: "Nuckelavee mai comparso"). Collaudo finale 123/123. Denti del Portatore col materiale di riserva (padre FBX Interchange senza flag morph): ora li colora il codice come occhi e pelle.
- Luoghi aperti della città con una funzione: mercato alimentare (cibo), Mercato Nero (negozio di notte), arena (ratti), campo d'addestramento (15 monete, abilità dell'arma), cimitero e giardini (Vuoto -15 una volta al giorno).
- Erborista con la manina come gli altri negozi (`NegozioApri("erborista")`, tipo 5); Gilda e Locanda con sale diverse; etichette della mappa città non più coperte dai punti.

## Fatto il pomeriggio dell'8 nov
- Dungeon ad anello (baratro al centro tranne al 69, ponti, staccionata sull'orlo, collegamenti scavati nella roccia), mappa del piano da trovare, indizio sul portatore della chiave, portatore più forte.
- **Porte nella parete** (Brendon: "non in mezzo al cazzo"): ingresso addossato al muro, uscita = buco nella roccia (`CasellaAlMuro`, `CostruisciNicchia`, `NicchiaUscita`) con la scala che scende e la cornice per bioma; la lastra del pavimento ha il buco (`LastraConBuco` sottrae rettangoli). Nella Bocca resta la bocca con l'argano.
- Cartina del piano su pergamena (`CartaAggiorna`, `SimboloMappa`): terreno del bioma, simboli tondi, padroni con corona e nome, tana, legenda con L/L3.
- Manina e gemme da PNG resi in Blender (`Content_Raw\UI\*.png`, caricati a runtime con `TexUI`); se mancano resta il disegno vecchio.
- Fab: 26 asset gratuiti in libreria (vedi `Docs\ASSET_FAB.md`), download in `D:\Fab_Download`. Armi: risposte di Brendon in `Docs\CATALOGO_ARMI.md`, generatore con 8 rami dell'arma base.

## Fatto la sera/notte 8→9 nov
- **Piano rotondo** (tutto il piano è la Gola): `NelCerchio`, niente baratro centrale (`PitRT = 0`), 6-10 **affacci** (`BuchiVuoto`, fondo e luci sotto ognuno). **Discesa per bioma**: corda su un affaccio in Bosco/Caldera/Mare/Tempo (`bScendiCorda`), porta nella parete altrove. **Corda di risalita** (`CordaSuCala`) dopo 600 s di gioco o all'apertura dell'uscita (`PortaApertaECorda`, `bPortaAperta`: si interagisce di nuovo per scendere). Pietra del Ritorno solo ai piani 1 e multipli di 5.
- Icone mappa resi in Blender (`Content_Raw\UI\Mappa\*.png`, `Tools\Blender\icone_mappa.py`), minimappa dipinta (`GolaPittura`), cerchio della Gola sulla cartina.
- Padroni: ultime parole al rallentatore (`Content_Raw\Dati\ultime_parole.txt`), luce del blocco ×1,45 dopo la morte, anti-incastro solo entro 25 m (era la causa del "sesto piano a 2 m").
- Nemici: goblin a scala 0,62; branchi senza capo scoordinati (`Esitazione`), con Hobgoblin a turni, col Re a ondate (`SyncT`); **indole** (`Indole`: 0 aggressivo, 1 neutrale, 2 pauroso; in `-collaudo` tutti aggressivi); l'ultimo rimasto chiama rinforzi una volta per piano (`ChiamaRinforzi`, `RinforziPiano`); liti tra mostri solo il 20% delle volte.
- **Modelli provvisori animati** (Quaternius CC0) in `/Game/LaGola/Nemici/<Nome>` (import `Content\Python\gola_nemici_import.py`, elenco `Docs\ASSET_NEMICI.md`): `AGolaFoe::CreatureRoot` li preferisce alle Creatures; colorati col tinto del mostro.
- Pareti per bioma con texture Poly Haven CC0 (`TexMatFor` Forza 20-29, file `T_Gola_PH*`). Prove a qualità media (`scalability 1` in `BeginPlay` con -collaudo/-foto/-partita). Lore completa e rivista in `Docs\Lore\`. Brannoc → Brannock nei testi.
- Collaudo 125/125. La partita automatica di 3 minuti non arriva più al piano 2 (i piani rotondi sono grandi): normale.

## Lavoro aperto
- **Da decidere con Brendon** (vedi `Docs\RESOCONTO_NOTTE_8_NOV.md`): spirale di morti al piano 1 per il padrone vagante che evolve a ogni morte (limite di piano o tregua?); struttura del dungeon (proposte A–E); grafica iperrealistica (GPU / PC remoto); installare Piper su D: per le voci mancanti (serve il suo ok per scaricarlo).
- Icone vere nel negozio (rimandato: estetica; nella bottega di Maud le icone sono ancora sigle). Armatura indossata non visibile sul personaggio (estetica).
- La partita automatica resta a lungo con la chiave in mano senza trovare l'uscita: i piani sono molto grandi (vedi proposta E). Il navmesh dei piani grandi a volte dà percorsi "parziali".

## Fatto il 12 nov (Claude Code)
- **Avvio**: la finestra nascosta "Attendere ZenServer?" bloccava il gioco → `-unattended` in GIOCA.bat e nelle prove; cache Zen spostata su D: (`[Zen.AutoLaunch] DataPath` in DefaultEngine.ini).
- **Compilazione**: serve anche `-NoUBALocal` (senza, i cl.exe restano fermi per decine di minuti). Un solo processo Unreal alla volta (il PC si è bloccato con foto + import insieme).
- **Prestazioni** (studio completo in `Docs\OTTIMIZZAZIONE.md`): ombre solo alle 3 luci puntiformi più vicine (Soglia da ~40 a 60 fps), CSM 2 cascade 1024, niente motion blur/DOF/SSR, cull distance sugli oggetti piccoli/medi, folla a 40 corpi con anello fisso di 25 m (niente più NPC che spariscono girando la camera, niente sagome a cilindro), mostri che "dormono" a 3 livelli (anche CharacterMovement), minimappa col rumore precalcolato, torce che sfumano con la distanza.
- **Sentinella** (`GolaSentinella.cpp`): ogni 5 s `Saved\prestazioni.txt` (fps, ms gioco/scheda, attori, luci, e i 6 sottosistemi più pesanti via `GOLA_PROF` di `GolaProf.h`); stati anomali (sotto la mappa, incastrato, caduta infinita, fuori dalle caselle, bloccato) in `Saved\anomalie.txt` con rientro sull'ultima posizione sicura.
- **Effetti** (`GolaVfx.cpp`, `Docs\VFX_E_MAGIE.md`): colpo/sangue/morte/parata/ferita/magia per gli 8 elementi, agganciati in GolaCharacter/GolaModi.
- **Asset**: Poly Haven CC0 (modelli in `/Game/LaGola/PH/<id>/<id>_2k`, texture PBR `/Game/LaGola/Tex/PH2`, materiale `M_Gola_PBR` proiettato nel mondo) con `Content\Python\gola_pbr.py`; `GolaAssetReali.cpp` (`GolaEnvMesh`, `GolaMeshPH`) sostituisce i pezzi del vecchio kit. Lista di cosa prendere su Fab/Megascans: `Docs\ASSET_GRATIS_DA_PRENDERE.md`. Lumen provato: troppo pesante per la 1660 Ti.
- **Scritto ma NON ancora compilato/provato**: arredo fotografico degli interni e davanti alle case, kit Crypt nei piani 1-10 (adattamento automatico alla casella), massi Lava Tube nelle caverne 11-70, gola_pbr.py che salta i modelli > 60 MB. Pronti da lanciare: `gola_lod.py` (LOD automatici), `Tools\build_cotta.ps1` + `Docs\BUILD_COTTA.md` (build cotta).
- **Aperto**: bug "non riesco a uscire dal villaggio interno" (chiesto a Brendon dove resta bloccato).

## Fatto la notte 12→13 nov (Claude Code)
- **Asset Poly Haven**: modelli in `/Game/LaGola/PH/<id>/<id>_2k/StaticMeshes/<id>_2k` (in un pezzo) o `<id>_2k_Unito` (uniti con `gola_ph_unisci.py`, pipeline Interchange CombineStaticMeshesBehavior=All). Arredo di interni, borgo (286 pezzi) e vegetazione cupa di Soglia (1370 piante, HISM).
- **Dungeon**: Cripte 1-10 col kit `MedievalDungeon/Meshes/Architecture/Crypt` (adattamento automatico `Adatta`, pareti girate con `gola.KitFabYaw` 180); caverne 11-70 con massi `BillemotdonggulLavaTubePack/Mesh/SM_Rockfall*`; braci della Selva scurite; esposizione dei piani chiusi 1.65 (Cripte 1.85).
- **Gola in città**: il terreno di Soglia ha un buco tondo (fasce di cubi, `PezzoTerra` in BuildBorgo), parete del pozzo di 64 lastre fino a -45 m, fondo nero a -45 m, 4 anelli di massi che scendono, bagliore rosso dal fondo (i veli intermedi tolti: col sole sembravano un pavimento). Attenzione: in `Prop` un colore con max > 0.03 viene vestito di texture da `TexMatFor` (i neri vanno sotto 0.03). Foto di prova `08b_gola_dall_orlo`; `-fotopiano=N` per fotografare un bioma.
- **Interni** più grandi (Gilda 22x16, Locanda 20x15, Tempio 18x17) con persone (`avventore:<nome>` → battute in Interact); **Casa del Peccato** = locale con palco e pali a ovest, 10 stanzini privati, colonne attorno all'arena centrale, velluto scuro (sempre vestite); **porte vere** (`large_castle_door`) sugli edifici.
- **NPC MakeHuman**: `Tools\Blender\npc_genera.bat` (MPFB2 da `D:\Fab_Download\MakeHuman`, solo vestiti medievali: tunica/pantaloni/stivali o tonaca; mai corpi scoperti) → `Content_Raw\NPC` → `gola_npc_import.py` → `/Game/LaGola/NPC/Umani` (6 corpi, 105 morph). Retarget `gola_npc_retarget.py`: catene ok, il batch dà "USkeleton di destinazione non trovato" (da guardare con l'editor).
- **LOD**: tutte le creature hanno 3 LOD (`gola_lod.py` con `GOLA_LOD_SOLO_SCHELETRI=1`, `GOLA_LOD_MAX=50` a giri; le static mesh nel commandlet no).
- **13 nov, decisioni di Brendon** in `DocsDECISIONI_13_NOV.md` (padroni a 2 fasi e vaganti evoluti, dungeon: piani grossi + stanze fatte a mano + forme per bioma + Gola visibile da dentro + più livelli; giocare come un umano ogni 3 test con `-camminata`).
- **Build cotta**: config in DefaultGame.ini (AlwaysCook mirato, NeverCook dei pacchetti inutili) ma con 16 GB la cottura esaurisce la RAM (~2500/9900): da rifare con un'altra strategia. **Brendon (13 nov): per ora non gli serve, non lavorarci.** `DefaultEditor.ini` [CookSettings] e `NumUnusedShaderCompilingThreads=5`.
- **MetaHuman**: plugin `MetaHumanCharacter` attivo; Brendon ha avviato dal launcher il download dei "Dati di base di MetaHuman Creator". `init_unreal.py` apre il creatore all'avvio solo se esiste `Saved\apri_metahuman.txt`.
- Collaudo 127/127.

## Fatto il 13 nov (giorno, Claude Code)
- **Prove leggere a oltranza** (Brendon: "prosegui a oltranza, giorno e notte"): `Tools\prova_leggera.ps1 -Modo -camminata|-collaudo|-foto -Log <nome>` (priorità bassa, 960x540, scalability 0, pool texture 400, 30 fps, guardia che chiude il gioco sotto 1,3 GB liberi; nella camminata minimo 3,4 GB liberi). Compilazione leggera: `start /belownormal`, `-MaxParallelActions=2`.
- Padroni: evoluzione esistenziale a 2 fasi, vagante evoluto se ti batte (vedi `Docs\DECISIONI_13_NOV.md`); **evoluzioni proprie** (piano 20 radici, 30 marea, 40 lava: a metà vita balzano nel loro elemento, colpiscili forte per spezzare); **i mostri non attaccano né feriscono mai i padroni**; **i piccoli scappano dal padrone**, che è sempre più veloce (+12%) di tutti i mostri del piano (`GolaBossVelocita`).
- `-camminata`: il camminatore aggira gli ostacoli (passi di lato alternati); "BLOCCATO DAVVERO" solo dopo 6 tentativi. Prima prova: si incastrava nel recinto del campo d'addestramento davanti alla Gilda.

## Turno estetica 72 ore (13→16 nov, Claude Code) — dettagli e stato in `Docs\PIANO_ESTETICA.md`
- **DX12 + Lumen Lite** (GI media, niente riflessi Lumen, SSR): GIOCA.bat `-dx12`, DefaultEngine GI=1/Refl=2/MeshDistanceFields; TAA 85% (TSR costava 5 ms). Soglia ~51 fps a 1600x900. Prova DX12 isolata: `Tools\prova_lumen.ps1`; `prova_leggera.ps1 -Qualita gioco` = DX12+Lumen, la modalità leggera resta DX11.
- **Misurare gli fps** solo con `-camminata -novideo` (la registrazione video e gli scatti li falsano); ProfileGPU automatico negli scatti 09_piazza e 11_piano1 del `-foto`; `-fotopiano=N` per un bioma.
- Nuovi file: `GolaTerreno.cpp` (terreno naturale di Soglia), `GolaVoragine.cpp` (la Gola: tubo di roccia scuro + pareti LavaTube + nebbia locale + respiro rosso), `GolaCittaMateriali.cpp` (PBR Poly Haven sulle case per nome di materiale; `GcmPBR` usata anche dai piani), `GolaPavimento.cpp` (pavimento continuo dei piani), `GolaRocceAiCubi.cpp` (cubi visibili → massi).
- **Kit "rovinato" Geometry Script**: `Content\Python\gola_gs_kit.py` → /Game/LaGola/GS (muri/pavimenti/soffitti irregolari, usati dal piano 11 in giù). Plugin GeometryScripting attivo.
- Materiali dei pacchetti Fab con flag ISM: `gola_mat_flags_pacchetti.py` (senza: bianco-grigio di riserva).
- Luci puntiformi oltre (raggio + 35 m) spente dal gestore ombre (Soglia da 42 a 55 fps in DX11).
- **Launcher Epic non controllabile** in automatico: gli asset Fab li aggiunge Brendon (lista in `Docs\DA_FARE_BRENDON_LAUNCHER.md`). Pipeline AI immagine→3D: `D:\AI\genera.ps1` (ComfyUI_Gola + TRELLIS 2, ~2h20 a modello, solo a PC libero).

## Fatto la notte 19→20 nov (Claude Code) — resoconto in `Docs\RESOCONTO_NOTTE_20_NOV.md`
- **Istruzioni di Brendon riassunte** in memoria `istruzioni-brendon.md`: rileggerle a ogni ripresa. Riferimenti dei menu (Cyberpunk, Skyrim, Wukong) in `riferimenti-menu.md`.
- **Menu**:
  - C = Personaggio alla Cyberpunk (corpo vero, camera `GolaVistaPersonaggio` in GolaHUD.cpp); I = Inventario.
  - Menu a tutto schermo con la scala limitata a `H/790` (a 900 px uscivano dallo schermo).
  - Talenti col cielo alla Skyrim; stile unico dei pannelli in `PannelloDC`.
  - `Wrap()` restituisce l'ALTEZZA, non la Y finale (era la causa dei testi sovrapposti).
- **Armi**: `GolaArmaVfx.cpp`, elemento sulla lama più scia; prova `-foto -fotoarmi`, forzatura `gola.ArmaVfxElem N`.
- **Animazioni fuse**: `GolaAnimInstance` (C++, niente AnimBP); `GolaAnimGioca`, `GolaAnimRate`, `GolaAnimLunghezza` al posto di PlayAnimation e SetPlayRate.
- **Case generate**: `GolaCasaProc.cpp`.
  - `GolaCasaLotto` crea file di case; gli edifici speciali passano da `House()` in GolaGameMode.
  - Pezzi in ISM semplici: con HISM sparivano piani interi.
  - Timpani con `/Game/LaGola/GS/SM_GS_Prisma` (`gola_gs_prisma.py`).
  - Banco di prova `-foto -fotocase`.
- **Attenzione, terreno**: il passaggio di GolaTerreno solleva TUTTO ciò che ha Z tra -60 e 600. Le case hanno il tag `GolaNoTerreno` e si appoggiano da sole con `GolaTerrenoAltezza`. Lastre larghe vanno al punto più basso; i muri si allungano fino a coprire il dislivello.
- **Salvataggi**: dopo la creazione, scendendo e uscendo.
- **Prestazioni**:
  - GIOCA.bat è fluido (90 fps, niente -registra); GIOCA_BELLO.bat ha la qualità piena.
  - `gola.FpsMax` e `gola.Risoluzione`: prima il codice rimetteva 60 fps.
  - Materiali condivisi in `Prop` e `TexMatFor`.
  - Le prove automatiche restano a ~48-50 fps qualunque cosa si spenga: probabile limite della finestra in secondo piano.
- **Foto mirate**: `-foto -fotosolo=09j,09k` (prefissi degli scatti). Scatti nuovi dei menu: 09j-09m.
- **MetaHuman**:
  - Creare e costruire da script funziona fino al rig e alle texture, che richiedono il servizio online con login Epic (va confermato in Edge da Brendon).
  - Il corpo e il volto modello del plugin (`/MetaHumanCharacter/Body/IdentityTemplate/SKM_Body`, `/MetaHumanCharacter/Face/SKM_Face`) si usano senza login. Prova `-corpomh` / `gola.CorpoMH`, spenta.
  - Le animazioni riadattate dal corpo MakeHuman (`gola_mh_retarget.py`) hanno pose sbagliate: rifarle dai Mixamo originali.
- **Launcher Epic**: i clic automatici non funzionano (dialogo "associa .uproject" bloccato).

## Fatto la mattina del 20 nov (Claude Code)
- **Corpo MetaHuman completo** (`-corpomh`, `GIOCA_PROVA_METAHUMAN.bat`):
  - Pelle, occhi, denti e ciglia dal plugin (`GolaMHVesti` in GolaPlayerBody.cpp).
  - Texture del corpo con la biancheria di lino: `Tools\Blender\mh_corpo_bc.py` → `gola_mh_tex_importa.py`.
  - Abiti medievali MakeHuman adattati al corpo, pipeline in tre passi:
    1. `gola_mh_esporta_corpo.py` esporta corpo e volto in **glTF**; l'FBX va in crash con `MeshObject` assert.
    2. `Tools\Blender\mh_abiti_adatta.py`: scheletro MakeHuman nelle proporzioni MetaHuman, shrinkwrap a 12 mm, esportazione di una **mesh statica**.
    3. `gola_mh_abiti_import.py`: con Geometry Script trasferisce i pesi dal corpo e crea lo skeletal mesh sullo scheletro MetaHuman vero. Così l'orientamento delle ossa resta giusto per il leader pose.
  - Capelli con lo stesso metodo: `mh_capelli_adatta.py` + `gola_mh_capelli_import.py`, tutti i pesi sull'osso `head`.
- **Trappole**:
  - I materiali vanno passati nelle opzioni di `create_new_skeletal_mesh_asset_from_mesh`: impostati dopo, tutte le sezioni prendono il primo.
  - Prima di unire gli oggetti in Blender, dai lo stesso nome alle UV.
  - Il volto glTF ha un'origine 11 cm più in alto della giuntura `head` del corpo.
  - Il primo scatto dopo l'avvio mostra la pelle bianca: lo shader MetaHuman è ancora in compilazione.
- **Groom MetaHuman** (`gola.MHCapelli`): spenti, sul volto modello i ciuffi escono dietro la nuca.
- **Soglia**:
  - Impronte delle case (`GCkImpronte`, `CkLibero`, margine 150 cm, `GolaCasaOccupa` per chiesa, torre e stalla): le file non si compenetrano più.
  - `GtGriglia` lavora per anelli [RMin, RMax) con i vertici spinti sui cerchi: niente bordo a scalini tra città, campagna e monti.
  - Campagna a prato con `aerial_grass_rock` (Poly Haven, `gola_pbr_solo_tex.py`).

## Fatto la notte 20→21 nov (Claude Code) — dopo le critiche di Brendon ("i tuoi test fanno schifo, gioca come un umano")
- **Prove da giocatore**:
  - `Tools\prova_umana.ps1` gira alla qualità di GIOCA.bat, con priorità alta e la finestra in primo piano.
  - **Osservatore** (`GolaOsservatore` in GolaTest.cpp, `-osserva` / `gola.Osserva`) scrive in `Saved\osservatore.txt`: scatti oltre 50 ms, fps ogni 10 s, personaggi che appaiono, spariscono o saltano davanti alla camera.
  - La camminata si guarda intorno e scrive cosa blocca il passo.
  - Foto mirate: `-fotozona=X,Y,H` (dall'alto, di sbieco, ad altezza d'occhi) e `-fotofolla` (camerino dei cittadini).
- **Scatti**:
  - I suoni e le voci mancanti rifacevano un `LoadObject` a ogni uso: era un caricamento sincrono, 313 in mezz'ora di partita di Brendon. Ora c'è la cache `GolaSoundPath`.
  - Stessa cosa per le animazioni mancanti della folla.
- **Folla**:
  - Regola "chi è inquadrato non cambia mai corpo": il popping è passato da decine al minuto a 0-5 per partita.
  - Cittadini = personaggi MakeHuman (`/Game/LaGola/NPC/Umani`) con animazioni Mixamo riadattate (`gola_civ_mixamo_imp.py` + `gola_civ_mixamo_rt.py`, in `Anim2`).
  - **Trappola**: la radice MakeHuman è scalata ×100 e le animazioni riadattate la riportano a 1, quindi l'omino è alto 1,5 cm. `GolaAnimInstance` blocca radice e bacino anche nella scala.
- **Gola leggibile**:
  - Via il parapetto di 96 massi e via i massi sopra l'orlo; c'è una staccionata bassa sull'orlo.
  - Via le mura interne attorno alla piazza (`gola.MuraInterne`).
- **Paesaggio**:
  - Bosco di abeti Poly Haven con Nanite (`gola.Bosco`, `GolaTerreno.cpp`).
  - Natura fotografica al posto del kit Stylized (`gola.NaturaVera`).
  - Muri e tetti delle case spariscono alla stessa distanza (prima restavano le "piramidi").
- **Niente Nanite** (progetto in SM5, `r.Nanite.ProjectEnabled=False`).
  - **Trappola**: accenderlo in tutto il progetto fa passare a Nanite centinaia di modelli importati da Interchange (che li segna Nanite di default). Risultato: ricostruzioni a ogni avvio, gioco a 8 GB e materiali grigi senza flag Nanite.
  - Abete: LOD fatti togliendo card intere (`Tools\Blender\albero_lod.py` â†’ `gola_alberi_lod.py` â†’ `SM_Abete_C_LOD`, 505k/85k/15k triangoli). Le distanze dei LOD si scrivono a runtime con `GolaAbeteLOD`: Geometry Script non le imposta.
  - Alberi lontani = **impostori**: `Tools\Blender\albero_impostore.py`, foto su tre piani incrociati.
  - I boschi vanno in **HISM**: con un ISM semplice un solo LOD vale per tutto il componente e nessun albero viene scartato fuori vista (10 fps).
  - Materiali degli alberi: `gola_fogliame.py`, uno per sezione, con le texture dentro.
- **Trappola, materiali**: i padri glTF di Interchange (`/InterchangeAssets/gltf/M_Default` ecc.) non avevano il flag per le istanze; ora l'hanno (`gola_mat_flags_basi.py`).
- **Collaudo dopo materiali nuovi**: la prima volta gli shader DX11 si compilano durante la prova e i tempi saltano (121/138). Al secondo giro: 134/137.
- **RAM**: `prova_umana.ps1 -SogliaGB` scrive anche la memoria del gioco (oggi circa 4,2 GB di working set).

## 21 nov (giorno, Claude Code) — Brendon: "non finire mai il turno" e "concentrati solo sull'estetica"
- **Turno continuo**: niente chiusura, si lavora finché lui non dice stop (promemoria ogni 30 min). Build cotta: **ignorala** (deciso da lui).
- **Estetica fatta**:
  - nuvole volumetriche su Soglia (`gola.Nuvole`, GolaCieli.cpp);
  - erba viva attorno al giocatore in campagna (`GolaErba.cpp`, `gola.Erba`, `gola.ErbaDensita`): celle da 12 m riciclate, ciuffi Poly Haven `grass_medium_01` mid/large ×2-3, materiale `M_Gola_Erba` (`gola_erba_mat.py`);
  - prato anche dentro le mura (`gola.PratoCitta`); terrazze non circolari, griglia del terreno più fine (4-4,5 m);
  - materiale a pendenza `M_Gola_Pendio` sui monti (prato e roccia, `gola_pendio.py`, `GcmPendio`); bosco di 5000 alberi, impostori sulle pendici fino a ~53°;
  - Gola a otto fasce di roccia più chiare, foschia chiara e rossa dal fondo;
  - personaggi umani con un nome sui corpi MakeHuman (`NpcUmano`, `gola.NpcUmani`); specchio del creatore in vetro scuro.
- **Trappole**:
  - un materiale nuovo o ricompilato si vede GRIGIO (o a scacchi) al primo avvio: gli shader si compilano durante la prova. Giudica solo dal secondo giro.
  - Seconda scala della texture in `M_Gola_PBR`: parametro `Macro` (0 di base, 0,4 sul terreno). Sulle superfici a disegno regolare (ardesia, coppi, selciato) faceva quadrettoni da 1 m che sembravano il materiale a scacchi.
  - Erba con le normali in su: serve specular bassa, altrimenti di taglio riflette il cielo e diventa grigio-blu. I ciuffi `tiny_*` sono foglie da 10 cm; `small_a` ha erbacce nere.
  - Il centro della Gola è a (0, 10500), non nell'origine.
- **Prove**:
  - `-fotodiag`: griglia 8×5 di raggi dalla camera; nel registro `[FOTODIAG]` scrive attore, tag, scala, posizione, mesh e materiale di ogni punto dello scatto.
  - `-fotosolo=03,04,08b` ora accetta più prefissi, ma vale solo per gli scatti della città (creatore e piani girano comunque).
  - Nelle prove di foto l'osservatore non accende più `stat game`.

## Notte 21→22 nov (Claude Code) — Soglia a imbuto. Ordine di Brendon: Soglia completa → per ogni 10 piani mostri+padrone poi ambiente → fino al 100 → covo, intermezzi, rifugio
- **Nuovi file**: `GolaStagno.cpp` (stagno del Sale: conca nel terreno via `GolaStagnoQuota` dentro `GolaTerrenoAltezza`, riva, pontile, barche), `GolaMolo.cpp` (molo dei Discensori a sud con la gabbia = `stairs_down`; balza delle corde a ovest = arrivo della corda dal piano 1, `GArrivoCorde`; luci, ponteggi e scala dell'abisso), `GolaBaracche.cpp` (Bassifondi sull'orlo, palafitte), `GolaStrade.cpp` (strade = nastri continui sul terreno; `gola.StradeNastro`), `GolaCaseVillage.cpp` (case vere del Medieval Village Megascans al posto delle file procedurali; `gola.CaseVillage`).
- Tutto ciò che si costruisce dopo il terreno sta in `GolaTerrenoApplica` (fine) con il tag `GolaNoTerreno`. `GolaCasaLibera`/`GolaCasaOccupa` per non sovrapporsi alle case.
- **Spirale**: 4 bracci + 4 vicoli `A + 55*ln(r/6000)` gradi (GolaBorgo `Spir`, `SuStrada`; GolaStrade; GolaBaracche). Le lastre sottili in città si inclinano col pendio (GolaTerreno, istanze e attori sotto Z -30).
- **Pozzo**: normali vere + costoloni nel tubo (GolaVoragine), fasce scure esponenziali. Dall'orlo di sbieco la parete sembra ancora un fondo piatto: da migliorare.
- **Medieval Village**: scaricato dal launcher in `D:\Fab_Download\VaultCache\MedievalGame_5.3\data` (il launcher resta su "Inizializzazione" ma i file ci sono); cartelle Megascans/MSPresets/Meshes/Materials/Textures SPOSTATE in Content (`Tools\sposta_village.ps1`), mappa copiata (`Tools\copia_village_mappa.ps1`). Pezzi letti con `gola_village_estrai.py` → `Tools\village_case.pl` → `Content_Raw/Dati/case_village.txt` (12 case). `gola_village_misure.py` mette il flag ISM ai materiali.
- **Trappole**: il download del launcher su D: blocca il compilatore (PCH letto a 6 MB/s): chiudi il launcher prima di compilare. `-fotozona=X,Y,H;X2,Y2,H2` fa più zone. Nei comandi bash i decimali di PowerShell hanno la virgola.

## 23 nov (notte, Claude Code)
- **Trappola, materiali del motore**: il 22 nov alle 13:53 il launcher Epic (verifica/aggiornamento) ha riscritto `Engine\Plugins\Interchange\Assets\Content\gltf\M_Default.uasset` togliendo il flag per le istanze → tutti i modelli Poly Haven in HISM (felci, radici, cespugli, anche in città) col materiale di riserva. Rimedio: `gola_mat_flags_basi.py` (commandlet); copie già corrette in `Tools\motore_patch\Interchange_gltf` da ricopiare se il launcher le riscrive ancora. Controllo: nel log del gioco `missing usage flag`.
- Sezioni del Bosco provate (piano 11: 21 sezioni, 1326 arredi). Con le sezioni attive i vecchi arredi bassi del Bosco e la Selva di Brace (fiamme gialle piatte sopra i muri) non si generano più.
- **Trappola, spegnimento improvviso** (23 nov mattina): il file `.git\refs\heads\main` era tutto a zeri ("your current branch appears to be broken", git status con tutti i file "A"). Rimedio: scrivere nel file l'ultimo hash di `.git\logs\HEAD`. Dopo lo spegnimento la prima prova mostra case e assi a scacchi/grigie (shader da ricompilare): giudica dal secondo giro.
- Dungeon a sezioni acceso su 1-100 (tranne 69), provato in foto per bioma e con 3 giri dei biomi senza crash. Lava della Caldera = caselle vuote (`bMzLava`) col disco di lava di GolaAcqua.cpp. Avventori degli interni e NPC non umani (tranne orchi e demoni) sui corpi MakeHuman.
- **Asset Fab da script** (23 nov): Brendon ha fatto l'accesso a Epic nel pannello browser. Aggiungere un asset gratuito alla libreria: `POST https://www.fab.com/i/listings/<uid>/add-to-library` con `offer_id` della licenza a prezzo 0 (da `GET /i/listings/<uid>`, campo `licenses`), header `X-CsrfToken` = cookie `fab_csrftoken`. Scaricare i file non-Unreal (fbx, zip di texture): `GET /i/listings/<uid>/asset-formats/<formato>` → `files[].uid` → `.../files/<fileUid>/download-info` → `downloadUrl` firmato (5 minuti) → curl in `D:\Fab_Download\Fab_FBX`. Il formato Unreal si prende solo da launcher o pannello Fab dell'editor, che NON ricevono i clic automatici. Elenco scelto in `Docs\MOSTRI_FAB_SCELTI.md` (~700 asset in libreria).
- **Creature Fab in FBX** → `Content\Python\gola_fab_diretto.py` (vecchio importatore FBX, `Interchange.FeatureFlags.Import.FBX 0`: Interchange scarta le ossa senza pesi e le animazioni falliscono; NON passare da Blender, la scala e le pose si rompono) → `gola_fab_import.py` (master `M_Gola_Creatura`, texture del pacchetto, slot su `MI_Fab_<Nome>_0`; `create_asset` restituisce None se l'asset esiste già). `TexturizeCreature` non ridipinge i materiali MI_Fab / figli di M_Gola_Creatura. Prova `-foto -fotomostro=Nome1,Nome2`. Fatto: Pellegrino_Senza_Volto = ROG Stickman (vecchio modello in `/Game/LaGola/Nemici_Vecchi`).
- **Creature Fab in formato Unreal** (23 nov sera): il launcher (Fab → La mia libreria → icona sulla scheda → LaGola → Aggiungi al progetto) le mette in `/Game/<Pacchetto>`; `Content\Python\gola_fab_ue.py` copia modello e clip in `/Game/LaGola/Nemici/<Nome>` (Ghoul = Whisper, Strzyga = Vampyr). I materiali dei pacchetti (fuori da /Game/LaGola) non vengono ridipinti. Texture 4K → `gola_fab_tex2k.py` (2048), altrimenti si costruiscono in partita (creatura grigia, gioco a 6 GB). NON chiudere il launcher (riaprendolo torna il riquadro "File di progetto non associati", che ignora i clic automatici: serve Brendon); per la RAM basta ridurlo a icona. Content/ non è in git: lo script NON deve cancellare cartelle intere (Ghoul perso e ricopiato).

## Notte 23→24 nov (Claude Code) — creature Fab nel gioco
- **Nel gioco**: Ghoul e Ghoul Anziano = Whisper; Strzyga = Vampyr; Kraken Giovane e dalle Cento Braccia = Kraken; Barghest e Lupo di Basalto = Barghest (Quadruped, senza criniera e coda che sono mesh a parte); Peluda = Drago di montagna; Chimera = Grifone; Goblin = Dark Fantasy Goblin (Bento Pack, FBX). Scelte e scarti di Brendon in memoria `scelte-modelli-fab.md`.
- **Launcher**: gli asset per versioni vecchie mostrano "Nessun progetto compatibile" e la finestra ignora i clic automatici: serve Brendon ("Mostra tutti i progetti" → LaGola → versione più alta, es. 5.5). Con Unreal aperto il download fallisce.
- **Trappola, FBX in metri** (Bento Pack, UnitScaleFactor 100): `convert_scene_unit` converte il modello ma NON le clip (bacino a 0,64 cm, corpo schiacciato in un punto), e `import_uniform_scale` sulle clip viene ignorato. Soluzione: importare tutto in metri e lasciare che `AGolaFoe::Build` porti le creature Fab a 1,9 m (limite minimo 0,5 cm).
- **Mare sopra il mare**: `GolaMareSoffitto` (piani 41-50, superficie a 60 m che segue la camera), `GolaMareSotto` (fondo degli affacci del 40). `M_GolaAcqua` ha il parametro `Scala` delle onde (1 = pozze). Clip: `-foto -clipmare=A|B` → `Saved\Video\mare_X`, montaggio con `D:\Foodja Ads D\_tools\ffmpeg.exe` in `Saved\Clip`.
- **Trappola, fps nelle prove** (24 nov): la `-partita` salvava una foto al secondo anche con `-novideo` (scatti da 280 ms, fps dimezzati): corretto. Per gli scatti usa `-hitches` (stat dumphitches, soglia 100 ms, pile nel log "Thread Hitch"); `-nomostri` toglie i mostri comuni per confronto. Cripte con i mostri Fab: 41-77 fps.
- Parti separate delle creature Fab (criniera, coda): `SK_<Nome>_Parte1..4` accanto al corpo, attaccate da `AGolaFoe::Build` con leader pose (elenco `PARTI` in `gola_fab_ue.py`).

## 24 nov (pomeriggio) — perché la partita di Brendon scattava
- **Pulizia di Zen in partita**: partiva ogni 6 ore (78 s di disco fisso occupato al piano 10). Ora ogni 30 giorni (`[Zen.AutoLaunch] ExtraArgs` in DefaultEngine.ini); da verificare al prossimo avvio nel log (`Launching executable`).
- **Asset nuovi mai avviati**: i gatti e i maiali hanno costruito mesh e texture durante la sua partita. Regola: dopo aver aggiunto asset al gioco, avvisalo o fai un giro tu prima che giochi.
- Primo avvio a disco freddo: 9 minuti (registro degli asset 110 s; nelle prove 140-280 s in tutto). Tolti 7000 file di attori delle mappe demo (`__ExternalActors__`, `Maps` → `D:Fab_DownloadNonUsati`): per rifare `gola_village_estrai.py` vanno rimessi in Content. Da rimisurare.
- **Avvio veloce (24 nov sera)**: indice asset fermo al 23 nov perché `-game` e i commandlet NON lo scrivono mai (125 s a ogni avvio) → dopo ogni pacchetto nuovo `Tools\indice_asset.ps1` (editor vero, 2-3 min). Il gioco ora ha `-AssetGatherAll=false`, `-DisablePlugins=` (elenco in `Tools\plugin_spenti.txt`, -1 GB di RAM) e Zen sempre acceso (`LimitProcessLifetime=False`). Misura: `Tools\misura_avvio.ps1`. Da 487 s a 25-31 s a caldo; a freddo 60-140 s (disco meccanico).
- **Discesa**: `GolaPrecarica.cpp` (elenchi `Saved\Precarica\strato_N.txt`, si rigenerano con `-annotastrati -girostrati=K`); clip/voci/suoni con `GolaCaricaDopo`. `-triangoli` scrive la classifica dei modelli più pesanti.
- **Massi del Lava Tube** ridotti (622k → 25k triangoli; originali in `D:\Fab_Download\NonUsati\originali_mesh`) con `gola_alleggerisci.py`; abeti del Bosco dal LOD2. Da rimisurare: Bosco (era 20 fps, 130 M triangoli). **Non lanciare `du` su cartelle grandi durante una misura**: falsa tutto.

## Notte 24→25 nov — protagonista e dungeon (Brendon: stop nuovi mostri; estetica solo protagonista; poi i dungeon)
- **Protagonista** (`GolaProtagonista.cpp`, `gola.Protagonista`): corpo MakeHuman hm08 ricostruito dai target di MPFB sullo stesso scheletro di SK_Gola_Corpo (tutte le animazioni valgono). `Tools/Blender/protagonista.py` (nucleo: 97 morph, giunture riportate sullo scheletro unico con `riporta`) + `protagonista_esporta.py` (31 FBX in Content_Raw/Protagonista) → `Content/Python/gola_pg_import.py` (vecchio importatore con `convert_scene_unit`, `import_normals`; texture `never_stream`, altrimenti capelli piatti) → `/Game/LaGola/Protagonista`. Giro completo: `Tools/pg_giro.sh [exp] [imp|mat]`, foto `-fotopg`. La pelle coperta dai vestiti è tolta dalla mesh: il personaggio è sempre vestito. Campi nuovi del creatore in `FGolaAppearance::Tratti` (GolaPgTratti, TipoPelle).
- **Dungeon a stanze pronte**: `gola.SezioniPiano` 7 (accampamento, 5 aree, uscita; prima 21) + catalogo di 88 stanze per bioma (`Tools/genera_sezioni.pl` → `Content_Raw/Dati/catalogo_*.txt`, incollato da GolaSezioni). Piano costruito in 0,4-2,5 s, 60-70 fps. `GolaRocciaPiena` (GolaPavimento.cpp): tutto ciò che non è stanza è altopiano di roccia. Foto di tutti i biomi: `Tools/giro_foto_piani.sh`.
- **Collaudo**: salvava una foto a fotogramma (2 fps): ora una ogni 2 s; usa `-novideo` (`Tools/giro_notte.sh`, ~42 min). 134/136.
- **Trappole**: i comandi bash da più di 10 minuti passano in sottofondo e quello dopo parte subito → due Unreal insieme: metti tutto in UN giro (`pg_giro.sh`, `giro_notte.sh`). `pkill`/filtri su "misura_avvio" uccidono anche il proprio comando. Perl `s{}{}` con graffe non bilanciate rovina i file: usa sed o script piccoli.
- Spazio D: elenco in `Saved/spazio_d.txt`; recuperabili col suo ok VaultCache 37, Trellis2 33, Progetti 22, ComfyUI 16 GB.

## Notte 26→27 nov (Claude Code) — RAM piena tutta la notte, solo lavoro su testo
- Chrome aperto tutta la notte (63 processi, memoria impegnata 28-30 GB su 33): il sistema di permessi NON lascia chiudere Chrome da script. **Niente compilazione con la memoria impegnata oltre ~27 GB**: si rischia di bloccare il PC.
- Stanze: `Tools/valida_stanze.pl` (controllo), `Tools/ripara_stanze.pl` (SOLO per i catalogo_*: sulle sezioni a mano mura gli arredi voluti). Corrette l uscita del Mare chiusa nel cranio, il ponte sul crepaccio, il porto e 15 stanze del catalogo delle Cripte.
- 30 stanze a mano nuove (`Content_Raw/Dati/mano_<bioma>.txt`, tutti i biomi). `GolaSezioni.cpp` le legge e le preferisce (bonus +2): **DA COMPILARE**, insieme alla copia di sicurezza dei salvataggi e allo slot di prova (`GolaGameMode.cpp`, 25 nov). Resoconto in `Docs/RESOCONTO_NOTTE_27_NOV.md`.

## 29 nov (Claude Code) — combattimento finito, poi carta bianca
- **Brendon**: finito il combattimento decido io la priorità (memoria `carta-bianca-dopo-combat.md`). Spunti di storia suoi in `Docs/Lore/Spunti_di_Brendon/`.
- **Arene**: tutte e 20 viste e sistemate (resoconto in `Docs/COMBATTIMENTO_NUOVO.md` sez. 15-16). Stanza del padrone a 250 m dal piano; aggancio dei padroni fino a 50 m; camera da duello scalata anche sull'altezza (max 3,4).
- **Segnali di pericolo**: anello rosso (`SM_VFX_Anello_Cura` tinto via SpawnVFX). **Trappola**: una MID non può avere per padre una MID (`GolaVfxAdditivo` restituisce MID: usa `Parent` + `CopyParameterOverrides`); il materiale additivo su un cilindro qualsiasi resta invisibile (vuole le UV dei modelli VFX).
- **Occlusione della camera** (`GolaCameraOcclusione` in GolaCharacter.cpp): oggetti con raggio < 9 m tra camera e giocatore (o attorno alla camera, < 20 m) nascosti finché coprono. I muri grandi restano.
- **Avvio lento = indice degli asset vecchio** (30 nov: 181 s -> 32 s): dopo OGNI importazione di asset (musiche, modelli, texture) lancia `Tools/indice_asset.ps1` (editor vero, ~3 min). Controllo: data di `Intermediate/CachedAssetRegistry/*.bin`.
- **Scatti in città**: la precarica dall'editor legge i pacchetti sul thread del gioco (0,6-4,6 s): niente modelli scheletrici in sottofondo e, in città, solo dentro edifici/dialoghi/pausa/creatore. `Tools/scalda_ddc.sh` (gioco con `-scaldaddc`) prepara la cache, ma da solo cambia poco. L'avvio lento (fino a 200 s) è il disco meccanico (1000 pacchetti al primo fotogramma).
- **Trappola, compilazione appesa**: un UnrealBuildTool (`dotnet ... -WaitMutex`) rimasto aperto blocca le compilazioni dopo (giro_notte fermo 4 ore). Se una compilazione non finisce: `Get-CimInstance Win32_Process` → chiudi il dotnet di UnrealBuildTool.
- **Chiave del piano**: dopo 6 minuti senza chiave compaiono le orme del portatore; pietà dopo 25 uccisioni.
- Prove: `bash Tools/giro_combat.sh nocomp piano=N` registra il combattimento coi mostri comuni di un piano; `-foto` + fogli di miniature in `Saved/Foto/_foglio_*.png`.
