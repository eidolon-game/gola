"""La Gola (23 nov) - creature scaricate da Fab: materiali veri (texture del pacchetto) sugli skeletal mesh importati da gola_nemici_import.py.
Passi: 1) Tools/Blender/fab_creatura.py unisce modello+animazioni in Content_Raw/Nemici/<Nome>/SK_<Nome>.fbx;
       2) gola_nemici_import.py lo importa in /Game/LaGola/Nemici/<Nome>;
       3) questo script crea (se manca) il master /Game/LaGola/Materials/M_Gola_Creatura (BaseColor, Normal, ORM, Emissive, Tint; per skeletal mesh),
          importa le texture del pacchetto in /Game/LaGola/Nemici/<Nome>/Tex e mette un MI_Fab_<Nome>_<n> su ogni slot.
Il codice (TexturizeCreature) NON ridipinge i materiali che si chiamano MI_Fab_*. Log [FAB]."""
import unreal, os, glob
EAL = unreal.EditorAssetLibrary; AT = unreal.AssetToolsHelpers.get_asset_tools(); MEL = unreal.MaterialEditingLibrary
def log(s): unreal.log_warning("[FAB] " + str(s))
MASTER = "/Game/LaGola/Materials/M_Gola_Creatura"
# nome nel gioco -> cartella delle texture e prefisso dei file (basecolor, normal, orm, emissive)
LAVORI = {
    "Pellegrino_Senza_Volto": ("D:/Fab_Download/Fab_FBX/ROG_Creatures_Stickman/rog_stickman_fbx_x/rog_stickman_fbx/textures", "stickman_01_"),
}

def master():
    if EAL.does_asset_exist(MASTER): return EAL.load_asset(MASTER)
    m = AT.create_asset("M_Gola_Creatura", "/Game/LaGola/Materials", unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("used_with_skeletal_mesh", True)
    def tex(name, x, y, srgb=True, normal=False):
        e = MEL.create_material_expression(m, unreal.MaterialExpressionTextureSampleParameter2D, x, y); e.set_editor_property("parameter_name", name)
        if normal: e.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        elif not srgb: e.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        return e
    bc = tex("BaseColor", -700, -200); nm = tex("Normal", -700, 100, normal=True); orm = tex("ORM", -700, 400, srgb=False); em = tex("Emissive", -700, 700)
    for e, t in ((bc, "/Engine/EngineResources/WhiteSquareTexture"), (nm, "/Engine/EngineMaterials/DefaultNormal"), (orm, "/Engine/EngineResources/WhiteSquareTexture"), (em, "/Engine/EngineResources/Black")):
        tx = unreal.load_asset(t)
        if tx: e.set_editor_property("texture", tx)
    tint = MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -700, -450); tint.set_editor_property("parameter_name", "Tint"); tint.set_editor_property("default_value", unreal.LinearColor(1, 1, 1, 1))
    mul = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -350, -250)
    MEL.connect_material_expressions(bc, "RGB", mul, "A"); MEL.connect_material_expressions(tint, "RGB", mul, "B")
    MEL.connect_material_property(mul, "", unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(nm, "RGB", unreal.MaterialProperty.MP_NORMAL)
    MEL.connect_material_property(orm, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
    MEL.connect_material_property(orm, "G", unreal.MaterialProperty.MP_ROUGHNESS)
    MEL.connect_material_property(orm, "B", unreal.MaterialProperty.MP_METALLIC)
    ef = MEL.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -700, 950); ef.set_editor_property("parameter_name", "EmissivoForza"); ef.set_editor_property("default_value", 1.0)
    me = MEL.create_material_expression(m, unreal.MaterialExpressionMultiply, -350, 750)
    MEL.connect_material_expressions(em, "RGB", me, "A"); MEL.connect_material_expressions(ef, "", me, "B")
    MEL.connect_material_property(me, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    MEL.recompile_material(m); EAL.save_asset(MASTER); log("master creato"); return m

def importa_tex(f, dest, normal=False, lineare=False):
    t = unreal.AssetImportTask(); t.filename = f; t.destination_path = dest; t.replace_existing = True; t.automated = True; t.save = True
    AT.import_asset_tasks([t]); p = os.path.splitext(os.path.basename(f))[0]; a = EAL.load_asset(f"{dest}/{p}")
    if a:
        if normal: a.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP); a.set_editor_property("flip_green_channel", False)
        if lineare: a.set_editor_property("srgb", False); a.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
        a.set_editor_property("max_texture_size", 2048); EAL.save_loaded_asset(a)
    return a

M = master()
for nome, (cart, pref) in LAVORI.items():
    dest = f"/Game/LaGola/Nemici/{nome}"; sk = EAL.load_asset(f"{dest}/SK_{nome}")
    if not sk: log(f"{nome}: manca SK_{nome}"); continue
    tex = {}
    for ruolo, chiave in (("BaseColor", "basecolor"), ("Normal", "normal"), ("ORM", "orm"), ("Emissive", "emissive")):
        fs = glob.glob(os.path.join(cart, pref + chiave + ".*"))
        if fs: tex[ruolo] = importa_tex(fs[0], dest + "/Tex", normal=ruolo == "Normal", lineare=ruolo == "ORM")
    mi = EAL.load_asset(f"{dest}/MI_Fab_{nome}_0") if EAL.does_asset_exist(f"{dest}/MI_Fab_{nome}_0") else AT.create_asset(f"MI_Fab_{nome}_0", dest, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())   # (se esiste, create_asset restituisce None)
    MEL.set_material_instance_parent(mi, M)
    for ruolo, a in tex.items():
        if a: MEL.set_material_instance_texture_parameter_value(mi, ruolo, a)
    MEL.set_material_instance_scalar_parameter_value(mi, "EmissivoForza", 1.0 if "Emissive" in tex else 0.0)
    EAL.save_loaded_asset(mi)
    # gli slot del mesh restano sui materiali creati dall'import (MI_Stickman_01 ecc.): riscrivere la lista "materials" o consolidare
    # da commandlet non funziona. Quindi quei materiali (istanze) passano sotto M_Gola_Creatura con le texture del pacchetto.
    for sm in sk.get_editor_property("materials"):
        m = sm.get_editor_property("material_interface")
        if isinstance(m, unreal.MaterialInstanceConstant) and m != mi:
            MEL.set_material_instance_parent(m, M)
            for ruolo, a in tex.items():
                if a: MEL.set_material_instance_texture_parameter_value(m, ruolo, a)
            MEL.set_material_instance_scalar_parameter_value(m, "EmissivoForza", 1.0 if "Emissive" in tex else 0.0)
            EAL.save_loaded_asset(m)
    # il vecchio importatore FBX crea MATERIALI semplici (non istanze): lo slot va puntato a MI_Fab, elemento per elemento
    arr = sk.get_editor_property("materials")
    for i in range(len(arr)):
        s = arr[i]
        if not isinstance(s.get_editor_property("material_interface"), unreal.MaterialInstanceConstant):
            s.set_editor_property("material_interface", mi); arr[i] = s
    sk.set_editor_property("materials", arr); sk.modify(); EAL.save_loaded_asset(sk, only_if_is_dirty=False)
    EAL.save_directory(dest, only_if_is_dirty=False)
    sk2 = EAL.load_asset(f"{dest}/SK_{nome}")
    log(f"{nome}: texture {list(tex)}; slot: " + str([(m.get_editor_property('material_interface').get_name() if m.get_editor_property('material_interface') else None) for m in sk2.get_editor_property("materials")]))
log("FINE")
