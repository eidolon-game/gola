# LA GOLA — Documento di design (v0.1, 2 nov 2026)

Nota (8 nov): alcune parti sono superate dai documenti successivi — le classi sono state tolte (il personaggio diventa quello che usa), le abilità sono ora alla Cyberpunk (la-gola-abilita-personali.md), il fondo della Gola è il finale con Abel (la-gola-finale.md), gli "Svuotati" si chiamano **Erranti**. Lore e meccaniche base restano valide.

Titolo: **La Gola** (il dungeon verticale al centro del mondo).
Genere: action-RPG fantasy cupo, dungeon a piani stile isekai, armi che evolvono, scelte morali ambigue.

## 1. Storia

### Il mondo: Varnhal
Un continente diviso in sei popoli. Al centro c'è **la Gola**, un pozzo senza fondo nato mille anni fa, quando gli dei sono scesi sotto terra e non sono più risaliti. Ogni popolo racconta una versione diversa del perché.

### Il problema: il Grigiore
Da trent'anni gli **umani** si spengono. Prima perdono i colori della pelle e dei sogni, poi la voce, poi si fermano come statue di cenere. Lo chiamano **il Grigiore**. Colpisce solo gli umani. Le altre razze reagiscono in modi diversi: alcune provano pietà, altre aspettano. Molti elfi e molti orchi lo considerano **una giustizia**.

### Il Cuore del Patto
Le cronache umane dicono che in fondo alla Gola c'è **il Cuore del Patto**: il meccanismo con cui gli dei legarono la vita di ogni popolo al mondo. Chi lo raggiunge può **riscrivere il Patto**.

### La verità (rivelata a pezzi)
- Mille anni fa gli umani non erano nel Patto: erano gli unici mortali senza un "posto" nel mondo.
- I primi re umani scesero nella Gola e **rubarono un frammento della vita delle altre razze**. Da allora fate, elfi e nani vivono molto meno; i demoni furono cacciati sotto terra.
- Il Grigiore non è una malattia: è **il mondo che si riprende ciò che è stato rubato**.
- Ma il furto fu anche ciò che fermò la guerra degli dei e salvò tutti i popoli dall'estinzione.

### Il protagonista
Un **Portatore**. **Non è immune**: il Grigiore lo divora come tutti, ma lui continua a camminare mentre si spegne, e **vivere lo lacera**. Più va avanti, peggio sta, e più diventa forte (ha nel sangue un frammento del Cuore). Mandato nella Gola dal Concilio umano.

### Lacerazione e Doni del Grigiore
Il **Grigiore del Portatore** (0–100%) **non scende mai**: +5% a ogni morte, +1% per ogni Erba amara, +1% ogni 10 minuti nella Gola, + un po' per ogni uso dei Doni. Riduce la vita massima (fino a −50%). Sblocca i **Doni**: 15% Pelle di Cenere (−10% danni); 30% Passo Grigio (Shift, scatto di 5 m); 50% Mano di Cenere (F, esplosione che stordisce); 70% Occhi del Fondo (riconosci le allucinazioni del Vuoto); 90% Ultima Forma (G, 10 s avatar di cenere, danni ×2).

