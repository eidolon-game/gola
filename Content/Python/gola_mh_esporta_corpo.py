"""(20 nov) Esporta il corpo modello MetaHuman (SKM_Body, con scheletro) in FBX per adattargli gli abiti in Blender. Log [MHE]."""
import unreal
def log(s): unreal.log_warning("[MHE] " + str(s))
m = unreal.load_asset("/MetaHumanCharacter/Body/IdentityTemplate/SKM_Body")
t = unreal.AssetExportTask(); t.object = m; t.filename = "D:/LaGola/Content_Raw/MetaHuman/SKM_Body_MH.glb"; t.automated = True; t.prompt = False; t.replace_identical = True
try:
    pass
except Exception as e: log("opzioni %s" % e)
log("esportato %s" % unreal.Exporter.run_asset_export_task(t)); log("FINE")
