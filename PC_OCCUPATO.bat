@echo off
REM Doppio clic quando torni a usare il PC: da ora i cicli di prova aspettano mezzanotte.
if exist "D:\LaGola\Saved\pc_libero.txt" del "D:\LaGola\Saved\pc_libero.txt"
echo PC segnato come OCCUPATO: i cicli di prova partono solo tra mezzanotte e le 8.
pause
