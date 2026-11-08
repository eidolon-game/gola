@echo off
REM LA GOLA - disattiva Smart App Control (bloccava le DLL compilate da noi, errore 0xc0e90002)
REM Di solito non si puo riattivare senza reinstallare Windows. Defender resta attivo.
net session >nul 2>&1
if %errorlevel% neq 0 (
  echo Chiedo i permessi di amministratore: rispondi SI alla finestra di Windows.
  powershell -NoProfile -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
  exit /b
)
echo.
echo  Questo script DISATTIVA Smart App Control.
echo  Di solito non si puo riattivare senza reinstallare Windows. Defender resta attivo.
echo.
choice /C SN /M "Confermi la disattivazione (S = si, N = no)"
if errorlevel 2 ( echo Annullato. & pause & exit /b )
reg add "HKLM\SYSTEM\CurrentControlSet\Control\CI\Policy" /v VerifiedAndReputablePolicyState /t REG_DWORD /d 0 /f
if %errorlevel% neq 0 ( echo ERRORE: non sono riuscito a cambiare l'impostazione. & pause & exit /b 1 )
echo.
echo  Fatto. Smart App Control sara disattivato dopo il riavvio.
choice /C SN /M "Riavvio adesso il PC (S = si, N = lo faccio dopo)"
if errorlevel 2 ( echo Ricordati di riavviare prima di usare La Gola. & pause & exit /b )
shutdown /r /t 5
