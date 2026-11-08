// LA GOLA — la vita dei padroni (regole di Brendon, 8 novembre 2026)
// - Restano nella tana finché nel loro blocco non hai ucciso quanti mostri ci sono, in media, in 12 piani (SogliaCaccia).
// - Al SESTO piano del loro blocco (6, 16, 26...) compaiono due volte: la prima è fissa (la prima volta che ci arrivi), la seconda a caso.
// - Dopo la soglia fanno UNA caccia sul tuo piano; se non li uccidi tornano nella tana e ci restano (WorldTick, GolaGameMode.cpp).
// - Tre evoluzioni possibili (i REQUISITI): una mentre vagano (AddEvo), due nella tana: mangiando mostri, e mangiando i CRISTALLI DI
//   MINERALE della tana, che danno il loro elemento (mai Sacro né Vuoto) e il colore, più sempre il Sacro. Gli umani divorati danno il Vuoto.
// - L'evoluzione SI VEDE IN COMBATTIMENTO: il padrone ha 2 barre; quando la prima finisce e ha un'evoluzione pronta parte la cutscene e
//   si rialza evoluto (barra 2); a metà della barra 2, se ne ha un'altra pronta, la fase 3. La volta dopo riparte dall'ultima forma vista.
// - Niente caccia né sesto piano per Erebo e Nyx (blocco 91-100).
#include "GolaGameMode.h"
#include "GolaCharacter.h"
#include "GolaFoe.h"
#include "GolaGear.h"
#include "GolaAudio.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "TimerManager.h"

namespace {
	const TCHAR* GEpitetiMostri[5] = { TEXT("l'Ingordo"), TEXT("il Satollo"), TEXT("dalle Mille Bocche"), TEXT("Mai Sazio"), TEXT("Gonfio di Carne") };
	const TCHAR* SuffissoMinerale(int32 E) {
		switch (E) { case 0: return TEXT("di Brace"); case 1: return TEXT("di Brina"); case 2: return TEXT("del Tuono"); case 3: return TEXT("dei Venti");
			case 6: return TEXT("degli Abissi"); case 7: return TEXT("delle Spine"); default: return TEXT(""); } }
	void ApplicaMostri(AGolaFoe* F) { F->MaxHP *= 1.5f; F->HP = FMath::Min(F->MaxHP, F->HP * 1.5f); for (auto& A : F->Def.Attacks) A.Damage *= 1.3f; F->Def.Scale *= 1.1f; F->Def.Tint = F->Def.Tint * 0.7f; }
	void ApplicaMinerali(AGolaFoe* F, int32 E) { if (E < 0) return; F->ElemExtra |= (1u << E) | (1u << 4); F->Def.Tint = FGolaGear::ElemColore(E); for (auto& A : F->Def.Attacks) A.Damage *= 1.2f; F->MaxHP *= 1.2f; F->HP = FMath::Min(F->MaxHP, F->HP * 1.2f); }
}

int32 AGolaGameMode::BossElemMinerale(int32 B) { static const int32 Mins[6] = { 0, 1, 2, 3, 6, 7 }; return Mins[(FMath::Abs(B) * 5 + 2) % 6]; }   // Fuoco, Gelo, Tuono, Vento, Acqua, Erba: fisso per ogni tana

TArray<int32> AGolaGameMode::BossForme(int32 B) const {
	TArray<int32> L; if (!Brains.IsValidIndex(B)) return L; const FBossBrain& Br = Brains[B];
	if (Br.bEvolved) L.Add(1); if (Br.bEvoMostri) L.Add(2); if (Br.bEvoMinerali) L.Add(3); return L; }

FString AGolaGameMode::BossTitolo(int32 B) const {   // solo le forme che hai già visto
	if (!Brains.IsValidIndex(B)) return FString(); const FBossBrain& Br = Brains[B]; const TArray<int32> L = BossForme(B); FString T;
	for (int32 k = 0; k < FMath::Min(Br.StadioVisto, L.Num()); k++) { if (L[k] == 2) T += FString(TEXT(", ")) + GEpitetiMostri[FMath::Abs(B) % 5];
		if (L[k] == 3) T += FString(TEXT(" ")) + SuffissoMinerale(Br.ElemMin >= 0 ? Br.ElemMin : BossElemMinerale(B)); }
	if (Br.Umani >= 3) T += TEXT(", Divoratore di Uomini");
	return T;
}

static void GolaApplicaForma(AGolaGameMode* GM, AGolaFoe* F, int32 B, int32 Forma) {
	const FBossBrain& Br = GM->Brains[B];
	if (Forma == 1) F->Evolve(GM->Bosses[Br.Index]);   // nome evoluto del catalogo (Evolve fa già colonna d'ombra e cerchio runico)
	else if (Forma == 2) ApplicaMostri(F);
	else if (Forma == 3) ApplicaMinerali(F, Br.ElemMin >= 0 ? Br.ElemMin : AGolaGameMode::BossElemMinerale(B));
}

