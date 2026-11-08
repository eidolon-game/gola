@echo off
rem Chiude Firefox, Chrome ed Edge (tutte le finestre). Non tocca l app di Claude.
taskkill /IM firefox.exe /F /T >/dev/null 2>nul
taskkill /IM chrome.exe /F /T >/dev/null 2>nul
taskkill /IM msedge.exe /F /T >/dev/null 2>nul
echo Browser chiusi.
timeout /t 2 >nul
