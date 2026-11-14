// PAVIMENTO CONTINUO DEI PIANI (14 nov): le piastrelle deformate una per una avevano i bordi a quote diverse (righe scure tra una e l'altra).
// Qui il pavimento di tutte le caselle calpestabili è UNA mesh procedurale, con dislivelli e lastre sconnesse da un rumore in coordinate del mondo:
// le caselle vicine condividono i vertici, quindi niente giunture. La collisione resta quella delle lastre invisibili sotto (z = 0).
// Uso: void GolaPavimentoContinuo(UWorld*, TArray<AActor*>&, const TArray<FVector>& CentriCaselle, float Tile, UMaterialInterface* Mat, int32 Seme);
#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"

static float GpH(float X, float Y, int32 S)
{
	const FVector2D P(X + S * 131.f, Y - S * 71.f);
	const float Dolce = FMath::PerlinNoise2D(P / 900.f) * 6.f;                    // dislivelli larghi
	const float Lastre = FMath::PerlinNoise2D(P / 140.f) * 2.2f;                   // pietre sconnesse
	const float Crepe = FMath::Abs(FMath::PerlinNoise2D(P / 260.f + FVector2D(9.f, 3.f)));
	return Dolce + Lastre - (Crepe < 0.04f ? (0.04f - Crepe) * 60.f : 0.f);       // qualche crepa che affonda di 1-2 cm
}

void GolaPavimentoContinuo(UWorld* W, TArray<AActor*>& FloorActors, const TArray<FVector>& Centri, float Tile, UMaterialInterface* Mat, int32 Seme)
{
	if (!W || Centri.Num() == 0) return;
	const int32 Sub = 3; const float Passo = Tile / Sub;   /* (14 nov) 3x3 per casella: 6x6 erano 600 mila triangoli */
	AActor* A = W->SpawnActor<AActor>(FVector::ZeroVector, FRotator::ZeroRotator); if (!A) return;
	UProceduralMeshComponent* PM = NewObject<UProceduralMeshComponent>(A, TEXT("Pavimento")); A->SetRootComponent(PM);
	PM->SetCollisionEnabled(ECollisionEnabled::NoCollision); PM->SetCastShadow(false); PM->SetCanEverAffectNavigation(false);
	// vertici condivisi su una griglia globale (chiave = indice intero del punto)
	TMap<FIntPoint, int32> Idx; TArray<FVector> V; TArray<int32> T; TArray<FVector> N; TArray<FVector2D> UV; TArray<FLinearColor> Cl; TArray<FProcMeshTangent> Tg;
	auto Vert = [&](int32 gx, int32 gy) -> int32 {
		const FIntPoint K(gx, gy); if (const int32* F = Idx.Find(K)) return *F;
		const float X = gx * Passo, Y = gy * Passo; const float E = 25.f;
		const FVector Nn = FVector(GpH(X - E, Y, Seme) - GpH(X + E, Y, Seme), GpH(X, Y - E, Seme) - GpH(X, Y + E, Seme), 2.f * E).GetSafeNormal();
		const int32 I = V.Add(FVector(X, Y, GpH(X, Y, Seme))); N.Add(Nn); UV.Add(FVector2D(X, Y) / 300.f); Cl.Add(FLinearColor::White); Tg.Add(FProcMeshTangent(1, 0, 0));
		Idx.Add(K, I); return I; };
	for (const FVector& C : Centri) {
		const int32 gx0 = FMath::RoundToInt((C.X - Tile * 0.5f) / Passo), gy0 = FMath::RoundToInt((C.Y - Tile * 0.5f) / Passo);
		for (int32 j = 0; j < Sub; j++) for (int32 i = 0; i < Sub; i++) {
			const int32 a = Vert(gx0 + i, gy0 + j), b = Vert(gx0 + i + 1, gy0 + j), c = Vert(gx0 + i, gy0 + j + 1), d = Vert(gx0 + i + 1, gy0 + j + 1);
			T.Append({ a, c, b, b, c, d }); } }
	PM->CreateMeshSection_LinearColor(0, V, T, N, UV, Cl, Tg, false);
	if (Mat) PM->SetMaterial(0, Mat);
	PM->RegisterComponent(); FloorActors.Add(A);
	UE_LOG(LogTemp, Log, TEXT("[Gola] pavimento continuo: %d caselle, %d vertici"), Centri.Num(), V.Num());
}
