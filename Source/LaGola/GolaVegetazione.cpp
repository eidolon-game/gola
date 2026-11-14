// VEGETAZIONE DEGLI STRATI (14 nov) — Brendon: "uno dei biomi lo voglio nella vegetazione, estremamente rigoglioso"; "vegetazione coerente col luogo".
// A piano costruito sparge piante fotografiche (Poly Haven CC0, /Game/LaGola/PH) sulle caselle calpestabili, appoggiate sul rilievo:
// tappeto basso (felci, fiori, erbe), arbusti, radici, e ALBERI GIGANTI radi che fanno da punti di riferimento. La densità dipende dal bioma:
// il Bosco (11-20) è il più fitto. Intorno al piano una CORONA DI PARETI DI ROCCIA altissime: è la parete della Gola, lontana.
// Tutto in HISM con distanza di disegno (la scheda è una 1660 Ti). Uso: void GolaVegetazionePiano(UWorld*, TArray<AActor*>&, const TArray<FVector>& Centri, float Tile, int32 F, float MezzoLato);
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"

UStaticMesh* GolaMeshPH(const FString& Id); void GolaMeshPHVarianti(const FString& Id, TArray<UStaticMesh*>& Out);   // GolaAssetReali.cpp
float GolaRilievoQuota(float X, float Y);     // GolaPavimento.cpp

namespace {
struct FGvSpecie { const TCHAR* Id; float PerCasella; float S0, S1; float Cull; float AltezzaCm; bool bOmbra; };   // AltezzaCm > 0: la pianta viene scalata a quell'altezza (alberi giganti)
}

