@echo off
REM Doppio clic UNA volta: registra il guardiano di La Gola (gira nascosto ogni 2 minuti, nessuna finestra di giorno).
schtasks /create /tn "LaGola_Guardiano" /tr "wscript.exe D:\LaGola\Tools\guardiano.vbs" /sc minute /mo 2 /f
if errorlevel 1 (echo Qualcosa non va: manda uno screenshot a Claude.) else (echo Fatto. Il guardiano e' attivo: i cicli di prova partono solo dopo mezzanotte o con PC_LIBERO.)
pause
