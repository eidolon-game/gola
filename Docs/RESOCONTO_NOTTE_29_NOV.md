# Notte 29 nov — combattimento

## Da provare
- **Pad come Revengeance** (DS4 con DualSenseX):
  - Quadrato: colpo leggero. Triangolo: colpo forte (tienilo per caricare).
  - X: schivata. Cerchio: parla / usa.
  - R1 tenuto: corsa. L1: mossa speciale.
  - L1 + Quadrato / Triangolo: doni. L1 + Cerchio: rampino.
  - R2: aggancia il nemico. L2: magia / scudo.
  - Frecce: oggetti e bevande. Options: pausa. Share: abilità.
  - La tabella completa è in gioco con F1.
- **Parata**: Quadrato verso il nemico quando ti colpisce.
- **Capriola**: ora è sempre lunga uguale (prima con pochi fps faceva pochi centimetri: era la "capriola di un millisecondo").

## Cosa ho visto giocando
- Arena di Annis e Gashadokuro: si combatte nelle stanze fisse.
- Gashadokuro ora si vede intero (camera da duello più lontana coi padroni grandi).
- Annis compariva di spalle nella cinematica: corretto.
- Capriola cortissima con pochi fps: corretto.
- Leshy e Chimera: la camera della presentazione era troppo vicina ai padroni grandi: ora si allontana in base all altezza.
- Segnali rossi di pericolo a terra troppo accesi: attenuati.
- Le scritte del rampino dicevano ancora "Y": ora "L1+Cerchio".
- Bukavac: partiva con una carica gia durante la cinematica, poi aspettava 3-5 s tra una mossa e l altra. Ora niente mosse durante la presentazione e i padroni incalzano: una mossa ogni 2-3,5 s.
- Nuckelavee: si combatte bene; il modello e ancora provvisorio (cavallo rosa senza texture).

## Collaudo
- 129 prove ok su 135.
- Le 6 che non passano sono soprattutto legate ai tempi della prova automatica (tasti premuti a pochi decimi di distanza), non al gioco.

## Scatti: cosa ho trovato
- Gli scatti lunghi in città (1-4,6 s) vengono da pezzi mai preparati prima: modelli dei personaggi, texture, animazioni. Il gioco parte dall'editor, che li prepara la prima volta che servono.
- Ogni partita ne prepara di nuovi, perciò gli scatti non sparivano mai del tutto.
- Rimedio 1: la preparazione in sottofondo dei pezzi del piano successivo non carica piu i modelli dei personaggi mentre giri in citta (ognuno bloccava il gioco 1-4,6 s): si caricano con la schermata del piano.
- Rimedio 2: `Tools/scalda_ddc.sh` prepara in anticipo texture e modelli (6011 pezzi, 15 minuti, una volta sola).
- Misura in citta, 7 minuti di camminata: scatti oltre 1 s da 9-12 a 2, il peggiore da 4,7 a 1,5 s. Circa 38 fps.
- Il "blocco di 30 secondi" era l'avvio del gioco (primo fotogramma), non il passaggio tra città e piano.

## Ancora aperto
- Restano 2 scatti di 1-1,5 s in 7 minuti (cittadini nuovi caricati sul momento).
