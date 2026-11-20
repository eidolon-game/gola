@echo off
REM LA GOLA - PROVA DEL CORPO METAHUMAN (20 nov): corpo e volto veri, animazioni Mixamo riadattate. Ancora senza pelle e senza vestiti (materiali di anteprima azzurrini).
REM Avvio fluido come GIOCA.bat
REM Niente registrazione dei fotogrammi (-registra scattava una foto ogni 2 s: piccoli scatti continui), limite 90 fps senza sincronia verticale,
REM illuminazione globale spenta, ombre medie, risoluzione interna 70%. La qualita piena resta in GIOCA_BELLO.bat.
REM -unattended: niente finestre di dialogo nascoste. Per registrare una partita: GIOCA_BELLO.bat (ha ancora -registra).
echo La Gola si sta avviando: tra poco compare la schermata di caricamento (2-3 minuti la prima volta)...
start "" /high "D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\LaGola\LaGola.uproject" /Game/LaGola/Maps/Gola -game -fullscreen -unattended -dx12 -corpomh -ExecCmds="gola.FpsMax 90,gola.Risoluzione 70,t.MaxFPS 90,r.VSync 0,sg.ShadowQuality 1,sg.EffectsQuality 2,sg.ViewDistanceQuality 1,sg.FoliageQuality 1,sg.GlobalIlluminationQuality 0,sg.ReflectionQuality 1,r.Lumen.Reflections.Allow 0"
