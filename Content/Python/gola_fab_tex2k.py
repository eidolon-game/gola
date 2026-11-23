"""La Gola (23 nov) - texture dei pacchetti Fab in formato Unreal (Whisper, Vampyr...): massimo 2048 (le 4K si costruivano durante la partita:
creature grigie per un minuto e RAM a 6 GB). Log [TEX2K]."""
import unreal
EAL = unreal.EditorAssetLibrary
PACCHETTI = ["/Game/Whisper", "/Game/Vampyr", "/Game/Kraken", "/Game/QuadrapedCreatures"]
n = 0
for c in PACCHETTI:
    for p in EAL.list_assets(c, recursive=True):
        a = EAL.load_asset(p)
        if isinstance(a, unreal.Texture2D) and a.get_editor_property("max_texture_size") != 2048:
            a.set_editor_property("max_texture_size", 2048); EAL.save_loaded_asset(a); n += 1
unreal.log_warning(f"[TEX2K] texture portate a 2048: {n}")
