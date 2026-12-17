# Importa in /Game/Eidolon/Modelli i modelli buoni del GPT di Simone (D:/EidolonBuild/modelli_gpt/buoni).
# Props: FBX (hanno la collisione UCX); il resto: GLB. Lanciare come commandlet:
# UnrealEditor-Cmd.exe LaGola.uproject -run=pythonscript -script=Eidolon/Strumenti/importa_modelli_gpt.py
import os, unreal
SRC = os.environ.get("EIDOLON_MODELLI", "D:/EidolonBuild/modelli_gpt/buoni")
DEST = "/Game/Eidolon/Modelli"
nomi = {}
for f in sorted(os.listdir(SRC)):
    b, ext = os.path.splitext(f)
    if ext.lower() not in (".glb", ".fbx"): continue
    if b in nomi and ext.lower() == ".glb": continue   # FBX preferito
    nomi[b] = os.path.join(SRC, f)
tasks = []
for b, p in nomi.items():
    t = unreal.AssetImportTask()
    t.filename = p; t.destination_path = DEST + "/" + b
    t.automated = True; t.replace_existing = True; t.save = True
    tasks.append(t)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
ok = sum(1 for t in tasks if t.imported_object_paths)
unreal.log_warning("[EIDOLON] modelli importati %d/%d" % (ok, len(tasks)))
for t in tasks:
    unreal.log_warning("[EIDOLON] %s -> %d oggetti" % (os.path.basename(t.filename), len(t.imported_object_paths)))
