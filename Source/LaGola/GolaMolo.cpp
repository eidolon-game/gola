// (22 nov) IL MOLO DEI DISCENSORI — Brendon: "una struttura della Gilda dei Discensori, un ponte o un molo alla Made in Abyss, con un modo logico per calarsi".
// Sull'orlo sud della Gola (dove c'era l'argano) parte un pontile di legno a sbalzo sul vuoto, lungo ~30 m:
//  - impalcato di assi vecchie una per una, travi maestre e traversi sotto, puntoni diagonali che scaricano sulla parete di roccia;
//  - parapetti ai lati, lanterne, due stendardi rossi della Gilda;
//  - in fondo un PORTALE alto con un braccio che sporge sul vuoto, la carrucola, le catene e la GABBIA di discesa attraccata al pontile;
//    un verricello a manovella sul pontile, e due cavi guida che scendono nel buio (si capisce subito che di lì si va giù);
//  - all'attacco, il banco del registro della Gilda (tavolo, libro, sedia, botti e casse).
// Pezzi ripetuti in istanze (una chiamata di disegno per materiale). Tag GolaNoTerreno: le quote sono già calcolate qui.
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInterface.h"

UStaticMesh* GolaMeshPH(const FString& Id);   // GolaAssetReali.cpp
UMaterialInterface* GcmPBR(UObject* Outer, const TCHAR* Id, float Scala, FLinearColor Tinta);   // GolaCittaMateriali.cpp
float GolaTerrenoAltezza(float X, float Y);   // GolaTerreno.cpp

namespace {
const float GmY0 = 4120.f, GmY1 = 7150.f;   // dall'attacco (a terra) alla fine del pontile, verso il centro della Gola (0, 10500); l'orlo è a y 4500
const float GmMezza = 250.f;                 // metà larghezza
const float GmGabbiaY = 7420.f;
float GmQuota() { float Z = -1e9f; for (float Y = GmY0; Y <= 4700.f; Y += 50.f) for (float X = -GmMezza; X <= GmMezza; X += 125.f) Z = FMath::Max(Z, GolaTerrenoAltezza(X, Y)); return Z + 12.f; }
}

// dove sta la gabbia di discesa (per l'interazione "Scendi" in GolaGameMode)
FVector GolaMoloGabbia() { return FVector(0.f, GmGabbiaY - 60.f, GmQuota() + 60.f); }

