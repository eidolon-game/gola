"""(20 nov) Sonda: opzioni dello skeletal mesh nuovo e ID materiale. Log [MHS]."""
import unreal
def log(s): unreal.log_warning("[MHS] " + str(s))
o = unreal.GeometryScriptCreateNewSkeletalMeshAssetOptions()
log("opzioni: %s" % [p for p in dir(o) if not p.startswith("_") and p not in ("call_method","cast","get_editor_property","set_editor_property","set_editor_properties","static_struct","to_tuple","export_text","import_text","copy","assign","reset_editor_property","is_editor_property_overridden")])
sm = unreal.load_asset("/Game/LaGola/MetaHuman/Abiti/SM_MH_Abiti_Vichingo")
dm = unreal.DynamicMesh(); unreal.GeometryScript_AssetUtils.copy_mesh_from_static_mesh(sm, dm, unreal.GeometryScriptCopyMeshFromAssetOptions(), unreal.GeometryScriptMeshReadLOD())
MF = unreal.GeometryScript_MeshMaterialFunctions
log("materiale max id %s, ha id %s" % (MF.get_max_material_id(dm), MF.get_has_material_ids(dm) if hasattr(MF, "get_has_material_ids") else "?"))
sk = unreal.load_asset("/Game/LaGola/MetaHuman/Abiti/SKM_MH_Abiti_Vichingo")
try:
    lod = sk.get_editor_property("lod_info"); log("lod info %d" % len(lod))
    for i, l in enumerate(lod): log(" lod %d map %s" % (i, list(l.get_editor_property("lod_material_map"))))
except Exception as e: log("lod? %s" % e)
log("FINE")
