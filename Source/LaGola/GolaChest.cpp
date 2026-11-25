#include "GolaChest.h"
#include "GolaCharacter.h"
#include "GolaFoe.h"
#include "GolaGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "GolaAudio.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
AGolaChest::AGolaChest() {
	static ConstructorHelpers::FObjectFinder<UStaticMesh> C(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> M(TEXT("/Game/LaGola/M_Gola.M_Gola"));
	Box = CreateDefaultSubobject<UStaticMeshComponent>("Box"); RootComponent = Box; Box->SetStaticMesh(C.Object);
	Lid = CreateDefaultSubobject<UStaticMeshComponent>("Lid"); Lid->SetupAttachment(Box); Lid->SetStaticMesh(C.Object); Lid->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (M.Succeeded()) { Box->SetMaterial(0, M.Object); Lid->SetMaterial(0, M.Object); }
}
void AGolaChest::Setup(bool bInBig, int32 InFloor, bool bForceKey) {
	bBig = bInBig; Floor = InFloor;
	// casse modellate in Blender (Content_Raw/Env -> /Game/LaGola/Env/SM_Cassa_Grande / SM_Cassa_Piccola): materiali e proporzioni loro
	const TCHAR* CN = bInBig ? TEXT("Cassa_Grande") : TEXT("Cassa_Piccola");
	UStaticMesh* SM = LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/LaGola/Env/SM_%s.SM_%s"), CN, CN));
	if (!SM) SM = GolaMesh(CN);
	if (SM) { Box->SetStaticMesh(SM); Box->EmptyOverrideMaterials(); Box->SetRelativeScale3D(FVector(1.f)); Lid->SetVisibility(false); AddActorWorldOffset(FVector(0, 0, -(bInBig ? 40.f : 30.f) - SM->GetBoundingBox().Min.Z)); }   /* (25 nov) nasceva 30-40 cm sopra il suolo, come il vecchio cubo: le casse galleggiavano */
	else {
		const float S = bBig ? 1.1f : 0.6f; Box->SetRelativeScale3D(FVector(S, S * 0.7f, S * 0.6f)); Lid->SetRelativeLocation(FVector(0, 0, 55)); Lid->SetRelativeScale3D(FVector(1.02f, 1.02f, 0.25f));
		const FLinearColor Col = bBig ? FLinearColor(0.45f, 0.28f, 0.1f) : FLinearColor(0.55f, 0.45f, 0.2f);
		if (auto* MID = Box->CreateAndSetMaterialInstanceDynamic(0)) MID->SetVectorParameterValue("Color", Col);
		if (auto* MID = Lid->CreateAndSetMaterialInstanceDynamic(0)) MID->SetVectorParameterValue("Color", Col * 0.7f);
	}
	if (bForceKey) { Content = EChestContent::Key; return; }
	if (!bBig) { Content = FMath::FRand() < 0.6f ? EChestContent::Materials : EChestContent::Item; return; }
	const float r = FMath::FRand(); Content = r < 0.35f ? EChestContent::Item : r < 0.55f ? EChestContent::Materials : r < 0.78f ? EChestContent::Mimic : EChestContent::Trap;
}
FString AGolaChest::Describe() const { return bBig ? TEXT("Cassa grande — [E] apri  [LMB] colpisci  [Spazio] calcia") : TEXT("Forziere piccolo — [E] apri"); }
void AGolaChest::Open(AGolaCharacter* P, int32 Mode) {
	if (bOpened) return; bOpened = true; GolaSfx(this, TEXT("Cassa"), GetActorLocation(), 0.9f); Lid->SetRelativeLocation(FVector(-40, 0, 80)); Lid->SetRelativeRotation(FRotator(0, 0, 70));
	AGolaGameMode* GM = Cast<AGolaGameMode>(UGameplayStatics::GetGameMode(this));
	if (GM && Content != EChestContent::Mimic) GM->DropCoins(GetActorLocation() + FVector(0, 0, 60), FMath::RandRange(3, 8) + Floor * 2 + (bBig ? 10 : 0));   // ogni cassa ha anche qualche moneta
	switch (Content) {
		case EChestContent::Key: P->bHasFloorKey = true; GM->Msg(TEXT("Hai trovato la CHIAVE DEL PIANO. Le scale ora si aprono.")); break;
		case EChestContent::Materials: { const int32 n = FMath::RandRange(1, 3); GM->Materials.FindOrAdd(TEXT("Sale nero")) += n; GM->Msg(FString::Printf(TEXT("+%d materiali"), n)); break; }
		case EChestContent::Item:
			if (Mode == 1 && FMath::FRand() < 0.35f) { GM->Msg(TEXT("Colpendola hai rotto quello che c'era dentro.")); break; }
			// LE CASSE GRANDI a volte custodiscono un'arma del catalogo: livello 1 di solito, 2 o 3 raramente (mai il 4: quello si ottiene solo evolvendo)
			if (bBig && FMath::FRand() < 0.4f && P->Armi.Num() < 30) {
				const float Rl = FMath::FRand(); const int32 Liv = Rl < 0.04f ? 3 : Rl < 0.16f ? 2 : 1; TArray<const FGolaArmaDef*> Cand;
				for (const FGolaArmaDef& D : FGolaGear::Armi()) if (D.bCatalogo && D.Livello == Liv && D.PianoMin <= Floor && D.PianoMin >= Floor - 25) Cand.Add(&D);
				if (Cand.Num()) { const FGolaArmaDef* D = Cand[FMath::RandRange(0, Cand.Num() - 1)]; P->Armi.Add(FGolaGear::Nuova(D->Nome));
					GM->Msg(FString::Printf(TEXT("Nella cassa: %s%s."), *D->Nome, D->Etichetta.IsEmpty() ? TEXT("") : *FString::Printf(TEXT(" (%s)"), *D->Etichetta))); break; } }
			if (FMath::FRand() < 0.45f && P->AcquaBenedetta < 5) { P->AcquaBenedetta++; GM->Msg(TEXT("Acqua benedetta trovata (bevi con J)")); } else { P->Potions++; GM->Msg(TEXT("Erba amara trovata (usa con H)")); } break;
		case EChestContent::Mimic: {
			if (Mode == 1) { GM->Msg(TEXT("Era un MIMIC! Il colpo l'ha stordito.")); }
			else if (Mode == 2) { GM->Msg(TEXT("Era un MIMIC! Calciandola l'hai svegliato da lontano.")); }
			else { P->ReceiveHit(nullptr, FGolaAttackDef{}, GetActorLocation()); P->HP -= 15; GM->Msg(TEXT("MIMIC! Ti ha morso.")); }
			AGolaFoe* F = GetWorld()->SpawnActorDeferred<AGolaFoe>(AGolaFoe::StaticClass(), FTransform(GetActorLocation() + FVector(0,0,100)));
			FGolaMobDef M = GM->Mobs[FMath::Min(2, GM->Mobs.Num()-1)]; M.Name = TEXT("Mimic"); M.Tint = FLinearColor(0.5f,0.3f,0.1f); M.HP *= 2.5f; M.XP *= 3; F->Init(M, Floor, false); F->FinishSpawning(FTransform(GetActorLocation() + FVector(0,0,100))); F->Aware = EGolaAware::Allerta; F->LastKnown = P->GetActorLocation(); F->Suspicion = 1.f;
			if (Mode == 1) F->Stagger(2.f); Destroy(); break; }
		case EChestContent::Trap:
			if (Mode == 0) { P->HP -= 20; P->AddVuoto(10); GM->Msg(TEXT("TRAPPOLA: gas di cenere. Il Vuoto sale.")); }
			else GM->Msg(TEXT("Era una trappola: scattata a vuoto. Dentro, niente."));
			break;
	}
}
