# Prove locali dell’unione

Usare la copia con la mappa Content/LaGola/Maps/Gola.umap e i modelli in Content/Eidolon/Modelli. Gli asset locali non vengono distribuiti con questi script. Il motore atteso è D:\UE_5.9. I comandi vanno eseguiti dalla radice della copia unificata.

- Compilare con `Tools\compila.bat`. Ogni tentativo ha un log separato in Saved. Il controllo finale distingue un modulo nuovo da uno già aggiornato.
- Avviare la partita con `GIOCA.bat`. Le altre varianti GIOCA usano lo stesso progetto.
- Per esaminare le radici del Bosco usare `powershell -NoProfile -ExecutionPolicy Bypass -File Tools\prova_leggera.ps1 -FotoModello 15 -RHI "-dx12"`. Per i sostegni della miniera sostituire 15 con 1.
- Per il collaudo usare `powershell -NoProfile -ExecutionPolicy Bypass -File Tools\prova_leggera.ps1 -Modo "-collaudo" -Timeout 1800 -Log collaudo59.log -Extra "-RenderOffscreen -novideo"`. Leggere Saved/collaudo.txt per il risultato delle singole prove.

La modalità FotoModello lavora fuori schermo. Conserva gli scatti precedenti in Saved/Foto/storico e controlla i tre nuovi zona_1.png, zona_2.png e zona_3.png, la fine del giro e la presenza del modello sotto almeno un raggio della camera. Una vista senza luci serve per controllare le forme e i materiali. Per giudicare l’illuminazione in partita occorre una prova normale.

Gli script storici del guardiano e dei vecchi cicli restano separati. Non usarli per l’unione.

## Preparazione e prima discesa

A editor chiuso, eseguire `Tools\comandi.bat` per ricreare gli asset di input mancanti su una copia nuova e il materiale base. Il comando verifica 21 azioni e 41 mappature, senza sostituire un contesto di input già presente. Controllare le righe `UNIONE_INPUT_OK` e `UNIONE_BASE_OK` in Saved/Logs/base_unione.log.

La Gola ricombina le sezioni del bioma a ogni ingresso, anche ai piani 1–21. Le piante fisse di Eidolon rimangono disponibili a scopo di confronto con `gola.PianiAutore 1`. Riportare il valore a 0 per il gioco normale. Le tane, gli avamposti e i luoghi fissi conservano la propria struttura.

Per verificare la ricombinazione dopo la compilazione, eseguire `powershell -NoProfile -ExecutionPolicy Bypass -File Tools\prova_ricombinazione.ps1 -Piano 1`. La prova avvia due partite fuori schermo, confronta nomi e posizioni delle sezioni e verifica che la griglia calpestabile colleghi ingresso e uscita. I risultati restano in Saved/Logs/ingresso_*. Il controllo sulla griglia non rileva tutti gli ostacoli fisici e il bot entra direttamente nel piano. La visita a casa dopo la Gilda va verificata in una partita normale.
