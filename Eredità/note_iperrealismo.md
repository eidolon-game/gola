# Note di Brendon sull'iperrealismo (8 nov 2026, 06:26) — da leggere per Claude Code

## 1. Fonti gratuite e ufficiali (essenziali)
- **Fab** (ex Quixel Megascans / Epic Marketplace): migliaia di asset fotogrammetrici 8K (rocce, vegetazione, rovine, materiali PBR) nativi per Nanite e Lumen su UE5.
- **MetaHuman Creator**: strumento gratuito di Epic Games per generare personaggi umani iperrealistici con rig facciale e corporeo già pronti per Unreal Engine 5.

## 2. IA per la generazione 3D (da affiancare)
- **Meshy AI / Tripo3D / Rodin (Hyper3D)**: generano mesh 3D con texture PBR da testo o da un'immagine (prima il concept con ChatGPT o Midjourney, poi la trasformazione in 3D).
- Nota sulla qualità: i modelli generati dall'IA richiedono quasi sempre una pulizia manuale della topologia (retopology) e dei materiali in Blender o ZBrush prima di arrivare al livello tripla-A su PS5.

## 3. Come può aiutare Claude sulla grafica iperrealistica
- **Shader e materiali complessi**: codice HLSL personalizzato o Master Material complessi in UE5 (blending dinamico di neve, fango, bagnato, pelle con subsurface scattering).
- **Ottimizzazione per PS5 (60 FPS)**: controllo rigido del budget grafico; analisi dei log di profiling (Unreal Insights), configurazioni ottimali per Nanite, Lumen e Virtual Shadow Maps, caricamento asincrono degli asset in C++ per evitare cali di frame rate.
