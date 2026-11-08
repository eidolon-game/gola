@echo off
REM ===== LA GOLA - avvio diretto in città (salta titolo, introduzione e creatore: per le prove) =====
start "" "D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\LaGola\LaGola.uproject" /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -nosplash -d3d11 -salta
