@echo off
REM LA GOLA - QUALITA PIENA (Lumen) - avvia il gioco a schermo intero e registra un fotogramma ogni 2 s in Saved\Registrazioni (per trovare i difetti)
REM Fotogrammi bloccati a 60 con la sincronia verticale: il portatile consuma meno di quanto da il caricatore
REM (senza limite la scheda video andava al massimo e Windows segnava la spina che si stacca e si riattacca)
REM -unattended: niente finestre di dialogo nascoste (12 nov: "Attendere ZenServer?" bloccava l avvio dietro le altre finestre)
REM Niente -nosplash: durante i 2-3 minuti di avvio dall'editor si vede la schermata di caricamento invece del nulla
echo La Gola si sta avviando: tra poco compare la schermata di caricamento (2-3 minuti la prima volta)...
start "" /high "D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\LaGola\LaGola.uproject" /Game/LaGola/Maps/Gola -game -fullscreen -registra -unattended -dx12 -ExecCmds="gola.FpsMax 60,gola.Risoluzione 85,t.MaxFPS 60,r.VSync 1,sg.ShadowQuality 2,sg.EffectsQuality 2,sg.GlobalIlluminationQuality 1,sg.ReflectionQuality 1,r.Lumen.Reflections.Allow 0"