void AGolaGameMode::BossApplicaStadi(AGolaFoe* Foe, int32 B) {   // alla comparsa: le forme che hai già visto (la "fase 1" della volta dopo)
	if (!Foe || !Brains.IsValidIndex(B)) return; const FBossBrain& Br = Brains[B]; Foe->BrainIdx = B; Foe->Barra = 1; Foe->bMetaFatta = false;
	const TArray<int32> L = BossForme(B); bool bRifai = false;
	for (int32 k = 0; k < FMath::Min(Br.StadioVisto, L.Num()); k++) { GolaApplicaForma(this, Foe, B, L[k]); bRifai |= L[k] != 1; }
	Foe->HP = Foe->MaxHP;
	if (Br.Umani > 0) { Foe->ElemExtra |= 1u << 5; const float K = 1.f + 0.05f * FMath::Min(Br.Umani, 10); for (auto& A : Foe->Def.Attacks) A.Damage *= K; }   // più umani, più Vuoto
	Foe->BossTitolo = BossTitolo(B);
	if (bRifai) Foe->Ricostruisci();   // colore e taglia (fuori dal Tick del mostro)
}

void AGolaGameMode::BossFineBarra(AGolaFoe* F) {
	if (!F || F->bInEvoluzione) return; F->Barra = 2; F->bMetaFatta = false; const int32 B = F->BrainIdx;
	const TArray<int32> L = BossForme(B); const int32 Vis = Brains.IsValidIndex(B) ? Brains[B].StadioVisto : 0;
	if (Brains.IsValidIndex(B) && Vis < L.Num()) { BossTrasforma(F, L[Vis], true); return; }
	// niente di pronto: la seconda barra è la stessa forma, infuriata
	F->HP = F->MaxHP; F->Def.Speed *= 1.2f; for (auto& A : F->Def.Attacks) { A.Cooldown *= 0.75f; A.Windup *= 0.85f; }
	SpawnVFX(TEXT("Onda_Urto"), F->GetActorLocation() - FVector(0, 0, 80), FRotator::ZeroRotator, 0.5f, 6.f, 0.6f);
	Msg(FString::Printf(TEXT("%s non cade. Si rialza, infuriato: più veloce, più cattivo."), *F->BossName)); ShowArea(TEXT("SECONDA BARRA"), F->BossName + F->BossTitolo + TEXT(" — infuriato"));
}

void AGolaGameMode::BossMetaBarra(AGolaFoe* F) {
	if (!F || F->bInEvoluzione) return; const int32 B = F->BrainIdx; if (!Brains.IsValidIndex(B)) return;
	const TArray<int32> L = BossForme(B); const int32 Vis = Brains[B].StadioVisto;
	if (Vis < L.Num()) BossTrasforma(F, L[Vis], false);   // la fase 3: a metà della seconda barra
}

void AGolaGameMode::BossTrasforma(AGolaFoe* F, int32 Forma, bool bVitaPiena) {
	if (!F) return; F->bInEvoluzione = true; F->FormaInArrivo = Forma; F->bVitaPienaInArrivo = bVitaPiena; F->HP = FMath::Max(F->HP, 1.f);
	F->CustomTimeDilation = 0.f;   // fermo durante la trasformazione (e invulnerabile: Hurt lo salta)
	UGameplayStatics::SetGlobalTimeDilation(this, 0.3f);   // rallentatore per tutti
	const FVector Feet = F->GetActorLocation() - FVector(0, 0, 90.f * F->GetActorScale3D().Z);
	SpawnVFX(TEXT("Cerchio_Runico"), Feet + FVector(0, 0, 5), FRotator::ZeroRotator, 1.f, 3.5f, 1.2f, 90.f);
	SpawnVFX(TEXT("Colonna_Fuoco_Freddo"), Feet, FRotator::ZeroRotator, 1.f, 2.2f, 1.2f, 45.f, F);
	static const TCHAR* Righe[3] = { TEXT("Il corpo si spezza e si ricompone. Qualcosa di nuovo esce dalla carne vecchia."), TEXT("Le ossa scricchiolano, la pelle si apre: sta mangiando quello che ha mangiato."), TEXT("La luce dei cristalli gli corre sotto la pelle: brucia, e gli piace.") };
	Msg(FString::Printf(TEXT("%s — %s"), *F->BossName, Righe[FMath::Clamp(Forma - 1, 0, 2)]));
	GolaSfx2D(this, TEXT("Ruggito"), 1.f, 0.6f);
	TWeakObjectPtr<AGolaFoe> W = F; FTimerHandle Th;
	GetWorldTimerManager().SetTimer(Th, [this, W]() { if (AGolaFoe* X = W.Get()) BossFinisciEvoluzione(X); else UGameplayStatics::SetGlobalTimeDilation(this, 1.f); }, 0.85f, false);   // ~3 s reali col rallentatore
}

