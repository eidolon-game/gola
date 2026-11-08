@echo off
REM LA GOLA - avvia il gioco a schermo intero e registra un fotogramma ogni 2 s in Saved\Registrazioni (per trovare i difetti)
REM Fotogrammi bloccati a 60 con la sincronia verticale: il portatile consuma meno di quanto da il caricatore
REM (senza limite la scheda video andava al massimo e Windows segnava la spina che si stacca e si riattacca)
start "" /high "D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\LaGola\LaGola.uproject" /Game/LaGola/Maps/Gola -game -fullscreen -registra -nosplash -d3d11 -ExecCmds="t.MaxFPS 60,r.VSync 1,sg.ShadowQuality 2,sg.EffectsQuality 2"
