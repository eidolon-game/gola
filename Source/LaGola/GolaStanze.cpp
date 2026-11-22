// LA GOLA — STANZE FATTE A MANO (Brendon, 13 nov: "fai un elenco di stanze fatte a mano da incollare tra loro, così tante da sembrare
// sempre casuali: il dungeon deve sembrare vivo e mutare nel tempo").
// Le stanze stanno in Content_Raw\Dati\stanze.txt (si possono aggiungere senza ricompilare). Ognuna ha 8 varianti (4 rotazioni x specchio),
// e porta con sé i suoi arredi: forzieri, luci, altari, statue, macerie.
#include "GolaGameMode.h"
#include "GolaChest.h"
#include "Engine/PointLight.h"
#include "Components/PointLightComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

struct FGolaStanzaT { FString Nome; TArray<int32> Blocchi; TArray<FString> Righe; int32 W = 0, H = 0; };
static TArray<FGolaStanzaT> GStanze; static bool GStanzeLette = false;
struct FGolaStanzaArredo { FIntPoint T; TCHAR C; };
static TArray<FGolaStanzaArredo> GStanzeArredi;

static void GolaStanzeLeggi() {
	if (GStanzeLette) return; GStanzeLette = true;
	TArray<FString> L; if (!FFileHelper::LoadFileToStringArray(L, *(FPaths::ProjectDir() / TEXT("Content_Raw/Dati/stanze.txt")))) { UE_LOG(LogTemp, Warning, TEXT("[STANZE] stanze.txt non trovato")); return; }
	FGolaStanzaT Cur; bool bIn = false;
	auto Chiudi = [&]() { if (bIn && Cur.Righe.Num() > 0) { Cur.H = Cur.Righe.Num(); for (const FString& R : Cur.Righe) Cur.W = FMath::Max(Cur.W, R.Len()); GStanze.Add(Cur); } Cur = FGolaStanzaT(); bIn = false; };
	for (FString Ln : L) {
		Ln.ReplaceInline(TEXT("\r"), TEXT(""));
		if (Ln.StartsWith(TEXT("#")) && !bIn) continue;   // commento (fuori da una stanza)
		if (Ln.StartsWith(TEXT("@"))) { Chiudi(); bIn = true; FString N, B; if (!Ln.Mid(1).Split(TEXT("|"), &N, &B)) { N = Ln.Mid(1); B = TEXT("*"); }
			Cur.Nome = N.TrimStartAndEnd(); B = B.TrimStartAndEnd(); if (B != TEXT("*")) { TArray<FString> Bs; B.ParseIntoArray(Bs, TEXT(","), true); for (const FString& X : Bs) Cur.Blocchi.Add(FCString::Atoi(*X.TrimStartAndEnd())); } continue; }
		if (!bIn) continue;
		if (Ln.TrimStartAndEnd().IsEmpty()) { Chiudi(); continue; }
		Cur.Righe.Add(Ln); }
	Chiudi(); UE_LOG(LogTemp, Warning, TEXT("[STANZE] %d stanze fatte a mano (x8 varianti)"), GStanze.Num());
}
int32 GolaStanzeNumero() { GolaStanzeLeggi(); return GStanze.Num(); }

// Incolla una stanza a caso adatta al blocco, centrata vicino a Centro. Restituisce false se non c'è posto o non ci sono stanze.
// Map: 0 muro, 1 pavimento. I bordi della mappa (e Margine) restano intatti.
bool GolaStanzaIncolla(TArray<uint8>& Map, int32 MapN, int32 Blocco, FIntPoint Centro, FIntRect& OutR) {
	GolaStanzeLeggi(); if (GStanze.Num() == 0) return false;
	TArray<int32> Ok; for (int32 i = 0; i < GStanze.Num(); i++) if (GStanze[i].Blocchi.Num() == 0 || GStanze[i].Blocchi.Contains(Blocco)) Ok.Add(i);
	if (Ok.Num() == 0) return false;
	const FGolaStanzaT& S = GStanze[Ok[FMath::RandRange(0, Ok.Num() - 1)]];
	const int32 Rot = FMath::RandRange(0, 3); const bool bSpec = FMath::RandBool();
	const int32 W = (Rot % 2) ? S.H : S.W, H = (Rot % 2) ? S.W : S.H;
	const FIntPoint Min(Centro.X - W / 2, Centro.Y - H / 2);
	if (Min.X < 2 || Min.Y < 2 || Min.X + W > MapN - 2 || Min.Y + H > MapN - 2) return false;
	auto Cella = [&](int32 x, int32 y) -> TCHAR {   // (x,y) nella stanza ruotata/specchiata -> carattere del modello
		int32 sx, sy; switch (Rot) { case 0: sx = x; sy = y; break; case 1: sx = y; sy = S.H - 1 - x; break; case 2: sx = S.W - 1 - x; sy = S.H - 1 - y; break; default: sx = S.W - 1 - y; sy = x; break; }
		if (bSpec) sx = S.W - 1 - sx;
		if (sy < 0 || sy >= S.H) return TEXT(' '); const FString& R = S.Righe[sy]; return sx >= 0 && sx < R.Len() ? R[sx] : TEXT(' '); };
	for (int32 y = 0; y < H; y++) for (int32 x = 0; x < W; x++) {
		const TCHAR C = Cella(x, y); if (C == TEXT(' ')) continue; const int32 gx = Min.X + x, gy = Min.Y + y; const int32 Ix = gy * MapN + gx;
		if (C == TEXT('#') || C == TEXT('o')) Map[Ix] = 0; else Map[Ix] = 1;
		if (C == TEXT('T') || C == TEXT('B') || C == TEXT('L') || C == TEXT('A') || C == TEXT('S') || C == TEXT('x')) GStanzeArredi.Add({ FIntPoint(gx, gy), C }); }
	const FIntPoint Mid(Min.X + W / 2, Min.Y + H / 2); if (Mid.X > 0 && Mid.Y > 0) Map[Mid.Y * MapN + Mid.X] = 1;   // il centro resta aperto: ci arriva il corridoio
	OutR = FIntRect(Min, Min + FIntPoint(W, H)); return true;
}
void GolaStanzeAzzera() { GStanzeArredi.Reset(); }
void GolaStanzeArredoAggiungi(FIntPoint T, TCHAR C) { GStanzeArredi.Add({ T, C }); }   /* (22 nov) arredi delle sezioni a mano (GolaSezioni.cpp) */

