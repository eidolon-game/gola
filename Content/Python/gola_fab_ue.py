"""La Gola (23 nov) - creature Fab arrivate in formato UNREAL (dal launcher, in /Game/<Pacchetto>): copia modello e animazioni in
/Game/LaGola/Nemici/<Nome> con i nomi che il gioco cerca (SK_<Nome>, A_<Nome>_<Clip>). Il vecchio modello va in /Game/LaGola/Nemici_Vecchi.
I materiali restano quelli originali del pacchetto (il codice non ridipinge i materiali fuori da /Game/LaGola). Log [FABUE]."""
import unreal
EAL = unreal.EditorAssetLibrary
def log(s): unreal.log_warning("[FABUE] " + str(s))
LAVORI = {
    "Ghoul": ("/Game/Whisper/Base_Mesh/SK_Whisper", "/Game/Whisper/Animations/Anim_Whisper_", {
        "Idle": "Idle1", "Walk": "Walk1", "Run": "Run", "Attack": "Attack1", "Attack1": "Attack1", "Attack2": "Attack2", "Attack3": "Attack3",
        "Hurt": "Taking_Damage1", "Hit": "Taking_Damage2", "Death": "Death", "Special": "Idle3", "Roar": "Idle4"}),
}
for nome, (sk, pref, clips) in LAVORI.items():
    dest = f"/Game/LaGola/Nemici/{nome}"
    if EAL.does_directory_exist(dest):
        if not EAL.does_directory_exist(f"/Game/LaGola/Nemici_Vecchi/{nome}"): EAL.rename_directory(dest, f"/Game/LaGola/Nemici_Vecchi/{nome}")
        else: EAL.delete_directory(dest)
    if not EAL.duplicate_asset(sk, f"{dest}/SK_{nome}"): log(f"{nome}: copia del modello fallita ({sk})"); continue
    n = 0
    for clip, src in clips.items():
        if EAL.duplicate_asset(pref + src, f"{dest}/A_{nome}_{clip}"): n += 1
        else: log(f"  {clip}: manca {pref + src}")
    EAL.save_directory(dest, only_if_is_dirty=False); log(f"{nome}: modello e {n} animazioni")
log("FINE")
