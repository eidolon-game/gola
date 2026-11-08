# La Gola — armi, mossa speciale e modalità (7 novembre)

Stato: **prima versione scritta nel codice** (GolaModi.cpp + modifiche a personaggio, armi, HUD, IA), da compilare e provare. Le modalità rare non sono ancora nel codice.

## Armi e mani (deciso da Brendon)
- Una mano: pistola, lama lunga, spada corta, spada, mazza → l'altra mano può tenere magia, o lo scudo (spada, spada corta, lama lunga, mazza).
- Due mani (escludono scudo e magia, "non puoi usare la magia senza le mani"): spadone, ascia, lancia, arco, balestra, bastone, pistola pesante, doppie pistole, doppie lame.
- Magia in entrambe le mani: nessuna arma, R2 lancia la magia, L2 la magia forte (esplosione attorno a te).
- Magia nell'altra mano (con arma a una mano): L2 lancia la magia.
- Nel menu ARMI: **Z / ◻** cambia l'altra mano (libera, scudo, magia, magia a due mani), **C / L2** cambia l'elemento della magia (Sacro e Vuoto seguono il karma), **N / R2** sceglie la modalità pronta.
- Armi nuove nei negozi: Pistola del Ponte → Pistola Runica (6 colpi), Archibugio del Bastione → Bocca di Drago (pistola pesante, 2 colpi, ricarica lunga), Gemelle del Vicolo → Gemelle del Tuono (doppie pistole, 12 colpi), Lama Lunga del Pellegrino → del Vespro, Spada Corta del Guardiano → del Bastione, Lame Gemelle → Lame della Danza.
- La mazza non porta più lo scudo da sola: lo scudo si sceglie nell'altra mano.

## Mossa speciale — L1+R1 insieme (tastiera X)
Una sola mossa, cambia con l'arma in mano: spadone/ascia/mazza Spaccaterra, doppie lame/pugnali Raffica di tagli, doppie pistole Pioggia di piombo, pistola/pistola pesante Colpo perforante, arco/balestra Freccia che trapassa, con scudo Carica di scudo, lancia/lama lunga Affondo lungo, magia o bastone Cataclisma dell'elemento, altre spade Fendente del Discensore. Barra arancione in basso a sinistra: si carica colpendo e venendo colpiti, lampeggia quando è pronta. L1 e R1 premuti da soli restano i Doni.

## Modalità — L3+R3 insieme (tastiera T), legate agli alberi delle abilità
Una alla volta, barra viola unica + tempo di ricarica (condiviso tra le modalità dello stesso albero); la barra si svuota durante la modalità e lampeggia di rosso negli ultimi 2 s. Si sbloccano portando l'attributo dell'albero a 9, 15 e 20; a 20 le modalità delle fasce 9 e 15 durano il 50% in più. L3 e R3 premuti da soli restano il Dono 3 e la visuale.

| Albero | Fascia 9 | Fascia 15 | Fascia 20 |
|---|---|---|---|
| Corpo | Berserk | Bestia | Rabbia del Sangue |
| Riflessi | Furtiva | Attimo Eterno (bullet time tipo Sandevistan) | Marchio del Cacciatore |
| Lama | Danza delle lame | Specchio | Volo |
| Volontà | Vuoto | Necromanzia | Patto / Tradimento |
| Baluardo | Fortezza | Corazza Viva | Ultimo Respiro |

Effetti nella prima versione: Berserk ×1,8 danni, 30% di dolore in meno, non ti fermi, perdi vita e non pari; Bestia ×1,25, colpi che curano, corsa e doppio salto; Rabbia del Sangue fino a ×2,5 con poca vita; Furtiva i nemici non ti vedono oltre 1,4 m, il primo colpo fa ×2,5 e ti scopre; Attimo Eterno mondo a un quinto, poi sete e fiatone; Marchio colpisce fino a 5 nemici vicini; Danza ×1,2 e consuma stamina; Specchio rimandi l'80% dei colpi e ne subisci il 30%, ma fai meno danni; Volo tre salti alti; Vuoto magia gratis e doppia, sale la disperazione; Necromanzia chi uccidi esplode in uno spirito che colpisce fino a 3 nemici vicini, 3 di vita per ogni servo; Fortezza cura, respinge, prendi il 55% dei danni, ti muovi lento; Corazza Viva prendi il 45% dei danni, non ti fermi, ti consuma la vita; Ultimo Respiro un colpo mortale ti lascia a metà vita.

Rare (boss, missioni, oggetti): Tempesta, Santa, Sangue Rubato, Eco. Nel codice (GolaModi.cpp) si sbloccano così: Tempesta col flag velluto_vinto, Santa con Onore ≥ 60, Sangue Rubato con 3 boss uccisi, Eco col piano 50 raggiunto. (Occhi del Demone scartata da Brendon: inutile, la minimappa mostra già tutto.)

### Patto e Tradimento (regole di Brendon)
- Non puoi fare danni opposti al tuo karma con il Patto; il Tradimento esiste apposta per questo.
- **Patto**: danni enormi (×1,7) del tuo elemento. Sacro e Vuoto seguono il karma (buono → Sacro, cattivo → Vuoto). Prezzo: mentre è attivo sei **più vulnerabile all'elemento opposto** (Sacro ↔ Vuoto; per gli altri, i due elementi che lo battono nella tabella delle debolezze). Non diventi vulnerabile al tuo stesso elemento.
- **Tradimento**: effetto opposto — colpisci con l'elemento contrario al tuo karma (buono → Vuoto, cattivo → Sacro), danni enormi. Prezzo: diventi vulnerabile all'elemento che hai tradito (se tradisci il Sacro col Vuoto, il Sacro ti ferisce di più).
- **La natura (karma) non cambia** usando Patto o Tradimento.

Tempi: Attimo Eterno 4 s / ricarica 60 s; Berserk e Corazza 12 s / 90 s; Furtiva 15 s / 60 s; Bestia, Danza, Marchio, Specchio, Volo 10–12 s / 75 s; Vuoto, Necromanzia, Patto, Tradimento, Fortezza, Ultimo Respiro 10 s / 90 s. Da regolare dopo le prove.
