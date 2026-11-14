# Avvia una prova di La Gola "leggera": priorita bassa, finestra piccola, qualita minima,
# texture limitate; la chiude se la RAM libera scende sotto la soglia.
param([string]$Modo = "-camminata", [int]$Timeout = 900, [double]$SogliaGB = 0.8, [string]$Log = "camminata_run.log", [string]$Qualita = "minima", [string]$RHI = "-d3d11", [string]$Extra = "", [string]$Cmds = "")
if ($Qualita -eq "gioco" -and $RHI -eq "-d3d11") { $RHI = "-dx12"; $Cmds = ",sg.GlobalIlluminationQuality 1,sg.ReflectionQuality 1,r.Lumen.Reflections.Allow 0" + $Cmds }   # (14 nov) la qualita di gioco e quella di GIOCA.bat: DX12 + Lumen Lite
$exe = "D:\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
$a = '"D:\LaGola\LaGola.uproject" /Game/LaGola/Maps/Gola -game -windowed ' + $(if ($Qualita -eq 'gioco') { '-ResX=1600 -ResY=900 ' } else { '-ResX=960 -ResY=540 ' }) + $Modo +
     ' -nosplash -nosound -unattended ' + $RHI + ' ' + $Extra + ' -log=' + $Log + $(if ($Qualita -eq 'gioco') { ' -ExecCmds="scalability 2,r.Streaming.PoolSize 900' + $Cmds + '"' } else { ' -ExecCmds="scalability 0,r.Streaming.PoolSize 300,r.SkeletalMeshLODBias 1,t.MaxFPS 30"' })
$p = Start-Process -FilePath $exe -ArgumentList $a -PassThru
Start-Sleep 3
try { $p.PriorityClass = 'BelowNormal' } catch {}
$t0 = Get-Date; $minimo = 99
while (-not $p.HasExited) {
  Start-Sleep 5
  Get-Process ShaderCompileWorker -ErrorAction SilentlyContinue | ForEach-Object { try { $_.PriorityClass = 'Idle' } catch {} }
  $lib = (Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory / 1MB
  if ($lib -lt $minimo) { $minimo = $lib }
  if ($lib -lt $SogliaGB) { "RAM BASSA ({0:N1} GB): chiuso" -f $lib; Stop-Process -Id $p.Id -Force; break }
  if (((Get-Date) - $t0).TotalSeconds -gt $Timeout) { "TIMEOUT: chiuso"; Stop-Process -Id $p.Id -Force; break }
}
Get-Process ShaderCompileWorker -ErrorAction SilentlyContinue | Stop-Process -Force
"Fine. RAM libera minima durante la prova: {0:N1} GB, durata {1:N0} s" -f $minimo, ((Get-Date) - $t0).TotalSeconds
