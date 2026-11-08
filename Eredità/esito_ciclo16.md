# Esito del ciclo 16 (8 nov 2026, 00:06–01:08)

- **Compilazione**: riuscita alle 00:06 (quasi 2 ore: RAM piena e UBA bloccato, poi ripartita senza UBA).
- **Collaudo**: 100 prove superate, **0 fallite**, ma il collaudo è andato di nuovo in timeout (1800 s): dopo la prova "Setta: base, covo, evocazione di Rahu" la prova successiva (Taglia sul padrone, case 77 in GolaTest.cpp) non è mai finita, quindi le prove 90–93 (materiali, armi nuove e mani, mossa speciale, modalità) non sono state eseguite.
  - Correzione già scritta in GolaTest.cpp: la prova 77 ora si chiude se i padroni non sono pronti, e c'è un **sorvegliante**: una prova che dura oltre 240 s viene segnata KO e saltata.
- **Foto controllate** (Saved\Foto), correzioni del ciclo 16:
  - terra fuori dalla piazza con texture: OK
  - pedana del creatore senza scacchiera e senza macchia bianca: OK
  - macchia luminosa sul petto in città: sparita, OK
  - barre mossa/modalità sopra il suggerimento: OK
  - equipaggiamento: 7 righe visibili OK; ritratto ora mostra testa e busto (colori piatti, migliorabile)
  - piani della Gola più luminosi: OK; Velluto non più bruciato: OK
  - cappello negli interni: più piccolo ma ancora in basso al centro
  - mappa città: nord in alto OK, etichette senza sovrapposizioni OK, **ma la foto dall'alto è ancora vuota** (si vede solo il colore del terreno). Correzione scritta in GolaHUD.cpp: cattura in prospettiva da 200 m invece che ortografica, colori finali invece del solo colore base.
- **NON applicate sul PC**: all'1:10 Claude Code stava già compilando (Saved\cc_compila.log), quindi per non sovrascrivere il suo lavoro le due correzioni sono qui come patch: `patch_mappa_hud.patch` (GolaHUD.cpp, cattura della mappa) e `patch_sorvegliante_test.patch` (GolaTest.cpp, prova 77 e sorvegliante 240 s). Applicale a mano (sono poche righe) e ricompila. Nessun ciclo lanciato.
