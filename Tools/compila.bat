@echo off
REM ============================================================
REM  LA GOLA - compila il modulo C++ (Development Editor, Win64)
REM  Doppio clic. Il log finisce in D:\LaGola\Saved\compila.log
REM  Se ci sono errori: mandami il file compila.log (o incollalo).
REM ============================================================
setlocal
set UE=D:\Epic Games\UE_5.8
set PROJ=D:\LaGola\LaGola.uproject
set LOG=D:\LaGola\Saved\compila.log
if not exist "D:\LaGola\Saved" mkdir "D:\LaGola\Saved"
echo Compilo LaGolaEditor ... (puo' volerci qualche minuto)
call "%UE%\Engine\Build\BatchFiles\Build.bat" LaGolaEditor Win64 Development -Project="%PROJ%" -WaitMutex -NoHotReload > "%LOG%" 2>&1
set RC=%ERRORLEVEL%
echo.
if %RC%==0 (
  echo [OK] Compilato senza errori. Ora apri LaGola.uproject.
) else (
  echo [ERRORI] Codice %RC%. Righe con "error":
  findstr /i /c:"error" "%LOG%"
)
echo.
echo Log completo: %LOG%
pause
