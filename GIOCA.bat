@echo off
REM LA GOLA - avvio FLUIDO (20 nov, Brendon: "lagga", "fallo arrivare a 90 fps")
REM (24 nov) avvio rapido: niente indice degli asset (-AssetGatherAll=false), niente plugin che servono solo all editor (-1 GB di RAM), Zen sempre acceso.
REM Niente registrazione dei fotogrammi, limite 90 fps senza sincronia verticale, illuminazione globale spenta, ombre medie, risoluzione interna 70%.
REM La qualita piena resta in GIOCA_BELLO.bat. -unattended: niente finestre di dialogo nascoste.
echo La Gola si sta avviando...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0Tools\prelettura.ps1"
start "" /high "D:\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" "%~dp0LaGola.uproject" /Game/LaGola/Maps/Gola -game -fullscreen -unattended -dx12 -AssetGatherAll=false -DisablePlugins=MetaHumanCharacter,ModelingToolsEditorMode,PythonScriptPlugin,EditorScriptingUtilities,ConcertMain,ConcertSyncClient,Takes,ImgMedia,MediaPlate,TmvMedia,AvfMedia,AppleImageUtils,Mutable,ChaosVD,GPUReshape,RenderDocPlugin,PixWinPlugin,PerforceSourceControl,SubversionSourceControl,PlasticSourceControl,ResonanceAudio,DatasmithContent,GLTFExporter,Fracture,GooglePAD,AndroidPermission,AndroidFileServer,MobilePatchingUtils,ArchVisCharacter,Paper2D,VariantManagerContent,NFORDenoise,NNEDenoiser,AudioInsights,CQTest,N10XSourceCodeAccess,CLionSourceCodeAccess -ExecCmds="gola.FpsMax 90,gola.Risoluzione 70,t.MaxFPS 90,r.VSync 0,sg.ShadowQuality 1,sg.EffectsQuality 2,sg.ViewDistanceQuality 1,sg.FoliageQuality 1,sg.GlobalIlluminationQuality 0,sg.ReflectionQuality 1,r.Lumen.Reflections.Allow 0"
