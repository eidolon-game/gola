param([switch]$SoloCollaudo)
$UE = "D:\Epic Games\UE_5.8"; $PROJ = "D:\LaGola\LaGola.uproject"; $S = "D:\LaGola\Saved"
$st = "$S\cc_giro.txt"
"INIZIO $(Get-Date)" | Out-File $st -Encoding utf8
Get-Process CrashReportClientEditor, UnrealEditor, UnrealEditor-Cmd -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
if (-not $SoloCollaudo) {
  & "$UE\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" $PROJ -run=pythonscript -script="D:/LaGola/Content/Python/gola_mat_flags.py" -nullrhi -unattended -nosplash -nopause -stdout *> "$S\cc_mat.log"
  Select-String -Path "$S\cc_mat.log" -Pattern "MATFLAG" | Where-Object { $_.Line -notmatch 'LogInit' } | ForEach-Object { $_.Line } | Out-File $st -Append -Encoding utf8
}
if (Test-Path "$S\collaudo.txt") { Remove-Item "$S\collaudo.txt" }
"COLLAUDO $(Get-Date)" | Out-File $st -Append -Encoding utf8
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 1800 -Args2 "$PROJ /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -collaudo -unattended -nosplash -d3d11 -log=collaudo_run.log"
"COLLAUDO_FINITO $(Get-Date)" | Out-File $st -Append -Encoding utf8
if (Test-Path "$S\collaudo.txt") { Get-Content "$S\collaudo.txt" | Out-File $st -Append -Encoding utf8 }
Get-Process CrashReportClientEditor -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
if (-not $SoloCollaudo) {
  "FOTO $(Get-Date)" | Out-File $st -Append -Encoding utf8
  powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 900 -Args2 "$PROJ /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -foto -unattended -nosplash -d3d11 -log=foto_run.log"
  Get-Process CrashReportClientEditor -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
  if (Test-Path "$S\partita.txt") { Remove-Item "$S\partita.txt" }
  "PARTITA $(Get-Date)" | Out-File $st -Append -Encoding utf8
  powershell -NoProfile -ExecutionPolicy Bypass -File "D:\LaGola\Tools\esegui.ps1" -Timeout 900 -Args2 "$PROJ /Game/LaGola/Maps/Gola -game -windowed -ResX=1280 -ResY=720 -partita -unattended -nosplash -d3d11 -log=partita_run.log"
  if (Test-Path "$S\partita.txt") { Get-Content "$S\partita.txt" | Out-File $st -Append -Encoding utf8 } else { "PARTITA: nessun resoconto (crash?)" | Out-File $st -Append -Encoding utf8 }
  Get-Process CrashReportClientEditor -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
}
"FINE $(Get-Date)" | Out-File $st -Append -Encoding utf8
