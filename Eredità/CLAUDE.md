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
- Carta bianca per aggiunte, ma dai precedenza a ciò che non andrà rifatto quando arriverà una GPU migliore.
- Ogni tanto ricordagli che volevamo spostare il lavoro su Claude Code (fatto!) e chiedi come si trova.

## Come si lavora sul codice
- Sorgenti: `Source\LaGola\*.cpp/.h` (GolaCharacter, GolaGameMode, GolaHUD (UI su Canvas), GolaGear, GolaModi, GolaTest, GolaBorgo, GolaCity, …).
- Compilazione: `"D:\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat" LaGolaEditor Win64 Development -Project="D:\LaGola\LaGola.uproject" -WaitMutex -NoHotReload -NoUBA`.
- Trappole note:
  - gli avvisi diventano errori: **niente variabili locali che oscurano altre** (rinomina, es. prefisso `Mz`);
  - un commento `//` messo a metà riga si mangia il codice dopo: usa `/* */`;
  - cambiare un `.h` fa ricompilare quasi tutto (lento con 16 GB);
  - in UE 5.8 per leggere il log del gioco usa `FGenericPlatformOutputDevices::GetAbsoluteLogFilename()`.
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

## Lavoro aperto (8 nov 2026)
- Ciclo 16: verificare nelle foto le correzioni appena fatte (terra fuori dalla piazza con texture, mappa città con foto e nord in alto, etichette mappa senza sovrapposizioni, barre mossa/modalità sopra il suggerimento, ritratto e 7 righe in Equipaggiamento, pedana del creatore senza scacchiera, macchia luminosa sul petto, piani più luminosi, Velluto non bruciato, cappello negli interni) e che passino i test 90–93.
- Poi: manina nei negozi a lista (erborista), icone vere nel negozio, minimappa vuota all'arrivo nei piani, interni di Gilda e Locanda identici, modalità rare (Tempesta, Santa, Sangue Rubato, Eco), test di Surtr che a volte fallisce.