void GolaMoloCostruisci(UWorld* W, TArray<AActor*>& FA)
{
	if (!W) return;
	static UStaticMesh* Cubo = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	static UStaticMesh* Cil = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (!Cubo || !Cil) return;
	UObject* Outer = W->GetWorldSettings(); const float Zd = GmQuota();
	AActor* Host = W->SpawnActor<AActor>(FVector(0.f, GmY0, Zd), FRotator::ZeroRotator); if (!Host) return;
	USceneComponent* Rt = NewObject<USceneComponent>(Host, TEXT("MoloRoot")); Host->SetRootComponent(Rt); Rt->RegisterComponent(); Host->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(Host);
	auto Gruppo = [&](UStaticMesh* M, UMaterialInterface* Mat, bool bCol) { UHierarchicalInstancedStaticMeshComponent* C = NewObject<UHierarchicalInstancedStaticMeshComponent>(Host); C->SetStaticMesh(M); C->SetupAttachment(Rt);
		if (Mat) C->SetMaterial(0, Mat); C->SetCollisionEnabled(bCol ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision); C->SetCanEverAffectNavigation(bCol); C->SetCastShadow(true); C->SetCullDistances(0, 40000); C->RegisterComponent(); return C; };
	UMaterialInterface* MAssi = GcmPBR(Outer, TEXT("old_planks_02"), 160.f, FLinearColor(0.72f, 0.64f, 0.55f));
	UMaterialInterface* MTravi = GcmPBR(Outer, TEXT("medieval_wood"), 140.f, FLinearColor(0.5f, 0.43f, 0.36f));
	UMaterialInterface* MFerro = GcmPBR(Outer, TEXT("weathered_peeling_timber"), 60.f, FLinearColor(0.09f, 0.085f, 0.08f));   // ferro brunito delle catene e della gabbia
	UMaterialInterface* MStoffa = GcmPBR(Outer, TEXT("damaged_plaster"), 120.f, FLinearColor(0.42f, 0.05f, 0.04f));           // il rosso cupo della Gilda
	UHierarchicalInstancedStaticMeshComponent* GAssi = Gruppo(Cubo, MAssi, true);
	UHierarchicalInstancedStaticMeshComponent* GTravi = Gruppo(Cubo, MTravi, true);
	UHierarchicalInstancedStaticMeshComponent* GPali = Gruppo(Cil, MTravi, true);
	UHierarchicalInstancedStaticMeshComponent* GFerro = Gruppo(Cil, MFerro, false);
	UHierarchicalInstancedStaticMeshComponent* GFerroB = Gruppo(Cubo, MFerro, true);
	UHierarchicalInstancedStaticMeshComponent* GStoffa = Gruppo(Cubo, MStoffa, false);
	auto Box = [&](UHierarchicalInstancedStaticMeshComponent* G, FVector C, FVector Cm, FRotator R = FRotator::ZeroRotator) { G->AddInstance(FTransform(R, C, Cm / 100.f), true); };
	// un cilindro tra due punti (pali, puntoni, catene)
	auto Asta = [&](UHierarchicalInstancedStaticMeshComponent* G, FVector A, FVector B, float Diam) { const FVector D = B - A; const float L = D.Size(); if (L < 1.f) return;
		const FQuat Q = FQuat::FindBetweenNormals(FVector::UpVector, D / L); G->AddInstance(FTransform(Q, (A + B) * 0.5f, FVector(Diam / 100.f, Diam / 100.f, L / 100.f)), true); };
	FRandomStream R(7013);
	// 1) impalcato: assi trasversali da 24 cm con fessure, qualcuna storta o più alta
	for (float Y = GmY0 + 12.f; Y < GmY1; Y += 26.f) Box(GAssi, FVector(R.FRandRange(-6.f, 6.f), Y, Zd + R.FRandRange(-1.2f, 1.2f)), FVector(GmMezza * 2.f + R.FRandRange(-10.f, 10.f), 24.f, 5.f), FRotator(0.f, R.FRandRange(-0.8f, 0.8f), R.FRandRange(-0.6f, 0.6f)));
	// 2) travi maestre (3) e traversi ogni 1,2 m
	for (int32 s = -1; s <= 1; s++) Box(GTravi, FVector(s * (GmMezza - 40.f), (GmY0 + GmY1) * 0.5f, Zd - 25.f), FVector(28.f, GmY1 - GmY0, 40.f));
	for (float Y = GmY0 + 60.f; Y < GmY1; Y += 120.f) Box(GTravi, FVector(0.f, Y, Zd - 55.f), FVector(GmMezza * 2.f + 30.f, 22.f, 22.f));
	// 3) puntoni diagonali che scaricano sulla parete della Gola (sotto l'orlo, a y ~4620) e un corrente orizzontale che li lega
	for (float Y : { 5250.f, 6050.f, 6850.f }) for (int32 s = -1; s <= 1; s += 2) { const float Dz = (Y - 4620.f) * 0.85f;
		Asta(GPali, FVector(s * (GmMezza - 40.f), Y, Zd - 50.f), FVector(s * (GmMezza + 20.f), 4600.f, Zd - Dz), 32.f); }
	for (int32 s = -1; s <= 1; s += 2) Asta(GPali, FVector(s * (GmMezza + 20.f), 4600.f, Zd - 2040.f), FVector(s * (GmMezza + 20.f), 4600.f, Zd - 40.f), 40.f);   // montanti contro la roccia
	// 4) parapetti: paletti ogni 2 m, corrimano e corrente a metà (aperti davanti alla gabbia)
	for (int32 s = -1; s <= 1; s += 2) { const float X = s * (GmMezza - 8.f);
		for (float Y = 4480.f; Y <= GmY1 - 10.f; Y += 200.f) Box(GTravi, FVector(X, Y, Zd + 55.f), FVector(12.f, 12.f, 110.f));
		Box(GTravi, FVector(X, (4480.f + GmY1) * 0.5f, Zd + 108.f), FVector(10.f, GmY1 - 4480.f, 9.f), FRotator(0.f, 0.f, 0.f));
		Box(GTravi, FVector(X, (4480.f + GmY1) * 0.5f, Zd + 55.f), FVector(6.f, GmY1 - 4480.f, 7.f)); }
	// 5) il portale in fondo: due montanti alti 9 m, la trave in alto, il braccio che sporge sul vuoto con le sue saette
	const float Yp = GmY1 - 80.f, Hp = 900.f;
	for (int32 s = -1; s <= 1; s += 2) { Box(GTravi, FVector(s * (GmMezza - 20.f), Yp, Zd + Hp * 0.5f), FVector(34.f, 34.f, Hp));
		Asta(GPali, FVector(s * (GmMezza - 20.f), Yp - 420.f, Zd + 10.f), FVector(s * (GmMezza - 20.f), Yp, Zd + Hp * 0.6f), 22.f); }   // saette all'indietro
	Box(GTravi, FVector(0.f, Yp, Zd + Hp - 15.f), FVector(GmMezza * 2.f + 60.f, 36.f, 36.f));
	for (int32 s = -1; s <= 1; s += 2) { Box(GTravi, FVector(s * 40.f, (Yp + GmGabbiaY + 60.f) * 0.5f, Zd + Hp + 20.f), FVector(26.f, GmGabbiaY + 60.f - Yp + 60.f, 34.f));   // il braccio (due travi gemelle)
		Asta(GPali, FVector(s * 40.f, Yp + 10.f, Zd + Hp - 280.f), FVector(s * 40.f, GmGabbiaY - 40.f, Zd + Hp), 18.f); }
	// carrucola e catene fino alla gabbia; la catena di manovra torna al verricello
	const FVector Puleggia(0.f, GmGabbiaY, Zd + Hp - 10.f);
	GFerro->AddInstance(FTransform(FRotator(0.f, 0.f, 90.f), Puleggia, FVector(0.9f, 0.9f, 0.16f)), true);
	const float Zg = Zd + 4.f, Hg = 250.f;   // la gabbia attraccata a filo del pontile
	for (int32 s = -1; s <= 1; s += 2) Asta(GFerro, Puleggia + FVector(s * 30.f, 0.f, -40.f), FVector(s * 70.f, GmGabbiaY, Zg + Hg + 30.f), 4.f);
	const FVector Verricello(0.f, GmY1 - 330.f, Zd + 70.f);
	Asta(GFerro, Puleggia + FVector(0.f, -40.f, -10.f), Verricello + FVector(0.f, 0.f, 30.f), 4.f);
	GPali->AddInstance(FTransform(FRotator(0.f, 0.f, 90.f), Verricello, FVector(0.8f, 0.8f, 1.6f)), true);   // il tamburo
	for (int32 s = -1; s <= 1; s += 2) { Box(GTravi, Verricello + FVector(s * 95.f, 0.f, -35.f), FVector(14.f, 70.f, 80.f));
		GFerro->AddInstance(FTransform(FRotator(0.f, 0.f, 90.f), Verricello + FVector(s * 108.f, 0.f, 0.f), FVector(0.95f, 0.95f, 0.05f)), true);   // ruote dentate
		Asta(GFerro, Verricello + FVector(s * 115.f, 0.f, 0.f), Verricello + FVector(s * 135.f, 0.f, 40.f), 5.f); }   // manovelle
	// la gabbia: pianale, montanti, cerchiature, sbarre su tre lati (aperta verso il pontile), tetto
	{ const float Lg = 110.f; const FVector Cg(0.f, GmGabbiaY, Zg);
	  Box(GAssi, Cg + FVector(0.f, 0.f, -4.f), FVector(Lg * 2.f, Lg * 2.f, 8.f));
	  Box(GFerroB, Cg + FVector(0.f, 0.f, Hg), FVector(Lg * 2.f + 10.f, Lg * 2.f + 10.f, 6.f));
	  for (int32 c = 0; c < 4; c++) { const FVector Cc = Cg + FVector((c & 1) ? Lg : -Lg, (c & 2) ? Lg : -Lg, 0.f); Asta(GFerro, Cc, Cc + FVector(0.f, 0.f, Hg), 7.f); }
	  for (float Hh : { 4.f, 110.f, Hg - 4.f }) {   /* cerchiature: ovest, est, nord sempre; sud (verso il pontile) solo in alto */
		Asta(GFerro, Cg + FVector(-Lg, -Lg, Hh), Cg + FVector(-Lg, Lg, Hh), 4.f); Asta(GFerro, Cg + FVector(Lg, -Lg, Hh), Cg + FVector(Lg, Lg, Hh), 4.f); Asta(GFerro, Cg + FVector(-Lg, Lg, Hh), Cg + FVector(Lg, Lg, Hh), 4.f);
		if (Hh > Hg - 10.f) Asta(GFerro, Cg + FVector(-Lg, -Lg, Hh), Cg + FVector(Lg, -Lg, Hh), 4.f); }
	  for (int32 b = 1; b < 7; b++) { const float t = -Lg + b * (2.f * Lg / 7.f);
		Asta(GFerro, Cg + FVector(-Lg, t, 0.f), Cg + FVector(-Lg, t, Hg), 2.5f); Asta(GFerro, Cg + FVector(Lg, t, 0.f), Cg + FVector(Lg, t, Hg), 2.5f); Asta(GFerro, Cg + FVector(t, Lg, 0.f), Cg + FVector(t, Lg, Hg), 2.5f); } }
	// cavi guida che scendono nel buio (60 m) ai lati della gabbia
	for (int32 s = -1; s <= 1; s += 2) Asta(GFerro, FVector(s * 160.f, GmGabbiaY, Zd + Hp - 30.f), FVector(s * 160.f, GmGabbiaY, Zd - 6000.f), 3.f);
	// 6) stendardi della Gilda appesi alla trave del portale e due lanterne con la luce calda
	for (int32 s = -1; s <= 1; s += 2) { Box(GStoffa, FVector(s * 150.f, Yp - 22.f, Zd + Hp - 190.f), FVector(95.f, 3.f, 320.f)); Box(GTravi, FVector(s * 150.f, Yp - 22.f, Zd + Hp - 30.f), FVector(110.f, 6.f, 6.f)); }
	if (UStaticMesh* Lan = GolaMeshPH(TEXT("wooden_lantern_01"))) {
		for (float Y : { 4700.f, 5700.f, 6700.f }) for (int32 s = -1; s <= 1; s += 2) {
			AStaticMeshActor* L = W->SpawnActor<AStaticMeshActor>(FVector(s * (GmMezza - 8.f), Y, Zd + 116.f), FRotator::ZeroRotator); if (!L) continue;
			L->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable); L->GetStaticMeshComponent()->SetStaticMesh(Lan); L->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); L->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(L); }
		for (float Y : { 5200.f, GmY1 - 150.f }) { UPointLightComponent* Lp = NewObject<UPointLightComponent>(Host); Lp->SetupAttachment(Rt); Lp->RegisterComponent();
			Lp->SetWorldLocation(FVector(0.f, Y, Zd + 260.f)); Lp->SetIntensity(1800.f); Lp->SetAttenuationRadius(1100.f); Lp->SetLightColor(FLinearColor(1.f, 0.62f, 0.32f)); Lp->SetCastShadows(false); } }
	// 7) il banco del registro della Gilda all'attacco del pontile
	auto Arredo = [&](const TCHAR* Id, FVector P, float Yaw, bool bCol) { if (UStaticMesh* M = GolaMeshPH(Id)) if (AStaticMeshActor* A = W->SpawnActor<AStaticMeshActor>(P, FRotator(0.f, Yaw, 0.f))) {
		UStaticMeshComponent* C = A->GetStaticMeshComponent(); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(M); C->SetCollisionEnabled(bCol ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision); A->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(A); } };
	auto Zt = [](float X, float Y) { return GolaTerrenoAltezza(X, Y); };
	Arredo(TEXT("WoodenTable_01"), FVector(470.f, 3950.f, Zt(470.f, 3950.f)), 90.f, true);
	Arredo(TEXT("painted_wooden_chair_01"), FVector(560.f, 3950.f, Zt(560.f, 3950.f)), 270.f, true);
	Arredo(TEXT("book_encyclopedia_set_01"), FVector(470.f, 3950.f, Zt(470.f, 3950.f) + 78.f), 10.f, false);
	Arredo(TEXT("wooden_candlestick"), FVector(450.f, 3905.f, Zt(450.f, 3905.f) + 78.f), 0.f, false);
	Arredo(TEXT("wine_barrel_01"), FVector(-480.f, 3900.f, Zt(-480.f, 3900.f)), 0.f, true);
	Arredo(TEXT("wooden_crate_01"), FVector(-470.f, 4080.f, Zt(-470.f, 4080.f)), 20.f, true);
	Arredo(TEXT("wooden_crate_02"), FVector(-520.f, 4060.f, Zt(-520.f, 4060.f) + 60.f), 50.f, true);
	Arredo(TEXT("wicker_basket_01"), FVector(-380.f, 3980.f, Zt(-380.f, 3980.f)), 0.f, false);
	UE_LOG(LogTemp, Log, TEXT("[Gola] molo dei Discensori: pontile a %.0f, %d assi, gabbia a y %.0f"), Zd, GAssi->GetInstanceCount(), GmGabbiaY);
}