void GolaVegetazionePiano(UWorld* W, TArray<AActor*>& FloorActors, const TArray<FVector>& Centri, float Tile, int32 F, float MezzoLato)
{
	if (!W || Centri.Num() == 0 || F < 11 || F == 69) return;
	const int32 B = FMath::Clamp((F - 1) / 10, 0, 9);
	// densità generale per bioma (1 = Bosco rigoglioso)
	static const float Dens[10] = { 0.f, 1.f, 0.45f, 0.12f, 0.3f, 0.35f, 0.08f, 0.15f, 0.f, 0.f };
	const float D = Dens[B]; if (D <= 0.f) return;
	static const FGvSpecie Specie[] = {
		// tappeto basso (leggero: tanti)
		{ TEXT("fern_02"),               0.55f, 0.9f, 1.8f, 1800.f, 0.f, false },
		{ TEXT("shrub_sorrel_01"),       0.45f, 1.0f, 2.0f, 1500.f, 0.f, false },
		{ TEXT("flower_empodium"),       0.40f, 1.0f, 1.8f, 1400.f, 0.f, false },
		{ TEXT("anthurium_botany_01"),   0.18f, 0.9f, 1.6f, 1800.f, 0.f, false },
		{ TEXT("weed_plant_02"),         0.20f, 0.9f, 1.6f, 1500.f, 0.f, false },
		{ TEXT("calathea_orbifolia_01"), 0.12f, 1.0f, 2.2f, 1800.f, 0.f, false },
		{ TEXT("flower_gazania"),        0.14f, 1.0f, 1.6f, 1400.f, 0.f, false },
		{ TEXT("shrub_03"),              0.10f, 1.0f, 1.8f, 2200.f, 0.f, false },
		// arbusti e radici
		{ TEXT("shrub_04"),              0.035f, 0.8f, 1.3f, 3500.f, 130.f, true },
		{ TEXT("pachira_aquatica_01"),   0.03f, 0.8f, 1.4f, 4500.f, 260.f, true },
		{ TEXT("wild_rooibos_bush"),     0.03f, 0.8f, 1.3f, 3500.f, 150.f, true },
		{ TEXT("single_root"),           0.02f, 0.8f, 1.5f, 4000.f, 90.f, true },
		{ TEXT("root_cluster_01"),       0.012f, 0.8f, 1.5f, 4500.f, 140.f, true },
		{ TEXT("rock_moss_set_01"),      0.02f, 0.7f, 1.6f, 4500.f, 120.f, true },
		// alberi GIGANTI (radi, visibili da lontano)
		{ TEXT("jacaranda_tree"),        0.010f, 0.9f, 1.2f, 26000.f, 2600.f, true },
		{ TEXT("quiver_tree_01"),        0.006f, 0.9f, 1.2f, 26000.f, 2000.f, true },
		{ TEXT("quiver_tree_02"),        0.006f, 0.9f, 1.2f, 26000.f, 1800.f, true },
		{ TEXT("fir_sapling"),           0.012f, 0.9f, 1.3f, 22000.f, 1100.f, true },
		{ TEXT("pine_sapling_small"),    0.012f, 0.9f, 1.3f, 22000.f, 900.f, true },
	};
	AActor* Host = W->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator); if (!Host) return;
	USceneComponent* Rt = NewObject<USceneComponent>(Host, TEXT("Vegetazione")); Host->SetRootComponent(Rt); Rt->RegisterComponent(); FloorActors.Add(Host);
	FRandomStream R(F * 9173 + 5); int32 Tot = 0, Tipi = 0;
	for (const FGvSpecie& S : Specie) {
		TArray<UStaticMesh*> Var; GolaMeshPHVarianti(S.Id, Var); if (Var.Num() == 0) continue; Tipi++; if (Var.Num() > 2) Var.SetNum(2);   /* (14 nov) max 2 varianti: decine di gruppi di istanze costavano fps */
		for (UStaticMesh* M : Var) {
		UHierarchicalInstancedStaticMeshComponent* C = NewObject<UHierarchicalInstancedStaticMeshComponent>(Host); C->SetStaticMesh(M); C->SetupAttachment(Rt);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(S.bOmbra); C->SetCullDistances(FMath::RoundToInt(S.Cull * 0.75f), FMath::RoundToInt(S.Cull)); C->SetCanEverAffectNavigation(false); C->RegisterComponent();
		const FBox Bb = M->GetBoundingBox(); const float Hm = FMath::Max(1.f, (float)Bb.GetSize().Z);
		const float Base = S.AltezzaCm > 0.f ? S.AltezzaCm / Hm : 1.f;
		const float P = S.PerCasella * D / Var.Num() * (S.AltezzaCm > 0.f ? 1.f : 0.6f); TArray<FTransform> MzTr;   /* (14 nov) tappeto al 60%: 14 mila piante davano 20 fps */
		for (const FVector& Ce : Centri) {
			int32 N = FMath::FloorToInt(P); if (R.FRand() < P - N) N++;
			for (int32 k = 0; k < N; k++) {
				const float X = Ce.X + R.FRandRange(-0.5f, 0.5f) * Tile, Y = Ce.Y + R.FRandRange(-0.5f, 0.5f) * Tile;
				const float Sc = Base * R.FRandRange(S.S0, S.S1);
				MzTr.Add(FTransform(FRotator(0.f, R.FRandRange(0.f, 360.f), 0.f), FVector(X, Y, GolaRilievoQuota(X, Y) - Bb.Min.Z * Sc - 4.f), FVector(Sc))); Tot++; } }
		if (MzTr.Num()) C->AddInstances(MzTr, false, true); }   /* in blocco: una per una il piano ci metteva 29 s a caricarsi */
	}
	// LA PARETE DELLA GOLA attorno allo strato: pareti di roccia enormi, sfalsate, più alte di ogni cosa
	{ TArray<UStaticMesh*> Par; for (const TCHAR* Id : { TEXT("namaqualand_cliff_02"), TEXT("namaqualand_cliff_01"), TEXT("rock_face_01"), TEXT("rock_face_02"), TEXT("mountainside") }) if (UStaticMesh* M = GolaMeshPH(Id)) Par.Add(M);
	  if (Par.Num()) { TMap<UStaticMesh*, UHierarchicalInstancedStaticMeshComponent*> Hm; const int32 Np = 46; const float Rr = MezzoLato * 1.42f + 3000.f;
		for (int32 q = 0; q < Np * 2; q++) { const int32 Giro = q / Np; const float A = (q % Np + (Giro ? 0.5f : 0.f) + R.FRandRange(-0.2f, 0.2f)) / Np * 2.f * PI;
			UStaticMesh* M = Par[R.RandRange(0, Par.Num() - 1)]; UHierarchicalInstancedStaticMeshComponent*& C = Hm.FindOrAdd(M);
			if (!C) { C = NewObject<UHierarchicalInstancedStaticMeshComponent>(Host); C->SetStaticMesh(M); C->SetupAttachment(Rt); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(false); C->SetCanEverAffectNavigation(false); C->RegisterComponent(); }
			const FBox Bb = M->GetBoundingBox(); const FVector Sz = Bb.GetSize(); const float Larg = FMath::Max3(1.f, (float)Sz.X, (float)Sz.Y);
			const float Sc = (2.f * PI * Rr / Np) * 1.7f / Larg; const float Dist = Rr + Giro * 2600.f + R.FRandRange(-600.f, 600.f);
			C->AddInstance(FTransform(FRotator(R.FRandRange(-6.f, 6.f), FMath::RadiansToDegrees(A) + 90.f + R.FRandRange(-18.f, 18.f), 0.f),
				FVector(FMath::Cos(A) * Dist, FMath::Sin(A) * Dist, -1800.f + Giro * 5200.f - Bb.Min.Z * Sc), FVector(Sc, Sc, Sc * R.FRandRange(1.6f, 2.6f))), true); } } }
	UE_LOG(LogTemp, Log, TEXT("[Gola] vegetazione dello strato %d: %d piante di %d specie (densità %.2f)"), F, Tot, Tipi, D);
}
