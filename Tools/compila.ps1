# La Gola — compilazione robusta (19 nov). Mette insieme le trappole viste:
#  - un UnrealBuildTool / cmd di una compilazione precedente rimasto vivo tiene il mutex e il log (nuove compilazioni e avvio del gioco restano appesi);
#  - il PCH condiviso (2,4 GB) sul disco meccanico: i cl.exe lo leggono a pagine sparse e sembrano fermi -> si rilegge prima tutto di fila (in streaming);
#  - "Result: Succeeded" di un log vecchio: si cancella il log e alla fine si controlla che la DLL sia davvero nuova.
# Uso: powershell -NoProfile -ExecutionPolicy Bypass -File D:\LaGola\Tools\compila.ps1 [-Paralleli 3]
param([int]$Paralleli = 3)
$log = 'D:\LaGola\Saved\cc_compila.log'; $dll = 'D:\LaGola\Binaries\Win64\UnrealEditor-LaGola.dll'
if (Get-Process UnrealEditor -EA 0) { 'ERRORE: il gioco/editor è aperto (la DLL è bloccata)'; exit 2 }
Get-CimInstance Win32_Process | ? { ($_.Name -eq 'dotnet.exe' -and $_.CommandLine -match 'UnrealBuildTool') -or ($_.Name -eq 'cmd.exe' -and $_.CommandLine -match 'Build\.bat') -or $_.Name -eq 'cl.exe' } | % { Stop-Process -Id $_.ProcessId -Force -EA 0 }
Remove-Item $log -EA 0
$pch = Get-ChildItem 'D:\LaGola\Intermediate\Build\Win64\x64\LaGolaEditor\Development\UnrealEd\*.pch' -EA 0
foreach ($p in $pch) { $s = [System.IO.File]::OpenRead($p.FullName); $buf = New-Object byte[] (8MB); while ($s.Read($buf, 0, $buf.Length) -gt 0) {}; $s.Close() }
$t0 = Get-Date
& cmd /c "`"D:\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat`" LaGolaEditor Win64 Development -Project=`"D:\LaGola\LaGola.uproject`" -WaitMutex -NoHotReload -NoUBA -NoUBALocal -MaxParallelActions=$Paralleli > $log 2>&1"
Select-String $log -Pattern 'error C|error LNK|Result:' | Select -First 30 | % Line
if ((Get-Item $dll).LastWriteTime -gt $t0) { "DLL NUOVA: $((Get-Item $dll).LastWriteTime)" } else { "DLL VECCHIA ($((Get-Item $dll).LastWriteTime)): la compilazione non ha prodotto codice nuovo" }
