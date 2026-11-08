# La Gola — sistemi di gioco (aggiornamento 5 novembre 2026)

Completa `la-gola-design.md` con i sistemi aggiunti dopo la v0.1. Sono regole e "binari", non grafica: restano validi quando arriveranno modelli, texture e voci definitivi.

## 1. Combattimento

### Tempismo
- **Il colpo arriva alla fine del preavviso.** L'animazione del nemico si adatta, così il colpo cade quando il cerchio si chiude.
- **Schivata perfetta.** Se ti colpiscono nei primi 0,3 s della capriola, il mondo rallenta per un attimo, recuperi 15 di stamina e il colpo successivo è critico (×2,2).
- **Affondo.** Un attacco entro 0,35 s dalla fine della capriola fa danno ×1,8 e ha più portata.
- **Uccisione.** Quando un nemico muore il mondo si ferma per un istante (micro-fermo).

### Stili di lotta per famiglia
| Famiglia | Trucco | Come leggerlo |
|---|---|---|
| Non morti | **Colpo ritardato**: 40% dei colpi, +0,25–0,5 s di preavviso | Il cerchio resta acceso più a lungo: aspetta, poi para. |
| Erranti e demoni | **Finta**: 22% dei colpi | Il cerchio si spegne a metà e si riaccende con un colpo rapido (0,3 s). |
| Bestie | **Doppio morso**: anche le comuni legano un secondo colpo (28%) | Dopo il primo morso resta pronto. |
| Spiriti | **Balzo**: 30% scivolano di lato prima di colpire | Il colpo arriva da un'altra direzione. |
| Draghi | **Onda dopo il pesante**: 75% | Allontanati, non parare. |

Élite, capi e boss usano il trucco il 30% più spesso. La prima volta che compare, un suggerimento a schermo lo spiega.

### Boss
- **Esausto.** Dopo un colpo imparabile, un'onda o una carica il boss resta fermo per 1,6 s (il miniboss per 1,2 s). Il cerchio diventa bianco e i colpi fanno **+50%**.
- **Combo con nome.** Ogni boss ha 2 sequenze sue (per esempio Annis: Dita Lunghe e Ninna Nanna; Gashadokuro: Schiacciata a Tre Tempi e La Fossa si Apre); gli altri usano quelle della loro famiglia. Il nome compare a schermo; l'ordine cambia, il ritmo si impara (30/45/60% secondo la fase). Ogni combo finisce con il boss esausto; se lo stordisci si interrompe.
- **Cerchi a terra.** Dalla seconda fase (2/3 della vita) cerchi sotto i piedi del giocatore che esplodono dopo 1,3 s. Fase 2: 2 ogni 8–11 s; fase 3 (1/3): 4 ogni 5–7 s. Uno compare sempre dove sei. Danno 55% del colpo più forte, non parabile.
- **Fasi:** battute per ogni padrone, rinforzi in fase 2, rabbia in fase 3.

### Gruppi
- Se un compagno sta già addosso al giocatore (entro 3 m), chi arriva dopo **gira alle spalle**.
- Chi ha attacchi a distanza **resta tra 6 e 13 m** e tira mentre gli altri ti tengono occupato.

## 2. Piani del boss e tane
- **Il piano del boss è un piano come gli altri.** La Chiave del Piano apre la **porta della tana**. Una volta aperta, le scale dentro la tana non chiedono un'altra chiave.
- **Tana uguale per tutti**, forma fissa per blocco: 0 cerchio con 4 pilastri; 1 anello attorno a un albero; 2 croce; 3 quadrato con una X di lava; 4 sala a colonne; 5 cerchio di 8 statue; altri: cerchio aperto. Bracieri sulle diagonali. Cambiano solo i piani attorno.
- **Il boss vaga, ma non è mai una seccatura.** Se arrivi alla tana e il padrone è in giro, il gioco te lo dice. Aprendo la porta con la chiave parte il **richiamo**: torna in circa 6 s. Puoi cercarlo prima con la Bussola di Sangue (B): se lo uccidi fuori dalla tana è una **preda errante** (ricompensa ×2, +3 Onore, tana aperta senza chiave). Quando torna a casa ci resta.
- **Argano**: una volta raggiunto un piano puoi scendere direttamente a qualsiasi piano fino al più profondo raggiunto (sinistra/destra ±1, PagSu/PagGiù ±10).

## 3. Missioni con storia (Gilda)
16 storie su 8 committenti: famiglia Varro, Tempio del Concilio, la vedova Irma, i mercanti di sale, la Vigilanza, Brannoc, gli esuli elfi e un Discensore ferito. In bacheca la **premessa**, alla consegna l'**epilogo**. L'NPC legato registra l'aiuto (Aldo, Irma, Garin, Dorn, Brannoc, Sela). `QuestsSer` ha un 11° campo, l'indice della storia.

## 4. Città e menu
- **Bottega di Maud**: schede Compra/Vendi, icone, scheda di dettaglio, ritratto e battute.
- **Fucina di Brannoc** (menu 4): Ripara (10 monete), Incastona (1 materiale → gemma d'affinità), Evolvi (5 materiali, mostra le soglie mancanti).
- **Bestiario** (L, poi sinistra/destra): specie uccise con famiglia, numero, trucco, debolezza e una frase. Salvato.
- **Opzioni** (Pausa → Opzioni): volumi, doppiaggio o solo sottotitoli, scossa camera, interfaccia 80–130%. In `Saved/opzioni.txt`.
- **NPC**: battute personali in base a piano, rango, taglia, prigione e Grigiore.
- **Diario**: 19 pagine.

## 5. Binari per i file definitivi
- **Texture**: materiale triplanare nello spazio del modello (oggi `M_GolaSkin4`, prima Skin3). Ogni parte sceglie la trama dal nome dello slot (stoffa, cuoio, pelo, osso, ferro, legno, carne, scaglie, ghiaccio, cristallo). Per sostituirle basta rimpiazzare `Content_Raw/Textures/T_<nome>_D.png`.
- **Voci**: ogni battuta tra «», o l'intera riga di un dialogo, ha un file `V_<fnv32 del testo>_F|M`. Per rifare il doppiaggio basta rigenerare i WAV (oggi Piper; più avanti Qwen3-TTS su GPU) e lanciare `gola_voice_import.py`.
- **Salvataggi**: i test automatici (`-collaudo`, `-partita`, `-foto`) usano lo slot `LaGola_collaudo` e non toccano mai `LaGola_0`.

## 6. Collaudo automatico
72 prove al 5 nov 17:40 (oggi oltre 115): tra le nuove 49 boss esausto e cerchi, 50 storie missioni, 51 fucina, 52 salvataggio, 53 bestiario, 54 combo boss, 55 Argano, 56 porta della tana, 57 opzioni.
