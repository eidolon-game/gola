// IL RAMPINO (15 nov) — Brendon: "una specie di corda/rampino che ti permette di andare in aree che normalmente non sarebbe possibile visitare senza combinare
// rampino con corrente ascensionale"; "integrarlo nel gameplay come elemento per scalare o andare in aree".
// PUNTI D'AGGANCIO: anelli di ferro con una luce d'ambra, piantati nella roccia. Guardane uno entro 16 m (e con la vista libera): si illumina;
// [Y] o la rotella del mouse lancia il rampino e la corda ti tira fin lì (si atterra sul punto d'arrivo dell'anello).
// AREE SEGRETE: certi anelli sono troppo alti per raggiungerli da terra: ci arrivi solo facendoti alzare prima da una corrente ascensionale.
// Uso: GolaAncoraAggiungi(World, FloorActors, Anello, Arrivo); GolaRampinoTick(World, Dt) a ogni fotogramma; GolaRampinoPulisci() a ogni piano.
#include "CoreMinimal.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GolaCharacter.h"
#include "GolaGameMode.h"
#include "GolaAudio.h"

namespace {
struct FGrAncora { FVector Pos, Arrivo; TWeakObjectPtr<AStaticMeshActor> Luce; TWeakObjectPtr<UMaterialInstanceDynamic> Md; };
TArray<FGrAncora> GrAncore; int32 GrMira = -1; int32 GrTiro = -1; float GrTiroT = 0.f; TWeakObjectPtr<AStaticMeshActor> GrCorda;
const float GrPortata = 1600.f;
}

void GolaRampinoPulisci() { GrAncore.Reset(); GrMira = GrTiro = -1; GrCorda = nullptr; }

void GolaAncoraAggiungi(UWorld* W, TArray<AActor*>& FA, const FVector& Anello, const FVector& Arrivo)
{
	if (!W) return;
	static UStaticMesh* Sfera = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")); if (Sfera && !Sfera->IsRooted()) Sfera->AddToRoot();   /* (15 nov) senza radice il GC la liberava al cambio di piano: crash in GfPezzo */
	static UStaticMesh* Cil = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")); if (Cil && !Cil->IsRooted()) Cil->AddToRoot();   /* (15 nov) senza radice il GC la liberava al cambio di piano: crash in GfPezzo */
	static UMaterialInterface* Bagliore = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/LaGola/VFX/M_VFX_Additivo.M_VFX_Additivo")); if (Bagliore && !Bagliore->IsRooted()) Bagliore->AddToRoot();   /* (15 nov) senza radice il GC la liberava al cambio di piano: crash in GfPezzo */
	FGrAncora A; A.Pos = Anello; A.Arrivo = Arrivo;
	if (Cil) if (AStaticMeshActor* F = W->SpawnActor<AStaticMeshActor>(Anello, FRotator(90.f, 0.f, 0.f))) {   // l'anello di ferro (un disco scuro)
		F->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable); F->GetStaticMeshComponent()->SetStaticMesh(Cil); F->SetActorScale3D(FVector(0.5f, 0.5f, 0.08f));
		F->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); FA.Add(F); }
	if (Sfera && Bagliore) if (AStaticMeshActor* L = W->SpawnActor<AStaticMeshActor>(Anello, FRotator::ZeroRotator)) {   // la luce d'ambra che lo fa vedere da lontano
		L->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable); L->GetStaticMeshComponent()->SetStaticMesh(Sfera); L->SetActorScale3D(FVector(0.3f));
		L->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); L->GetStaticMeshComponent()->SetCastShadow(false);
		UMaterialInstanceDynamic* Md = UMaterialInstanceDynamic::Create(Bagliore, L); Md->SetVectorParameterValue(TEXT("Colore"), FLinearColor(1.f, 0.6f, 0.2f)); Md->SetScalarParameterValue(TEXT("Forza"), 1.5f);
		L->GetStaticMeshComponent()->SetMaterial(0, Md); A.Luce = L; A.Md = Md; FA.Add(L); }
	GrAncore.Add(A);
}

