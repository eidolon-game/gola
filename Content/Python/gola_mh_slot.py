"""(21 nov) Sonda: pose delle ossa nelle animazioni riadattate dei cittadini (e confronto MetaHuman). Log [MHS]."""
import unreal
def log(s): unreal.log_warning("[MHS] " + str(s))
AL = unreal.AnimationLibrary
for p, ossa in [("/Game/LaGola/NPC/Umani/Anim2/A_Umano_CivIdle", ["Root", "pelvis", "spine_01", "thigh_l", "head"]), ("/Game/LaGola/MetaHuman/Anim/A_MH_Idle", ["root", "pelvis", "spine_01", "head"])]:
    a = unreal.load_asset(p)
    if not a: log("manca " + p); continue
    log("%s lunghezza %.2f skel %s" % (p.split('/')[-1], a.get_editor_property("sequence_length") if hasattr(a, "get_editor_property") else -1, a.get_editor_property("skeleton").get_path_name() if a.get_editor_property("skeleton") else None))
    for o in ossa:
        try:
            t = AL.get_bone_pose_for_frame(a, o, 0, False)
            log("  %s: pos %s rot %s scala %s" % (o, t.translation, t.rotation.rotator(), t.scale3d))
        except Exception as e: log("  %s: err %s" % (o, e))
log("FINE")
