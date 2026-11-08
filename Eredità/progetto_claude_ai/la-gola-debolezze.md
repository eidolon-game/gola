# La Gola — Elementi e tabella delle debolezze

La tabella è stata bilanciata da Claude su richiesta; si cambia quando si vuole. I numeri sono indicativi.

## Gli otto elementi
Fuoco, Gelo (ghiaccio), Tuono, Vento, Sacro, Vuoto, **Acqua** e **Erba**.
- Acqua ed Erba sono state aggiunte. In Dark Cloud non c'erano: lì gli elementi erano Fuoco, Ghiaccio, Tuono, Vento e Sacro.
- Acqua ed Erba sono in fondo alla lista, così i salvataggi vecchi restano validi.

## Chi batte chi
Ogni elemento ne batte due ed è battuto da due. Sacro e Vuoto si battono a vicenda.

| Elemento | Batte | Debole a | Perché |
|---|---|---|---|
| **Fuoco** | Erba, Gelo | Acqua, Vento | l'acqua lo spegne, il vento lo soffoca |
| **Gelo** | Vento, Erba | Fuoco, Tuono | il fuoco lo scioglie, il fulmine lo spacca |
| **Tuono** | Gelo, Acqua | Erba, Vento | le radici scaricano il fulmine, il vento disperde le nubi |
| **Vento** | Tuono, Fuoco | Gelo, Acqua | il gelo lo ferma, la pioggia lo abbatte |
| **Acqua** | Fuoco, Vento | Erba, Tuono | l'erba la beve, il fulmine la attraversa |
| **Erba** | Acqua, Tuono | Fuoco, Gelo | il fuoco la brucia, il gelo la secca |
| **Sacro** | Vuoto | Vuoto | ciò che è vuoto non è sacro |
| **Vuoto** | Sacro | Sacro | la luce riempie il vuoto |

## Calcolo dei danni (deciso dall'utente)
**Danno = attacco base + punteggio dell'attributo × moltiplicatore**
- **×2** se il bersaglio è vulnerabile a quell'elemento
- **×1** se è neutro
- **×0,25** se è resistente

Esempio: attacco 10 e Fuoco +4 → **18** a un nemico vulnerabile al fuoco, **14** a uno neutro, **11** a uno resistente.
Poi si applicano difesa, critici e bonus (perk, cibo, stati).

**Contro di te vale lo stesso calcolo, in base alle armature**: la parte elementale del colpo nemico fa ×0,25 se le tue armature (più le gemme) sommate resistono a quell'elemento, ×2 se sommate ti rendono vulnerabile, ×1 se sono neutre.

## Regole
- **I mostri (e i boss) che usano un elemento gli resistono** (×0,25).
- **E sono vulnerabili a chi lo batte** (×2), a meno che non abbiano anche quell'elemento.
- Le famiglie dei mostri (tabella sotto) si sommano: conta il segno finale (positivo = vulnerabile, negativo = resistente).
- **Il protagonista non ha resistenze sue.** Lo proteggono dagli elementi solo le **armature** e le gemme incastonate nelle armature.
- **Sull'arma**, Sacro e Vuoto si annullano a vicenda.

## Armature: ognuna ha il suo profilo elementale
Le resistenze dei pezzi indossati e delle gemme si sommano: se il totale per un elemento è positivo sei resistente (×0,25), se è negativo sei vulnerabile (×2). Il materiale decide: il metallo chiama il fulmine, il cuoio brucia, la pelliccia tiene il gelo.

| Armatura | Resiste | Debole |
|---|---|---|
| Cappuccio di cuoio | Vento 10 | Fuoco 10 |
| Elmo di ferro | Fuoco 10 | Tuono 15 |
| Giubba imbottita | Gelo 15 | Fuoco 10, Acqua 5 |
| Cotta di maglia | Vento 10, Erba 10 | Tuono 20 |
| Mantello del Discensore | Gelo 15, Vuoto 10 | — |
| Guanti da lavoro | Erba 10, Fuoco 5 | — |
| Manopole d'acciaio | Fuoco 10 | Tuono 15 |
| Stivali da guado | Acqua 15, Tuono 10 | — |
| Schinieri | Erba 10 | Tuono 10 |
| **Corazza di Brace** (pesante) | Fuoco 40, Gelo 10 | Acqua 25, Vento 15 |
| **Pelliccia del Ghiacciaio** | Gelo 40, Vento 10 | Fuoco 25, Tuono 15 |
| **Usbergo d'Ambra** (pesante) | Tuono 40, Acqua 10 | Erba 25, Vento 15 |
| **Veste delle Correnti** | Vento 40, Tuono 10 | Gelo 25, Acqua 15 |
| **Scaglie dell'Annegato** | Acqua 40, Fuoco 15 | Erba 25, Tuono 20 |
| **Corteccia Viva** (pesante, rigenera) | Erba 40, Acqua 15 | Fuoco 30, Gelo 15 |
| **Armatura del Giuramento** (pesante) | Sacro 45 | Vuoto 30 |
| **Manto della Lacrima Nera** | Vuoto 45 | Sacro 30 |
| Anello di brace | Fuoco 25 | — |
| Amuleto del pellegrino | Sacro 20 | — |

