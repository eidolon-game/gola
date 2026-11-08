@echo off
REM ============================================================
REM  LA GOLA - un giro del ciclo di prova:
REM   1) compila   2) aggiorna i comandi (frecce + controller)   3) collaudo automatico nel gioco
REM  Esiti: D:\LaGola\Saved\ciclo_stato.txt, ciclo_compila.log, collaudo.txt
REM ============================================================
setlocal
set UE=D:\Epic Games\UE_5.8
set PROJ=D:\LaGola\LaGola.uproject
set S=D:\LaGola\Saved
if not exist "%S%" mkdir "%S%"
REM un editor rimasto appeso (crash del giro prima) tiene bloccata la DLL e il link fallisce: si chiude prima di compilare
taskkill /f /im CrashReportClientEditor.exe >nul 2>&1
taskkill /f /im UnrealEditor.exe >nul 2>&1
taskkill /f /im UnrealEditor-Cmd.exe >nul 2>&1
timeout /t 3 /nobreak >nul
REM i "video" (fotogrammi) del giro precedente vengono cancellati: non devono intasare il disco
if exist "%S%\Video" rmdir /s /q "%S%\Video"
mkdir "%S%\Video"
if not exist "%S%\Foto" mkdir "%S%\Foto"
echo INIZIO %DATE% %TIME% > "%S%\ciclo_stato.txt"
echo [1/4] Compilo...
call "%UE%\Engine\Build\BatchFiles\Build.bat" LaGolaEditor Win64 Development -Project="%PROJ%" -WaitMutex -NoHotReload -NoUBA > "%S%\ciclo_compila.log" 2>&1
if errorlevel 1 (
  echo COMPILA_FALLITA %DATE% %TIME% >> "%S%\ciclo_stato.txt"
  findstr /i /c:"error" "%S%\ciclo_compila.log" >> "%S%\ciclo_stato.txt"
  exit /b 1
)
echo COMPILA_OK %DATE% %TIME% >> "%S%\ciclo_stato.txt"
echo [1b] Importo modelli e animazioni cambiati (solo se Content_Raw\anim_da_importare.txt non e vuoto)...
set MOD=0
for %%A in ("D:\LaGola\Content_Raw\modelli_da_importare.txt") do if %%~zA GTR 0 set MOD=1
if "%MOD%"=="1" (
  "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_mesh_import.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_import.log" 2>&1
  type nul > "D:\LaGola\Content_Raw\modelli_da_importare.txt"
  echo MODELLI_IMPORTATI %DATE% %TIME% >> "%S%\ciclo_stato.txt"
)
set IMP=0
for %%A in ("D:\LaGola\Content_Raw\anim_da_importare.txt") do if %%~zA GTR 0 set IMP=1
if "%IMP%"=="1" (
  "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_anim_import.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_anim.log" 2>&1
  findstr /L /c:"[ANIMIMP]" "%S%\ciclo_anim.log" >> "%S%\ciclo_stato.txt"
)
echo [2/4] Comandi...
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_input_pad.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_comandi.log" 2>&1
findstr /c:"PADFIX" "%S%\ciclo_comandi.log" >> "%S%\ciclo_stato.txt"
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_mat_flags.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_mat.log" 2>&1
findstr /c:"MATFLAG" "%S%\ciclo_mat.log" >> "%S%\ciclo_stato.txt"
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_skin_mat.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_skin.log" 2>&1
findstr /c:"SKINMAT" "%S%\ciclo_skin.log" >> "%S%\ciclo_stato.txt"
REM case del borgo e natura (kit Quaternius) da Content_Raw\Borgo, solo se Content_Raw\borgo_da_importare.txt non e vuoto
set BOR=0
for %%A in ("D:\LaGola\Content_Raw\borgo_da_importare.txt") do if %%~zA GTR 0 set BOR=1
if "%BOR%"=="1" "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_borgo_import.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_borgo.log" 2>&1
REM texture vere (terreno, pietra, legno; e quelle dei kit riagganciate ai modelli), solo se Content_Raw\tex_da_importare.txt non e vuoto
set TEX=0
for %%A in ("D:\LaGola\Content_Raw\tex_da_importare.txt") do if %%~zA GTR 0 set TEX=1
if "%TEX%"=="1" "%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_tex_import.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_tex.log" 2>&1
if "%TEX%"=="1" findstr /c:"[TEXIMP]" "%S%\ciclo_tex.log" >> "%S%\ciclo_stato.txt"
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_pp_soglia.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_pp.log" 2>&1
findstr /c:"PPSOGLIA" "%S%\ciclo_pp.log" >> "%S%\ciclo_stato.txt"
"%UE%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJ%" -run=pythonscript -script="D:/LaGola/Content/Python/gola_voice_import.py" -nullrhi -unattended -nosplash -nopause -stdout > "%S%\ciclo_voci.log" 2>&1
findstr /c:"VOCI" "%S%\ciclo_voci.log" >> "%S%\ciclo_stato.txt"
echo [3/4] Collaudo automatico...
if exist "%S%\collaudo.txt" del "%S%\collaudo.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 1800 -Args2 "D:\LaGola\LaGola.uproject /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -collaudo -video -nosplash -d3d11 -log=collaudo_run.log"
echo COLLAUDO_FINITO %DATE% %TIME% >> "%S%\ciclo_stato.txt"
if exist "%S%\collaudo.txt" type "%S%\collaudo.txt" >> "%S%\ciclo_stato.txt"
set FOTO=0
if exist "%S%\foto_stanotte.txt" for %%A in ("%S%\foto_stanotte.txt") do if %%~zA GTR 0 set FOTO=1
if "%FOTO%"=="1" goto foto
if exist "%S%\salta_foto.txt" goto partita
:foto
echo [4/4] Foto automatiche...
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 900 -Args2 "D:\LaGola\LaGola.uproject /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -foto -nosplash -d3d11 -log=foto_run.log"
echo FOTO_FINITE %DATE% %TIME% >> "%S%\ciclo_stato.txt"
if "%FOTO%"=="1" type nul > "%S%\foto_stanotte.txt"
findstr /c:"[FOTO]" /c:"fuori scala" "%S%\Logs\foto_run.log" >> "%S%\ciclo_stato.txt"
findstr /c:"[FOTO]" /c:"fuori scala" "%S%\Logs\foto_run.log" >> NUL
:partita
echo [5/5] Partita automatica (3 minuti)...
if exist "%S%\partita.txt" del "%S%\partita.txt"
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 900 -Args2 "D:\LaGola\LaGola.uproject /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -partita -nosplash -d3d11 -log=partita_run.log"
if exist "%S%\partita.txt" type "%S%\partita.txt" >> "%S%\ciclo_stato.txt"
echo FINE %DATE% %TIME% >> "%S%\ciclo_stato.txt"