void GolaRampinoTick(UWorld* W, float Dt)
{
	if (!W || GrAncore.Num() == 0) return;
	AGolaCharacter* P = Cast<AGolaCharacter>(UGameplayStatics::GetPlayerPawn(W, 0)); APlayerController* PC = W->GetFirstPlayerController();
	AGolaGameMode* GM = Cast<AGolaGameMode>(UGameplayStatics::GetGameMode(W));
	if (!P || !PC || !PC->PlayerCameraManager || !GM) return;
	UCharacterMovementComponent* M = P->GetCharacterMovement();
	const float T = W->GetTimeSeconds();
	// TIRO in corso: la corda ti porta all'anello
	if (GrTiro >= 0 && GrAncore.IsValidIndex(GrTiro)) {
		GrTiroT += Dt; const FGrAncora& A = GrAncore[GrTiro]; const FVector L = P->GetActorLocation(); const FVector D = A.Arrivo + FVector(0, 0, 100.f) - L;
		if (D.Size() < 140.f || GrTiroT > 3.f) { GrTiro = -1; M->SetMovementMode(MOVE_Falling); M->Velocity = FVector(0, 0, 150.f); if (AStaticMeshActor* C = GrCorda.Get()) C->SetActorHiddenInGame(true); GolaSfx(P, TEXT("Porta"), L, 0.4f, 1.6f); }
		else { M->SetMovementMode(MOVE_Flying); M->Velocity = D.GetSafeNormal() * FMath::Min(2200.f, 600.f + GrTiroT * 3000.f);
			if (AStaticMeshActor* C = GrCorda.Get()) { const FVector H = L + FVector(0, 0, 60.f); const FVector Dc = A.Pos - H; C->SetActorHiddenInGame(false);
				C->SetActorLocationAndRotation(H + Dc * 0.5f, FRotationMatrix::MakeFromZ(Dc.GetSafeNormal()).Rotator()); C->SetActorScale3D(FVector(0.03f, 0.03f, Dc.Size() / 100.f)); } }
		return;
	}
	static float GrMiraT = 0.f; GrMiraT -= Dt; const bool bMiraOra = GrMiraT <= 0.f; if (bMiraOra) GrMiraT = 0.1f;   /* (15 nov) la mira si ricalcola 10 volte al secondo (raggi di controllo) */
	// MIRA: l'anello più centrato davanti alla camera, entro la portata e con la vista libera
	const FVector Cam = PC->PlayerCameraManager->GetCameraLocation(), Fw = PC->PlayerCameraManager->GetCameraRotation().Vector();
	int32 Best = bMiraOra ? -1 : GrMira; float BestS = 0.f; FCollisionQueryParams Q; Q.AddIgnoredActor(P);
	if (bMiraOra) for (int32 i = 0; i < GrAncore.Num(); i++) {
		const FGrAncora& A = GrAncore[i]; const float Dp = FVector::Dist(A.Pos, P->GetActorLocation()); if (Dp > GrPortata) continue;
		const float Dot = FVector::DotProduct((A.Pos - Cam).GetSafeNormal(), Fw); if (Dot < 0.88f || Dot <= BestS) continue;
		FHitResult H; if (W->LineTraceSingleByChannel(H, P->GetActorLocation() + FVector(0, 0, 60.f), A.Pos, ECC_Visibility, Q) && FVector::Dist(H.ImpactPoint, A.Pos) > 120.f) continue;
		Best = i; BestS = Dot;
	}
	for (int32 i = 0; i < GrAncore.Num(); i++) if (UMaterialInstanceDynamic* Md = GrAncore[i].Md.Get()) Md->SetScalarParameterValue(TEXT("Forza"), i == Best ? 4.f + 1.5f * FMath::Sin(T * 10.f) : 1.5f);
	if (Best != GrMira && Best >= 0) P->Say(TEXT("[Y / rotella] Rampino"));
	GrMira = Best;
	if (Best >= 0 && GM->MenuKind == 0 && !GM->InDialogue() && (PC->WasInputKeyJustPressed(EKeys::Y) || PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton))) {
		GrTiro = Best; GrTiroT = 0.f; GolaSfx(P, TEXT("Colpo_Metallo"), P->GetActorLocation(), 0.5f, 1.4f);
		if (!GrCorda.IsValid()) { static UStaticMesh* Cil = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")); if (Cil && !Cil->IsRooted()) Cil->AddToRoot();   /* (15 nov) senza radice il GC la liberava al cambio di piano: crash in GfPezzo */
			if (AStaticMeshActor* C = W->SpawnActor<AStaticMeshActor>(P->GetActorLocation(), FRotator::ZeroRotator)) { C->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable); C->GetStaticMeshComponent()->SetStaticMesh(Cil);
				C->GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->GetStaticMeshComponent()->SetCastShadow(false); GrCorda = C; } }
	}
}

// per il collaudo: tira il giocatore verso l'anello più vicino (senza mira) e dice dove deve arrivare
bool GolaRampinoProva(AGolaCharacter* P, FVector& Arrivo)
{
	if (!P || GrAncore.Num() == 0) return false; int32 Best = -1; float Bd = 1e18f;
	for (int32 i = 0; i < GrAncore.Num(); i++) { const float D2 = FVector::DistSquared(GrAncore[i].Pos, P->GetActorLocation()); if (D2 < Bd) { Bd = D2; Best = i; } }
	const FVector Dir = (GrAncore[Best].Pos - P->GetActorLocation()).GetSafeNormal();
	P->SetActorLocation(GrAncore[Best].Pos - Dir * 900.f, false, nullptr, ETeleportType::TeleportPhysics);   // a 9 m dall'anello, sulla sua linea
	GrTiro = Best; GrTiroT = 0.f; Arrivo = GrAncore[Best].Arrivo; return true;
}
int32 GolaRampinoAncore() { return GrAncore.Num(); }