// (22 nov) LA BALZA DELLE CORDE — Brendon: "una sezione in cui la gente butta giù le corde per far risalire i Discensori; risalendo da una corda arrivi lì".
// Sull'orlo ovest della Gola (angolo 180, orlo a x = -6000): un terrapieno di assi con sei bracci di legno che sporgono sul vuoto, ognuno con la sua corda
// che scende nel buio; argani a mano, matasse di canapa, paletti d'ormeggio, panche dei calatori, una campana per i segnali e una tettoia.
// Chi risale con la corda dal piano 1 sbuca qui (GolaCordeArrivo), non più in piazza.
namespace { const FVector2D GcC(-6000.f, 10500.f); }   // il punto dell'orlo; verso terra è -X, verso il vuoto +X

FVector GolaCordeArrivo() { const float X = GcC.X - 450.f, Y = GcC.Y; return FVector(X, Y, GolaTerrenoAltezza(X, Y) + 120.f); }

void GolaCordeCostruisci(UWorld* W, TArray<AActor*>& FA)
{
	if (!W) return;
	static UStaticMesh* Cubo = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	static UStaticMesh* Cil = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (!Cubo || !Cil) return;
	UObject* Outer = W->GetWorldSettings();
	float Zd = -1e9f; for (float X = GcC.X - 700.f; X <= GcC.X + 100.f; X += 50.f) for (float Y = GcC.Y - 900.f; Y <= GcC.Y + 900.f; Y += 150.f) Zd = FMath::Max(Zd, GolaTerrenoAltezza(X, Y)); Zd += 10.f;
	AActor* Host = W->SpawnActor<AActor>(FVector(GcC.X, GcC.Y, Zd), FRotator::ZeroRotator); if (!Host) return;
	USceneComponent* Rt = NewObject<USceneComponent>(Host, TEXT("CordeRoot")); Host->SetRootComponent(Rt); Rt->RegisterComponent(); Host->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(Host);
	auto Gruppo = [&](UStaticMesh* M, UMaterialInterface* Mat, bool bCol) { UHierarchicalInstancedStaticMeshComponent* C = NewObject<UHierarchicalInstancedStaticMeshComponent>(Host); C->SetStaticMesh(M); C->SetupAttachment(Rt);
		if (Mat) C->SetMaterial(0, Mat); C->SetCollisionEnabled(bCol ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision); C->SetCanEverAffectNavigation(bCol); C->SetCastShadow(true); C->SetCullDistances(0, 40000); C->RegisterComponent(); return C; };
	UHierarchicalInstancedStaticMeshComponent* GAssi = Gruppo(Cubo, GcmPBR(Outer, TEXT("old_planks_02"), 160.f, FLinearColor(0.7f, 0.63f, 0.55f)), true);
	UHierarchicalInstancedStaticMeshComponent* GTravi = Gruppo(Cubo, GcmPBR(Outer, TEXT("medieval_wood"), 140.f, FLinearColor(0.5f, 0.43f, 0.36f)), true);
	UHierarchicalInstancedStaticMeshComponent* GPali = Gruppo(Cil, GcmPBR(Outer, TEXT("medieval_wood"), 140.f, FLinearColor(0.46f, 0.4f, 0.34f)), true);
	UHierarchicalInstancedStaticMeshComponent* GCanapa = Gruppo(Cil, GcmPBR(Outer, TEXT("reed_roof_04"), 40.f, FLinearColor(0.8f, 0.68f, 0.48f)), false);
	UHierarchicalInstancedStaticMeshComponent* GTetto = Gruppo(Cubo, GcmPBR(Outer, TEXT("roof_planks"), 200.f, FLinearColor(0.55f, 0.5f, 0.44f)), true);
	auto Box = [&](UHierarchicalInstancedStaticMeshComponent* G, FVector C, FVector Cm, FRotator Rr = FRotator::ZeroRotator) { G->AddInstance(FTransform(Rr, C, Cm / 100.f), true); };
	auto Asta = [&](UHierarchicalInstancedStaticMeshComponent* G, FVector A, FVector B, float Diam) { const FVector D = B - A; const float L = D.Size(); if (L < 1.f) return;
		G->AddInstance(FTransform(FQuat::FindBetweenNormals(FVector::UpVector, D / L), (A + B) * 0.5f, FVector(Diam / 100.f, Diam / 100.f, L / 100.f)), true); };
	FRandomStream R(9091);
	// 1) il terrapieno: assi lungo l'orlo (18 m x 7,5 m) che sporgono di 1,5 m sul vuoto, su travi e puntoni
	const float X0 = GcC.X - 600.f, X1 = GcC.X + 150.f, Ya = GcC.Y - 900.f, Yb = GcC.Y + 900.f;
	for (float Y = Ya + 12.f; Y < Yb; Y += 26.f) Box(GAssi, FVector((X0 + X1) * 0.5f + R.FRandRange(-5.f, 5.f), Y, Zd + R.FRandRange(-1.f, 1.f)), FVector(X1 - X0 + R.FRandRange(-8.f, 8.f), 24.f, 5.f), FRotator(0.f, R.FRandRange(-0.7f, 0.7f), 0.f));
	for (float X : { X0 + 40.f, (X0 + X1) * 0.5f, X1 - 30.f }) Box(GTravi, FVector(X, GcC.Y, Zd - 25.f), FVector(26.f, Yb - Ya, 38.f));
	for (float Y = Ya + 100.f; Y < Yb; Y += 400.f) Asta(GPali, FVector(X1 - 30.f, Y, Zd - 40.f), FVector(GcC.X + 160.f, Y, Zd - 700.f), 28.f);
	// 2) sei bracci sul vuoto: montante, braccio, saetta, carrucola, la corda che scende nel buio (80 m) e l'argano a mano dietro
	for (int32 k = 0; k < 6; k++) { const float Y = Ya + 150.f + k * 300.f; const float Lb = 520.f + (k % 2) * 90.f;
		Box(GTravi, FVector(X1 - 140.f, Y, Zd + 170.f), FVector(24.f, 24.f, 340.f));
		Box(GTravi, FVector(X1 - 140.f + Lb * 0.5f, Y, Zd + 330.f), FVector(Lb, 20.f, 22.f));
		Asta(GPali, FVector(X1 - 140.f, Y, Zd + 140.f), FVector(X1 - 140.f + Lb * 0.45f, Y, Zd + 320.f), 14.f);
		const FVector Pul(X1 - 140.f + Lb - 20.f, Y, Zd + 300.f);
		GPali->AddInstance(FTransform(FRotator(0.f, 0.f, 90.f), Pul, FVector(0.4f, 0.4f, 0.1f)), true);
		const bool bTesa = k != 2;   // una corda è appena stata tirata su: la matassa è sul pontile
		if (bTesa) Asta(GCanapa, Pul + FVector(0.f, 0.f, -18.f), Pul + FVector(R.FRandRange(-40.f, 40.f), R.FRandRange(-30.f, 30.f), -8000.f), 4.5f);
		const FVector Arg(X1 - 330.f, Y, Zd + 70.f);   // l'argano: tamburo con la canapa avvolta, due fiancate, la manovella
		GCanapa->AddInstance(FTransform(FRotator(0.f, 0.f, 90.f), Arg, FVector(0.62f, 0.62f, 0.9f)), true);
		for (int32 s = -1; s <= 1; s += 2) Box(GTravi, Arg + FVector(0.f, s * 52.f, -30.f), FVector(70.f, 12.f, 90.f));
		Asta(GPali, Arg + FVector(0.f, 60.f, 0.f), Arg + FVector(-35.f, 75.f, 30.f), 5.f);
		Asta(GCanapa, Arg + FVector(25.f, 0.f, 25.f), Pul + FVector(-10.f, 0.f, 10.f), 4.f);
		if (!bTesa) for (int32 g = 0; g < 4; g++) GCanapa->AddInstance(FTransform(FRotator::ZeroRotator, FVector(X1 - 230.f, Y + 60.f, Zd + 6.f + g * 7.f), FVector(0.9f - g * 0.12f, 0.9f - g * 0.12f, 0.07f)), true);
	}
	// 3) parapetto basso sull'orlo, paletti d'ormeggio verso terra
	for (float Y = Ya; Y <= Yb; Y += 150.f) Box(GTravi, FVector(X1 - 10.f, Y, Zd + 45.f), FVector(12.f, 12.f, 90.f));
	Box(GTravi, FVector(X1 - 10.f, GcC.Y, Zd + 88.f), FVector(9.f, Yb - Ya, 8.f));
	for (int32 k = 0; k < 7; k++) Asta(GPali, FVector(X0 - 60.f, Ya + 100.f + k * 270.f, Zd - 40.f), FVector(X0 - 60.f, Ya + 100.f + k * 270.f, Zd + 70.f), 22.f);
	// 4) la tettoia dei calatori, le panche, la campana dei segnali
	{ const float Xt = X0 + 110.f, Yt = GcC.Y + 520.f;
	  for (int32 c = 0; c < 4; c++) Box(GTravi, FVector(Xt + ((c & 1) ? 160.f : -160.f), Yt + ((c & 2) ? 220.f : -220.f), Zd + ((c & 1) ? 120.f : 150.f)), FVector(16.f, 16.f, (c & 1) ? 240.f : 300.f));
	  Box(GTetto, FVector(Xt, Yt, Zd + 285.f), FVector(400.f, 520.f, 8.f), FRotator(-8.f, 0.f, 0.f)); }
	for (int32 b = 0; b < 2; b++) Box(GTravi, FVector(X0 + 90.f, GcC.Y - 500.f + b * 260.f, Zd + 42.f), FVector(40.f, 200.f, 8.f));
	{ const FVector Cb(X0 + 40.f, GcC.Y - 820.f, Zd);
	  Box(GTravi, Cb + FVector(0.f, -70.f, 150.f), FVector(16.f, 16.f, 300.f)); Box(GTravi, Cb + FVector(0.f, 70.f, 150.f), FVector(16.f, 16.f, 300.f)); Box(GTravi, Cb + FVector(0.f, 0.f, 295.f), FVector(20.f, 170.f, 18.f));
	  if (UStaticMesh* Camp = GolaMeshPH(TEXT("brass_pot_01"))) if (AStaticMeshActor* A = W->SpawnActor<AStaticMeshActor>(Cb + FVector(0.f, 0.f, 230.f), FRotator(180.f, 0.f, 0.f))) {   // la campana: un paiolo d'ottone rovesciato
		A->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable); A->GetStaticMeshComponent()->SetStaticMesh(Camp); A->SetActorScale3D(FVector(1.6f)); A->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); A->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(A); } }
	// 5) arredo e una luce calda sotto la tettoia
	auto Arredo = [&](const TCHAR* Id, FVector P, float Yaw) { if (UStaticMesh* M = GolaMeshPH(Id)) if (AStaticMeshActor* A = W->SpawnActor<AStaticMeshActor>(P, FRotator(0.f, Yaw, 0.f))) {
		UStaticMeshComponent* C = A->GetStaticMeshComponent(); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(M); C->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics); A->Tags.Add(TEXT("GolaNoTerreno")); FA.Add(A); } };
	Arredo(TEXT("wooden_bucket_01"), FVector(X0 + 160.f, GcC.Y - 300.f, Zd + 3.f), 0.f); Arredo(TEXT("wicker_basket_01"), FVector(X0 + 200.f, GcC.Y + 260.f, Zd + 3.f), 30.f);
	Arredo(TEXT("Barrel_01"), FVector(X0 + 60.f, GcC.Y + 760.f, Zd + 3.f), 0.f); Arredo(TEXT("wooden_crate_01"), FVector(X0 + 80.f, GcC.Y - 640.f, Zd + 3.f), 15.f);
	Arredo(TEXT("Lantern_01"), FVector(X0 + 110.f, GcC.Y + 520.f, Zd + 230.f), 0.f);
	{ UPointLightComponent* Lp = NewObject<UPointLightComponent>(Host); Lp->SetupAttachment(Rt); Lp->RegisterComponent(); Lp->SetWorldLocation(FVector(X0 + 110.f, GcC.Y + 520.f, Zd + 210.f));
	  Lp->SetIntensity(1500.f); Lp->SetAttenuationRadius(1000.f); Lp->SetLightColor(FLinearColor(1.f, 0.62f, 0.32f)); Lp->SetCastShadows(false); }
	UE_LOG(LogTemp, Log, TEXT("[Gola] balza delle corde: a %.0f, %d assi"), Zd, GAssi->GetInstanceCount());
}
