@echo off
set S=D:\LaGola\Saved
if exist "%S%\kill_uba.txt" (del "%S%\kill_uba.txt" & taskkill /f /im UbaHost.exe & taskkill /f /im UbaCli.exe) > "%S%\kill_uba.log" 2>&1
REM --------------------------------------------------------------------------
if not exist "%S%\avvia_ciclo.txt" exit /b 0
if exist "%S%\ciclo_in_corso.txt" exit /b 0
for /f %%h in ('powershell -NoProfile -Command "(Get-Date).Hour"') do set HH=%%h
set OK=0
if %HH% LSS 8 set OK=1
if exist "%S%\pc_libero.txt" set OK=1
if "%OK%"=="0" exit /b 0
del "%S%\avvia_ciclo.txt"
echo %DATE% %TIME% > "%S%\ciclo_in_corso.txt"
call "D:\LaGola\Tools\ciclo.bat"
del "%S%\ciclo_in_corso.txt"
echo GUARDIANO_FINE %DATE% %TIME% >> "%S%\ciclo_stato.txt"