### Il Vuoto
Sale con profondità e tempo; scende solo al fuoco del bivacco (e un po' con le erbe). 25 Sussurri; 50 Crepe (vita −20%, allucinazioni); 75 Erosione (perdi vita, +25% danni); 100 Consumato (crolli e ti risvegli al bivacco).

### Gli Erranti (prima "Svuotati")
Umani scesi troppo: più scendi, meno sono umani. Piani 1–10 Esploratore Smarrito, Soldato di Aurenne ("Mia figlia mi aspetta su. Come si chiamava?"); 11–20 Pellegrino Senza Volto; 21–30 Coro degli Annegati.

### Temi
Discriminazione (ogni pregiudizio è in parte fondato su un torto reale), responsabilità ereditata, potere.

## 2. Popoli e stati
| Popolo | Stato | Com'è | Pregiudizio |
|---|---|---|---|
| Umani | Impero di Aurenne | Militare, religioso, disperato. Usa orchi nelle miniere. | "Gli orchi sono bestie, le fate sono risorse." |
| Elfi | Corone di Sylvareth | Antichi, colti, nelle foreste. Ricordano il furto. | "Gli umani sono ladri dalla vita breve." |
| Orchi | Clan del Ghar | Liberi nelle steppe, schiavi nell'Impero. | "Gli elfi ci guardano dall'alto mentre moriamo." |
| Fate | Corte Velata | Cacciate per la loro polvere (medicine e polvere da sparo runica). Non giocabili. | "Tutti i grandi popoli sono predatori." |
| Nani | Rocche di Vorrmund | Fabbri e mercanti neutrali. Alti mai; romance solo tra nani. | "Ogni guerra è un buon contratto." |
| Demoni | Principato Cinereo | Esiliati dal Patto, affamati, non malvagi per natura. | Odiano tutti tranne gli orchi. |

Alleati: Impero↔Vorrmund, Elfi↔Fate, Orchi↔Demoni (in segreto). Odi: Impero↔Orchi, Elfi↔Umani, Fate↔Impero, Nani↔Demoni.
**Armi da fuoco**: invenzione nuova e scandalosa di Vorrmund — la polvere di fata compressa in pietre runiche esplode; ogni proiettile ha "un po' di fata" dentro.

## 3. Il dungeon
- Blocchi da 10 piani con bioma; miniboss ai piani 5, 15, 25…; boss ai 10, 20, 30…; piani rigenerati a ogni visita; Pietra del ritorno ogni 5 piani.
- **Spawn**: `peso(piano) = pesoBase × (1 + crescita × (piano − pianoMinimo))`; statistiche `molt(piano) = 1 + 0,12 × (p−1) + 0,004 × (p−1)²`; élite ×2,2 vita, ×1,4 danno.
- Blocchi 1–30: Cripte del Sale (Annis Faccia Blu, Gashadokuro → Re delle Ossa Cave), Bosco Rovesciato (Leshy Antico, Chimera → dai Tre Cuori), Lago delle Campane (Bukavac Urlante, Nuckelavee → Scorticato).
- **Boss che vagano**: Inquietudine nascosta (sale col tempo nel blocco, +6 per mostro ucciso, +15 per élite); ogni 20 s dado: se supera la soglia parte, 60% verso il piano con più sangue; ~8 s per piano; avvisi vaghi; gira 90–150 s divorando mostri, poi torna; 50% di seguirti se scappi.
- **Evoluzione esistenziale**: Punti Evoluzione (+5 per mostro divorato, +25 se ti uccide, +15 se sopravvive sotto il 30%, +1 ogni 30 s al massimo dell'Inquietudine); a 60 evolve una volta (nome nuovo, ×1,8 vita, ×1,5 danno, attacchi nuovi). "Qualcosa nell'abisso è cambiato."

## 4. Combattimento (base)
- **Parry identico a Metal Gear Rising**: direzione verso il nemico + attacco al momento giusto, anche a metà combo; finestra ~0,30 s; perfetto ≤0,10 s con stordimento e contrattacco automatico; proiettili rimandati; attacchi **rossi** imparabili.
- **Scudo**: blocca davanti (120°), 85% di riduzione, il resto costa stamina; stamina a zero = guardia rotta 1,2 s; guardia perfetta entro 0,15 s.
- **Rotolata**: 0,45 s, invulnerabile 0,3 s, 25 stamina.

## 5. Armi che evolvono
Livello, ABS, WHP, attributi; forgia con i materiali; evoluzione a rami irreversibile. Esempio: Spada Corta → Lama di Brace (Fuoco 8) → Lama dell'Alba; → Filo d'Inverno (Gelo 8) → Zanna del Lago; → Mannaia del Cacciatore (Bestia 10) → Divoratrice. (Sistema completo in la-gola-armi-polveri-pesca.md.)

## 6. NPC iniziali
**Brannoc**, nano fabbro di Vorrmund, odia i demoni. **Sela**, elfa esiliata, conosce la storia del furto, disprezza gli umani ma ha bisogno del Portatore.