// Gli arredi delle stanze incollate: si mettono dopo la geometria (solo dove la casella è ancora pavimento).
void GolaStanzeArreda(AGolaGameMode* GM, int32 F, FLinearColor Muro) {
	if (!GM || !GM->GetWorld()) return; int32 N = 0;
	for (const FGolaStanzaArredo& A : GStanzeArredi) {
		if (!GM->Map.IsValidIndex(A.T.Y * GM->MapN + A.T.X) || GM->Map[A.T.Y * GM->MapN + A.T.X] == 0) continue;
		const FVector P = GM->TileToWorld(A.T, 0.f); N++;
		switch (A.C) {
		case TEXT('T'): case TEXT('B'): { if (AGolaChest* Ch = GM->GetWorld()->SpawnActor<AGolaChest>(P + FVector(0, 0, A.C == TEXT('B') ? 40 : 30), FRotator(0, FMath::FRandRange(0.f, 360.f), 0))) { Ch->Setup(A.C == TEXT('B'), F, false); GM->FloorActors.Add(Ch); } break; }
		case TEXT('L'): { if (APointLight* L = GM->GetWorld()->SpawnActor<APointLight>(P + FVector(0, 0, 220), FRotator::ZeroRotator)) { L->PointLightComponent->SetIntensity(1800.f); L->PointLightComponent->SetLightColor(FLinearColor(1.f, 0.62f, 0.3f)); L->PointLightComponent->AttenuationRadius = 900.f; L->PointLightComponent->SetCastShadows(false); GM->FloorActors.Add(L); }
			GM->Prop(GM->CylMesh, P + FVector(0, 0, 60), FVector(0.25f, 0.25f, 1.2f), Muro * 0.6f, true); GM->Prop(GM->SphereMesh, P + FVector(0, 0, 190), FVector(0.3f), FLinearColor(1.f, 0.55f, 0.2f), false); break; }   // braciere
		case TEXT('A'): GM->Prop(GM->CubeMesh, P + FVector(0, 0, 50), FVector(1.6f, 0.9f, 1.f), Muro * 0.8f, true); break;   // altare
		case TEXT('S'): GM->Prop(GM->CylMesh, P + FVector(0, 0, 40), FVector(0.7f, 0.7f, 0.8f), Muro * 0.7f, true); GM->Prop(GM->CubeMesh, P + FVector(0, 0, 170), FVector(0.45f, 0.35f, 1.6f), Muro * 0.9f, true); break;   // statua su piedistallo
		case TEXT('x'): for (int32 k = 0; k < 3; k++) { AActor* M = GM->Prop(GM->CubeMesh, P + FVector(FMath::FRandRange(-90.f, 90.f), FMath::FRandRange(-90.f, 90.f), 15), FVector(FMath::FRandRange(0.2f, 0.5f)), Muro * 0.75f, false); if (M) M->SetActorRotation(FRotator(FMath::FRandRange(0.f, 40.f), FMath::FRandRange(0.f, 360.f), FMath::FRandRange(0.f, 40.f))); } break;   // macerie
		default: break; } }
	UE_LOG(LogTemp, Warning, TEXT("[STANZE] piano %d: %d arredi delle stanze fatte a mano"), F, N);
}
