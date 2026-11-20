"""(20 nov) Capelli a card MetaHuman: materiali, ingombro, parametri. Log [MHS]."""
import unreal
def log(s): unreal.log_warning("[MHS] " + str(s))
MEL = unreal.MaterialEditingLibrary
B = "/MetaHumanCharacter/Optional/Grooms/GroomAssets/Hair/"
for n in ["Hair_S_BrushCut/Hair_S_BrushCut_CardsMesh_Group0_LOD0", "Hair_M_Layered/Hair_M_Layered_CardsMesh_Group0_LOD0", "Hair_S_BrushCut/Hair_S_BrushCut_Helmet_LOD5"]:
    m = unreal.load_asset(B + n)
    if not m: log("manca " + n); continue
    bb = m.get_bounding_box()
    log("%s %s min %s max %s mats %s" % (n, type(m).__name__, bb.min, bb.max, [(str(s.get_editor_property("material_slot_name")), s.get_editor_property("material_interface").get_path_name() if s.get_editor_property("material_interface") else None) for s in m.get_editor_property("static_materials")]))
g = unreal.load_asset(B + "Hair_S_BrushCut/Hair_S_BrushCut")
log("groom %s" % g)
try:
    for i, hg in enumerate(g.get_editor_property("hair_groups_cards")): log("cards %d %s" % (i, hg))
    for i, hm in enumerate(g.get_editor_property("hair_groups_materials")): log("mat %d %s" % (i, hm))
except Exception as e: log("err %s" % e)
for p in ["/MetaHumanCharacter/Lookdev_UHM/Hair/Materials/MI_hair_unified_cards", "/MetaHumanCharacter/Lookdev_UHM/Hair/Materials/M_hair_unified"]:
    mi = unreal.load_asset(p); log("%s tex %s" % (p.split('/')[-1], [str(x) for x in MEL.get_texture_parameter_names(mi)])); log("  vec %s" % [str(x) for x in MEL.get_vector_parameter_names(mi)][:30])
sk = unreal.load_asset("/MetaHumanCharacter/Face/SKM_Face"); 
log("FINE")