Le armature elementali si comprano negli armaioli e negli avamposti più profondi. Nel negozio la descrizione mostra "Resiste" e "Debole".

## Stati che lasciano gli elementi
| Elemento | Su di te | Sui nemici |
|---|---|---|
| Fuoco | bruciatura | bruciano |
| Gelo | congelamento | si congelano un attimo |
| Tuono | paralisi | storditi |
| Vento | — | volano via |
| Sacro | luccicanza | — |
| Vuoto | disperazione | — |
| Acqua | toglie fiato e trascina | travolti e spinti |
| Erba | avvelenamento (spore, spine) | avvelenati |

- La **luccicanza** te la danno solo i mostri con attributo Sacro; la **disperazione** solo quelli con attributo Vuoto. Al buio la disperazione non si spegne, ma non nasce dal buio.

## Le famiglie di mostri (si sommano agli elementi)
Positivo = vulnerabile, negativo = resistente (conta il segno del totale).

| Famiglia | Fuoco | Gelo | Tuono | Vento | Sacro | Vuoto | Acqua | Erba |
|---|---|---|---|---|---|---|---|---|
| Bestia | +0,5 | 0 | 0 | 0 | 0 | 0 | 0 | −0,3 |
| Non morto | +0,3 | −0,5 | 0 | 0 | +1,0 | −0,8 | 0 | +0,3 |
| Spirito | 0 | 0 | +0,3 | +0,5 | +0,5 | −0,5 | 0 | 0 |
| Demone | −0,5 | +0,5 | 0 | 0 | +0,8 | −0,3 | +0,5 | 0 |
| Drago | −0,3 | +0,8 | +0,3 | 0 | 0 | 0 | −0,3 | 0 |
| Errante | 0 | 0 | 0 | 0 | +0,5 | +0,8 | 0 | 0 |

## Elementi dei mostri per bioma
| Piani | Bioma | Elementi |
|---|---|---|
| 1–10 | Cripte di Sale | Vuoto, Sacro |
| 11–20 | Bosco Rovesciato | Vento, Vuoto, Erba |
| 21–30 | Lago degli Annegati | Gelo, Tuono, Acqua |
| 31–40 | Caldera Bianca | Gelo, Fuoco |
| 41–50 | Mare Sepolto | Acqua, Tuono, Vento |
| 51–60 | Pietra che Respira | Tuono, Vento |
| 61–70 | Sole Nero | Fuoco, Vuoto |
| 71–80 | Tempo Rotto | Vuoto, Sacro, Tuono |
| 81–90 | Ventre | Fuoco, Vuoto |
| 91–100 | La Bocca | tutti |

## Le Regine del Velluto (piano 69)
Una per elemento, più la loro Regina. Capelli dai colori accesissimi e metallizzati.

| Regina | Elemento | Capelli |
|---|---|---|
| Scarlatta | Fuoco | rosso metallico |
| Zaffira | Gelo | azzurro chiaro |
| Marina | Acqua | blu |
| Folgore | Tuono | bionda, oro |
| Brezza | Vento | argento |
| Smeralda | Erba | verde smeraldo |
| Aurora | Sacro | bianchi, ma è giovane |
| Notturna | Vuoto | viola |
| **Morrigan, la Regina** | tutti | neri |

## Oggetti nuovi
- **Pietre**: Pietra d'Acqua e Pietra d'Erba.
- **Gemme da armatura**: Perla di Fonte (resiste all'Acqua) e Linfa di Quercia (resiste all'Erba).
- **Gemme aggiornate**: l'Acquamarina ora dà Acqua e lo Smeraldo dà anche Erba.
- **Lama dello Stagno**: a ogni Re dello Stagno pescato ora cresce in Acqua.
