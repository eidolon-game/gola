"""(20 nov) Parametri scalari e vettoriali della pelle MetaHuman. Log [MHS]."""
import unreal
def log(s): unreal.log_warning("[MHS] " + str(s))
MEL = unreal.MaterialEditingLibrary
mi = unreal.load_asset("/MetaHumanCharacter/Materials/MI_Skin_Body_MHC")
log("vec: %s" % [str(n) for n in MEL.get_vector_parameter_names(mi)])
log("sca: %s" % [str(n) for n in MEL.get_scalar_parameter_names(mi)][:150])
log("sw: %s" % [str(n) for n in MEL.get_static_switch_parameter_names(mi)])
for n in ["Basecolor", "Basecolor VT"]:
    t = MEL.get_material_instance_texture_parameter_value(mi, n); log("%s = %s" % (n, t.get_path_name() if t else None))
log("FINE")