void AGolaGameMode::BossFinisciEvoluzione(AGolaFoe* F) {
	UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
	if (!F || !F->bInEvoluzione) return; const int32 B = F->BrainIdx;
	const float Fr = F->HP / FMath::Max(1.f, F->MaxHP);
	if (Brains.IsValidIndex(B)) { GolaApplicaForma(this, F, B, F->FormaInArrivo); Brains[B].StadioVisto++; F->BossTitolo = BossTitolo(B); }
	F->HP = F->bVitaPienaInArrivo ? F->MaxHP : FMath::Max(1.f, F->MaxHP * Fr);
	F->bInEvoluzione = false; F->CustomTimeDilation = 1.f; if (F->FormaInArrivo != 1) F->Ricostruisci();
	ShowArea(F->bVitaPienaInArrivo ? TEXT("FASE 2") : TEXT("FASE 3"), F->BossName + F->BossTitolo);
	BossBarName = F->BossName + F->BossTitolo;
}

void AGolaGameMode::BossEvolviTana(int32 B, bool bMinerali) {   // requisito raggiunto nella tana: lo vedrai evolvere in combattimento
	if (!Brains.IsValidIndex(B)) return; FBossBrain& Br = Brains[B];
	if (bMinerali) { if (Br.bEvoMinerali) return; Br.bEvoMinerali = true; Br.ElemMin = BossElemMinerale(B); Br.Cristalli = 0; }
	else { if (Br.bEvoMostri) return; Br.bEvoMostri = true; }
	const bool bQui = CurrentFloor >= Br.BlockMin() && CurrentFloor <= Br.BlockMax();
	if (bQui) Msg(bMinerali ? FString::Printf(TEXT("Dal fondo del blocco arriva un bagliore: %s ha divorato i cristalli della sua tana."), *Bosses[B].Name)
		: FString::Printf(TEXT("Il blocco è più silenzioso: %s ha mangiato i mostri attorno alla sua tana."), *Bosses[B].Name));
}

void AGolaGameMode::BossMangiaUmano(AGolaFoe* Boss) {
	if (!Boss) return;
	for (int32 b = 0; b < Brains.Num(); b++) if (Bosses[b].Name == Boss->BossName || Bosses[b].EvolvedName == Boss->BossName) {
		FBossBrain& Br = Brains[b]; Br.Umani++; Boss->ElemExtra |= 1u << 5; Boss->BossTitolo = BossTitolo(b);
		if (Br.Umani == 1 || Br.Umani == 3) Msg(FString::Printf(TEXT("%s divora un uomo. Il buio gli si attacca addosso: il suo Vuoto cresce."), *Boss->BossName));
		return; }
}

void AGolaGameMode::BossSestoPiano(int32 F) {
	for (int32 b = 0; b < Brains.Num(); b++) { FBossBrain& B = Brains[b];
		if (!B.bAlive || Bosses[b].bMini || B.LairFloor > 96 || F != B.SestoPiano()) continue;
		if (B.bInTana || B.bCaccia || B.bTraveling || B.bRoaming || B.Floor != B.LairFloor) continue;
		const bool bVa = B.Sesto == 0 || (B.Sesto == 1 && FMath::FRand() < 0.35f);   // la prima comparsa è sempre la stessa: la prima volta che arrivi qui
		if (!bVa) continue;
		B.Sesto++; B.Floor = F; B.bRoaming = true; B.RoamT = FMath::FRandRange(150.f, 210.f);   // lo spawn lo fa EnterFloor subito dopo (Brains con Floor == F)
		Msg(FString::Printf(TEXT("Il pavimento trema sotto i piedi. %s è salito fin qui, al sesto piano del suo blocco."), *Bosses[b].Name));
	}
}

void AGolaGameMode::BossTanaCristalli(int32 F) {
	if (F % 10 != 0) return; const int32 B = MajorBrainOf(F); if (B < 0 || !Brains[B].bAlive || Brains[B].bEvoMinerali || Brains[B].Cristalli <= 0) return;
	const int32 E = BossElemMinerale(B); const FLinearColor C = FGolaGear::ElemColore(E);
	int32 Messi = 0;
	for (int32 t = 0; t < 60 && Messi < Brains[B].Cristalli; t++) {
		const FIntPoint T = Lair + FIntPoint(FMath::RandRange(-4, 4), FMath::RandRange(-4, 4)); if (!Walk(T) || T == Lair) continue;
		AActor* X = Prop(CubeMesh, TileToWorld(T, 45.f), FVector(0.35f, 0.35f, 0.9f), C, false); if (!X) continue;
		X->SetActorRotation(FRotator(FMath::FRandRange(-15.f, 15.f), FMath::FRandRange(0.f, 360.f), FMath::FRandRange(-15.f, 15.f)));
		Interactables.Add({ X, FString::Printf(TEXT("cristallo:%d"), B), FString::Printf(TEXT("Cristallo di minerale %s — Raccogli (il padrone lo mangerebbe)"), FGolaGear::ElemNome(E)) });
		Messi++; }
}
