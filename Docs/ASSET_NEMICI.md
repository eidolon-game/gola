# Nemici provvisori — modelli riggati e animati (8 nov 2026)

Scopo: avere SUBITO un corpo con scheletro e animazioni per ogni nemico e padrone, così si provano combattimento,
combo, abilità, attacchi e punti deboli. Sono segnaposto: contano forma e proporzioni, non la qualità. Andranno
sostituiti dai modelli definitivi (vedi `Docs\Riferimenti_Asset\`).

## Pacchetti usati (tutti CC0 — pubblico dominio, uso commerciale libero, nessuna attribuzione obbligatoria)

Autore di tutti: **Quaternius** (https://quaternius.com, https://quaternius.itch.io). Scaricati senza account da
OpenGameArt (mirror ufficiale, pagina dell'autore https://opengameart.org/users/quaternius), file zip originali in
`D:\Fab_Download\Nemici\<pacchetto>\` (estratti in `x\`).

| Pacchetto | Fonte | Licenza | Usato per |
|---|---|---|---|
| RPG Characters (Nov 2020): Warrior, Rogue, Wizard, Cleric, Monk, Ranger | opengameart.org/content/lowpoly-rpg-characters | CC0 | umanoidi (goblin, hobgoblin, re, streghe, giganti…) |
| Universal Animation Library [Standard] (manichino + 45 animazioni) | opengameart.org/content/universal-animation-library | CC0 | manichini lisci (statue, ombre, riflesso, Erebo, Pastore) |
| Knight Character | opengameart.org/content/lowpoly-animated-knight | CC0 | soldati, discensori, guardie |
| Animated Human | opengameart.org/content/animated-human-low-poly | CC0 | annegati, Vecchio Bambino, Ricordo Mangiato |
| Animated Monster Pack (Skeleton, Bat, Dragon, Slime) | opengameart.org/content/lowpoly-animated-monsters | CC0 | scheletri, volanti, informi |
| Animal Pack Vol.2 (Wolf, Cat, Piranha…) | opengameart.org/content/animated-animales-low-poly | CC0 | lupi, ratti, Denti Erranti |
| Farm Animals (Horse, Cow…) | opengameart.org/content/lowpoly-animated-farm-animal-pack | CC0 | Kelpie, Bukavac, Nuckelavee, Peluda |
| Animated Fish Pack (Whale, Shark, Dolphin, Manta…) | opengameart.org/content/animated-fish | CC0 | Hafgufa, Ouroboros, La Lingua, Medusa |

Non riusciti (per chi riprova): *Ultimate Monsters* (CC0, 50 mostri) sta su Google Drive, che ha risposto "quota
superata"; *Bestiary – Dungeon Monsters Kit* (goblin, demone, scheletro, licantropo; licenza QAL, non CC0) e gli
altri pacchetti su itch.io si scaricano solo dal browser (il download automatico è bloccato). Valgono la pena per
goblin, licantropi e demoni migliori: si possono scaricare a mano con "No thanks, just take me to the downloads".

## Come sono fatti

Script: `Tools\Blender\nemici_provvisori.py` (Blender in background; `-- Nome1 Nome2` per rifarne solo alcuni).
Risultato: `Content_Raw\Nemici\<Nome>\SK_<Nome>.fbx` + resoconto `Content_Raw\Nemici\_resoconto.json`.

- **Scala**: il gioco moltiplica l'attore per `Def.Scale` (GolaGameMode.cpp). Quindi l'FBX è alto
  *misura vera ÷ Def.Scale*: un goblin (Scale 0,62) è alto 1,89 m nell'FBX → **1,17 m in gioco**. Se si cambia
  `Def.Scale` nel codice, la misura in gioco cambia di conseguenza. Umanoidi misurati in altezza, quadrupedi e pesci
  in lunghezza muso-coda, volanti in apertura.
- **Orientamento**: muso verso −Y in Blender, piedi a Z=0, esportati come le creature v4 (`axis_forward='-Y'`,
  `axis_up='Z'`, niente ossa foglia): in Unreal vanno con lo stesso `SetRelativeRotation(0,-90,0)` dei modelli di adesso.
- **Una mesh sola**: i pezzi rigidi (armi, spalline, occhi, cappucci) sono diventati pelle pesata al 100% sul loro osso.
- **Animazioni** (nomi uniformi): `Idle, Walk, Run, Attack1, Attack2, Hit, Death` sempre; `Attack3, Special, Roar` dove ci sono.
  Quelle che il pacchetto non ha sono **sintetizzate** muovendo l'osso radice sopra l'Idle (o il nuoto):
  affondo (lunge), balzo (hop), sussulto (Hit), caduta su un fianco (Death), pancia all'aria (pesci), impennata e
  colpo (slam). Sono rozze ma leggibili: si vede quando il colpo parte e da dove.

| Famiglia (sorgente) | Da pacchetto | Sintetizzate / derivate |
|---|---|---|
| Warrior | tutto; Attack1 = fendente veloce, Attack2 = fendente pesante, Attack3 = pugno, Special = capriola | — |
| Rogue | tutto; Attack1/2 = pugnale, Attack3 = pugno, Special = capriola | — |
| Wizard / Cleric | tutto; Attack1 = bastonata, Attack2 = incantesimo 1, Attack3 = pugno, Special = incantesimo 2 | — |
| Monk | tutto; Attack1/2 = colpi marziali, Special = capriola | (niente Attack3) |
| Ranger | tutto; Attack1 = pugno, Attack2 = tiro con l'arco, Attack3 = tendere l'arco | — |
| UAL (manichino) | tutto; Attack1 = jab, Attack2 = spadata, Attack3 = gancio, Special = incantesimo | — |
| Knight | Idle, Walk, Run, Death; Attack1 = spadata in corsa, Attack2 = spadata in salto, Special = capriola | Hit |
| Human | Idle, Walk, Run, Death, Attack1 = pugno, Special = salto | Attack2 (pugno + affondo), Hit |
| Skeleton | Idle, Run, Attack1, Death, Special = risveglio dalla terra | Walk (corsa rallentata), Attack2, Hit |
| Bat / Dragon | tutto (volo come Idle/Walk/Run) | Run (volo accelerato) |
| Slime | Idle, Walk, Attack1, Death | Run, Attack2, Hit |
| Wolf / Cat | Idle, Walk | Run (passo accelerato), Attack1 morso in affondo, Attack2 balzo, Hit, Death |
| Horse / Cow | Idle, Walk, Run, Death, Attack2 = impennata (Jump) | Attack1 testata, Hit |
| Whale / Shark / Dolphin / Manta | solo nuoto | Idle, Run, Attack1 affondo, Attack2 colpo dall'alto, Hit, Death |
| Piranha | nuoto, Attack1 = morso | Idle, Run, Attack2, Hit, Death |

**Goblin, Hobgoblin, Re dei Goblin** (richiesta di Brendon): tre modelli distinti con le stesse animazioni di base.
- Goblin: dal Rogue, gracile (busto, braccia e gambe assottigliati), testa +22 %, orecchie a punta, ~1,17 m in gioco.
  Attack1 = pugnalata veloce, **Attack2 = pugnalata in balzo**, **Attack3 = lancio** (gesto del mago), Special = schivata.
- Berretto Rosso: lo stesso goblin col berretto rosso a punta.
- Hobgoblin: dal Warrior (armatura), busto più largo, ~1,95 m. Attack2 = fendente pesante con affondo.
- Re dei Goblin: Warrior allargato (busto ×1,2, braccia e gambe più grosse), corona d'oro e mantello rosso, ~2,2 m.
  Roar = gesto di comando (incantesimo 2 del mago) per chiamare la banda.

I colori dei pacchetti sono restati (le texture non vengono importate: il gioco ricolora comunque con `TexturizeCreature`).

## Tabella: nemico → modello provvisorio → animazioni → note

Misura = dimensione nell'FBX; tra parentesi `Def.Scale` del codice e misura risultante in gioco.

| Nemico | Modello | Animazioni | Misura e note |
|---|---|---|---|
| Goblin | Rogue | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,89 m (×0,62 ≈ 1,1 m) gracile, testa grande, orecchie; gira in gruppo |
| Berretto Rosso | Rogue | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,86 m (×0,8 ≈ 1,2 m di corpo, 1,5 col berretto) |
| Hobgoblin | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,7 m (×1,15 ≈ 1,95 m) più grosso, armatura |
| Re dei Goblin | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special, Roar | alt. 1,71 m (×1,4 ≈ 2,2 m) massiccio, corona e mantello |
| Ghoul | Monk | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Special | alt. 1,8 m (×1,0 ≈ 1,8 m) |
| Ghoul Anziano | Monk | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Special | alt. 1,75 m (×1,2 ≈ 2,1 m) |
| Esploratore Smarrito | Ranger | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,8 m (×1,0 ≈ 1,8 m) arco: Attack2 = tiro |
| Soldato di Aurenne | Knight | Idle, Walk, Run, Attack1, Attack2, Hit*, Death, Special | alt. 1,76 m (×1,05 ≈ 1,85 m) senza spada in mano |
| Qalupalik | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,67 m (×1,05 ≈ 1,75 m) |
| Pesta (Rastrello / Scopa) | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,7 m (×1,0) il bastone fa da rastrello/scopa |
| Jorogumo | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,54 m (×1,3 ≈ 2,0 m) MANCA il ragno |
| Strzyga | Rogue | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,8 m (×1,0) |
| Pellegrino Senza Volto | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,92 m (×1,2 ≈ 2,3 m) il volto c'è ancora |
| Annegata | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,75 m (×1,0) |
| Jotun della Caldera | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,82 m (×2,2 ≈ 4,0 m) gigante |
| Yuki-onna | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,8 m (×1,0) |
| Discensore Gelato | Knight | Idle, Walk, Run, Attack1, Attack2, Hit*, Death, Special | alt. 1,77 m (×1,1 ≈ 1,95 m) |
| Annegato Sospeso | Human | Idle, Walk, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 1,73 m (×1,1 ≈ 1,9 m) |
| Sirena Rovescia | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,75 m (×1,2 ≈ 2,1 m) MANCA la coda |
| Statua che Respira | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,79 m (×1,4 ≈ 2,5 m) manichino liscio |
| Golem di Muschio | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,78 m (×1,8 ≈ 3,2 m) |
| Ombra Staccata | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,8 m (×1,0) |
| Eco Solido | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,77 m (×1,3 ≈ 2,3 m) |
| Cieco Luminoso | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,75 m (×1,6 ≈ 2,8 m) |
| Vecchio Bambino | Human | Idle, Walk, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 1,63 m (×0,8 ≈ 1,3 m) |
| Soldato di Domani | Knight | Idle, Walk, Run, Attack1, Attack2, Hit*, Death, Special | alt. 1,75 m (×1,2 ≈ 2,1 m) |
| Il Tuo Riflesso | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,8 m (×1,0) andrebbe il corpo del giocatore |
| Ricordo Mangiato | Human | Idle, Walk, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 1,8 m (×1,0) |
| Dente del Patto | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,73 m (×1,5 ≈ 2,6 m) |
| Fata Spenta | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,67 m (×0,9 ≈ 1,5 m) MANCANO le ali |
| Discensore di Rango S | Knight | Idle, Walk, Run, Attack1, Attack2, Hit*, Death, Special | alt. 1,77 m (×1,1 ≈ 1,95 m) |
| Guardia della Vigilanza | Knight | Idle, Walk, Run, Attack1, Attack2, Hit*, Death, Special | alt. 1,85 m (×1,0) |
| Scheletro di sale | Skeleton | Idle, Walk*, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 1,8 m (×1,0) |
| Capitano d'Ossa | Skeleton | Idle, Walk*, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 1,82 m (×1,1 ≈ 2,0 m) |
| Ratto di sale | Cat | Idle, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,5 m (×0,6 ≈ 0,9 m) gatto al posto del ratto |
| Ratto Madre | Cat | come sopra | lungh. 1,29 m (×1,4 ≈ 1,8 m) gatto al posto del ratto |
| Barghest | Wolf | Idle, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,67 m (×1,2 ≈ 2,0 m) |
| Capobranco | Wolf | come sopra | lungh. 1,78 m (×1,35 ≈ 2,4 m) |
| Lupo di Basalto | Wolf | come sopra | lungh. 1,83 m (×1,2 ≈ 2,2 m) |
| Nue | Wolf | come sopra | lungh. 1,86 m (×1,4 ≈ 2,6 m) MANCA la coda di serpente |
| Salamandra di Brina | Cat | come sopra | lungh. 1,64 m (×1,1 ≈ 1,8 m) MANCA una lucertola |
| Peluda | Cow | Idle, Walk, Run, Attack1*, Attack2, Hit*, Death | lungh. 1,87 m (×1,6 ≈ 3,0 m) MANCANO gli aculei |
| Bukavac | Cow | come sopra | lungh. 1,75 m (×1,6 ≈ 2,8 m) MANCANO le corna |
| Kelpie | Horse | Idle, Walk, Run, Attack1*, Attack2, Hit*, Death | lungh. 1,92 m (×1,3 ≈ 2,5 m) |
| Each-uisge | Horse | come sopra | lungh. 1,87 m (×1,5 ≈ 2,8 m) |
| Falena Nera | Bat | Idle, Walk, Run*, Attack1, Attack2, Hit, Death | apert. 1,78 m (×0,9 ≈ 1,6 m) pipistrello al posto della falena |
| Mantide di Quarzo | Dragon | come sopra | apert. 1,82 m (×1,1 ≈ 2,0 m) MANCA un insetto |
| Grootslang giovane | Dragon | come sopra | apert. 1,75 m (×2,0 ≈ 3,5 m) MANCA il serpente-elefante |
| Grootslang | Dragon | come sopra | apert. 2,22 m (×1,8 ≈ 4,0 m) MANCA il serpente-elefante |
| Medusa Pendula | Manta | Idle*, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | apert. 1,5 m (×1,0) manta al posto della medusa |
| Denti Erranti | Piranha | Idle*, Walk, Run*, Attack1, Attack2*, Hit*, Death* | lungh. 1,14 m (×0,7 ≈ 0,8 m) |
| Spiritello di Leshy | Slime | Idle, Walk, Run*, Attack1, Attack2*, Hit*, Death | alt. 0,86 m (×0,7 ≈ 0,6 m) |
| Fuoco Freddo | Slime | come sopra | alt. 1,0 m (×0,8 ≈ 0,8 m) |
| Coro degli Annegati | Slime | come sopra | alt. 1,07 m (×1,5 ≈ 1,6 m) MANCA la campana |
| Granchio di Soffitto | Slime | come sopra | alt. 0,62 m (×1,3 ≈ 0,8 m) MANCA il granchio |
| Clessidra Vivente | Slime | come sopra | alt. 1,07 m (×1,5 ≈ 1,6 m) |
| Polipo di Carne | Slime | come sopra | alt. 0,94 m (×1,6 ≈ 1,5 m) MANCANO i tentacoli |
| Feto di Pietra | Slime | come sopra | alt. 1,2 m (×2,0 ≈ 2,4 m) |
| Coro di Bocche | Slime | come sopra | alt. 1,11 m (×1,8 ≈ 2,0 m) |
| Mimic | Slime | come sopra | alt. 0,9 m (×1,0) MANCA lo scrigno |

**Padroni** (le forme evolute ricevono lo stesso modello nella loro cartella, vedi sotto)

| Padrone (→ evoluto) | Modello | Animazioni | Misura e note |
|---|---|---|---|
| Annis Faccia Blu (→ dalle Mille Dita) | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 2,0 m (×1,5 ≈ 3,0 m) |
| Gashadokuro (→ Re delle Ossa Cave) | Skeleton | Idle, Walk*, Run, Attack1, Attack2*, Hit*, Death, Special | alt. 2,31 m (×2,6 ≈ 6,0 m) |
| Leshy Antico (→ dalle Radici Nere) | Monk | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Special | alt. 1,82 m (×2,2 ≈ 4,0 m) MANCANO corna e rami |
| Chimera (→ dai Tre Cuori) | Wolf | Idle, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,67 m (×2,4 ≈ 4,0 m) MANCANO le tre teste |
| Bukavac Urlante (→ delle Sei Corna) | Cow | Idle, Walk, Run, Attack1*, Attack2, Hit*, Death | lungh. 2,05 m (×2,2 ≈ 4,5 m) |
| Nuckelavee (→ Scorticato) | Horse | Idle, Walk, Run, Attack1*, Attack2, Hit*, Death | lungh. 1,43 m (×2,8 ≈ 4,0 m) MANCA il cavaliere fuso |
| Cuore di Ghiaccio (→ Rovente) | Slime | Idle, Walk, Run*, Attack1, Attack2*, Hit*, Death | alt. 1,25 m (×2,4 ≈ 3,0 m) |
| Surtr Capovolto (→ dalla Fiamma Nera) | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,87 m (×3,2 ≈ 6,0 m) |
| Kraken Giovane (→ dalle Cento Braccia) | Slime | Idle, Walk, Run*, Attack1, Attack2*, Hit*, Death | alt. 1,07 m (×2,8 ≈ 3,0 m) MANCANO i tentacoli |
| Hafgufa (→ l'Arcipelago) | Whale | Idle*, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,58 m (×3,8 ≈ 6,0 m) |
| Il Pastore Pietrificato (→ che Cammina) | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,73 m (×2,6 ≈ 4,5 m) |
| Madre di Pietra (→ dai Mille Figli) | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,5 m (×4,0 ≈ 6,0 m) |
| Camazotz (→ di Xibalba) | Bat | Idle, Walk, Run*, Attack1, Attack2, Hit, Death | apert. 2,08 m (×2,4 ≈ 5,0 m) |
| Bakunawa (→ Mangialune) | Dragon | Idle, Walk, Run*, Attack1, Attack2, Hit, Death | apert. 1,33 m (×4,5 ≈ 6,0 m) drago alato al posto del serpente |
| Cronomante Cieco (→ che Vede) | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,6 m (×2,5 ≈ 4,0 m) |
| Ouroboros di Cenere (→ Spezzato) | Shark | Idle*, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,2 m (×5,0 ≈ 6,0 m) squalo al posto del serpente |
| La Lingua (→ che Assaggia) | Dolphin | Idle*, Walk, Run*, Attack1*, Attack2*, Hit*, Death* | lungh. 1,43 m (×3,5 ≈ 5,0 m) |
| Falag (→ che Inghiotte) | Warrior | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,09 m (×5,5 ≈ 6,0 m) |
| La Prima Gola (→ Sazia) | Cleric | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,67 m (×3,0 ≈ 5,0 m) |
| Erebo (→ senza Notte) | UAL | Idle, Walk, Run, Attack1, Attack2, Attack3, Hit, Death, Special | alt. 1,5 m (×4,0 ≈ 6,0 m) |
| Nyx | Wizard | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,54 m (×2,6 ≈ 4,0 m) |
| Rahu | Monk | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Special | alt. 1,67 m (×3,0 ≈ 5,0 m) |
| Abel | Rogue | Idle, Walk, Run, Hit, Death, Attack1, Attack2, Attack3, Special | alt. 1,37 m (×1,6 ≈ 2,2 m) |

`*` = animazione sintetizzata o derivata (vedi tabella delle famiglie).

Non coperti apposta: succubi, regine, cortigiane e Marito del Velluto, cittadini e NPC (hanno già modelli propri),
cavalcature.

## Cosa manca (per i modelli veri)
- Forme che nessun pacchetto CC0 trovato ha: ragno (Jorogumo), insetti (Mantide, Falena), granchio, polipo/kraken
  con tentacoli, serpenti veri (Grootslang, Ouroboros, Bakunawa), lucertola (Salamandra), ratto, sirena, ali di fata,
  creature composte (Chimera a tre teste, Nuckelavee cavallo+cavaliere), lo scrigno del Mimic.
- Roar esiste solo per il Re dei Goblin; per gli altri padroni si può usare Special o Attack2.
- Le armi del Knight (spada, mazza: `Knight_Character\FBX\Sword.fbx` ecc.) non sono attaccate alla mano.
- Le animazioni sintetizzate muovono solo la radice: niente morsi con la mascella, niente artigli.

## Import in Unreal

Script: `Content\Python\gola_nemici_import.py` (commandlet, editor chiuso, non toccare `/Game/LaGola/Creatures`):

```
"D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "D:\LaGola\LaGola.uproject" -run=pythonscript -script="D:/LaGola/Content/Python/gola_nemici_import.py" -nullrhi -unattended -nosplash -nopause -stdout > D:\LaGola\Saved\nemici_import.log
```

- Crea `/Game/LaGola/Nemici/<Nome>/SK_<Nome>`, `SK_<Nome>_Skeleton`, `SK_<Nome>_PhysicsAsset`, `A_<Nome>_<Clip>`.
- Con `ALIAS_CODICE = True` duplica `Attack1 → A_<Nome>_Attack` e `Hit → A_<Nome>_Hurt`, i nomi che usa oggi
  `AGolaFoe::UpdateAnim`. Per provarli nel gioco basta che `Build()`/`PlayAnim()` in `GolaFoe.cpp` cerchino in
  `/Game/LaGola/Nemici/` (prima) e poi in `/Game/LaGola/Creatures/` (riserva). Attack3/Special/Roar sono pronti ma il
  codice non li chiama ancora.
- Le forme evolute (dizionario `EVOLUTE`) ricevono una copia del modello base nella loro cartella
  (es. `Re_delle_Ossa_Cave` = Gashadokuro).
- Solo alcuni: nomi (uno per riga) in `Content_Raw\Nemici\_da_importare.txt`.
- Log con prefisso `[NEMICI]` (segnala le clip obbligatorie mancanti).
