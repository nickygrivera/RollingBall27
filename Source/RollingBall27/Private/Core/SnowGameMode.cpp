#include "Core/SnowGameMode.h"

#include "Core/SnowGameInstance.h"

#include "Actors/SnowPickup.h"
#include "Components/LightComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowMassComponent.h"
#include "Core/SnowPlayerController.h"
#include "Engine/DirectionalLight.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

#define LOCTEXT_NAMESPACE "SnowGameMode"

ASnowGameMode::ASnowGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	//clases por defecto, en bp_snowgamemode se cambian por sus blueprints
	DefaultPawnClass = ASnowballPawn::StaticClass();
	PlayerControllerClass = ASnowPlayerController::StaticClass();
}

void ASnowGameMode::StartPlay()
{
	//super llama al beginplay de todos los actores, asi el hud ya esta suscrito cuando empieza la cuenta atras
	Super::StartPlay();

	RemainingTime = TimeLimit;
	FindSun();
	UpdateSun();
	SaveInitialCheckpoint();
	StartCountdown();

	//si no se ha puesto el copo de ayuda en el blueprint se usa el mismo copo que hay colocado en el nivel
	if (HelpPickupClass == nullptr)
	{
		TActorIterator<ASnowPickup> It(GetWorld());
		if (It)
		{
			HelpPickupClass = It->GetClass();
		}
	}
}

void ASnowGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (State != ESnowGameState::Playing)
	{
		return;
	}

	RemainingTime = FMath::Max(0.f, RemainingTime - DeltaSeconds);
	Stats.TimeUsed += DeltaSeconds;
	OnTimeChanged.Broadcast(RemainingTime);
	UpdateSun();

	//condicion de derrota por tiempo
	if (RemainingTime <= 0.f)
	{
		EndGame(false, LOCTEXT("TimeUp", "Se ha acabado el tiempo"));
	}
}

void ASnowGameMode::StartCountdown()
{
	SetSnowState(ESnowGameState::Countdown);
	CountdownLeft = CountdownSeconds;
	OnCountdownTick.Broadcast(CountdownLeft);
	GetWorldTimerManager().SetTimer(CountdownHandle, this, &ASnowGameMode::TickCountdown, 1.f, true);
}

void ASnowGameMode::TickCountdown()
{
	--CountdownLeft;
	OnCountdownTick.Broadcast(CountdownLeft);

	if (CountdownLeft <= 0)
	{
		GetWorldTimerManager().ClearTimer(CountdownHandle);
		SetSnowState(ESnowGameState::Playing);
	}
}

void ASnowGameMode::EndGame(bool bWon, const FText& Reason)
{
	//la partida solo puede terminar una vez
	if (State == ESnowGameState::Won || State == ESnowGameState::Lost)
	{
		return;
	}

	Stats.bWon = bWon;
	Stats.EndReason = Reason;
	if (const ASnowballPawn* Pawn = GetSnowPawn())
	{
		Stats.FinalSnow = Pawn->GetSnowMass()->GetSnow();
	}

	//el resultado se guarda en el gameinstance porque al cambiar de nivel el gamemode se destruye
	if (USnowGameInstance* GameInstance = GetGameInstance<USnowGameInstance>())
	{
		GameInstance->SaveResult(FName(*UGameplayStatics::GetCurrentLevelName(this, true)), Stats);
	}

	SetSnowState(bWon ? ESnowGameState::Won : ESnowGameState::Lost);
}

void ASnowGameMode::OpenEndLevel()
{
	UGameplayStatics::OpenLevel(this, Stats.bWon ? WinLevel : LoseLevel);
}

void ASnowGameMode::RespawnPlayer()
{
	if (State == ESnowGameState::Won || State == ESnowGameState::Lost)
	{
		return;
	}

	ASnowballPawn* Pawn = GetSnowPawn();
	if (Pawn == nullptr)
	{
		return;
	}

	//caer no es derrota directa, se vuelve al ultimo checkpoint perdiendo algo de nieve
	Stats.Falls++;
	Pawn->RespawnAt(CheckpointTransform);
	Pawn->PlayScreenFlash(FLinearColor(0.3f, 0.6f, 1.f), 0.5f);
	ShowMessage(LOCTEXT("Fall", "¡Al agua!"), FLinearColor(0.5f, 0.8f, 1.f));
	Pawn->GetSnowMass()->RemoveSnow(FallSnowPenalty);
}

void ASnowGameMode::SetCheckpoint(const FTransform& NewCheckpoint)
{
	//se guarda sin mensaje, el aviso es solo el efecto de hielo del propio checkpoint
	CheckpointTransform = NewCheckpoint;
}

void ASnowGameMode::HelpPlayerReach(const FVector& GateLocation, float MissingSnow)
{
	ASnowballPawn* Pawn = GetSnowPawn();
	if (!IsPlaying() || Pawn == nullptr || MissingSnow <= 0.f)
	{
		return;
	}

	//el recorrido va hacia la x positiva, el tramo es lo que hay justo antes del muro o la meta
	const float SectorStart = GateLocation.X - HelpSectorLength;
	const float Needed = MissingSnow + HelpSnowMargin;

	//primero se cuenta la nieve de los copos que aun quedan en el tramo
	float Available = 0.f;
	float FlakeSnow = 4.f;
	for (TActorIterator<ASnowPickup> It(GetWorld()); It; ++It)
	{
		const float X = It->GetActorLocation().X;
		FlakeSnow = It->GetSnowAmount();
		if (X >= SectorStart && X < GateLocation.X)
		{
			Available += It->GetSnowAmount();
		}
	}
	if (Available >= Needed)
	{
		return;
	}

	UClass* PickupClass = HelpPickupClass != nullptr ? HelpPickupClass.Get() : ASnowPickup::StaticClass();
	const int32 Count = FMath::CeilToInt((Needed - Available) / FMath::Max(FlakeSnow, 1.f));
	const float BallX = Pawn->GetActorLocation().X;

	//se reparten por detras de la bola, en el centro del camino, y se bajan hasta el suelo con un trace
	FCollisionQueryParams Params(SCENE_QUERY_STAT(HelpFlakes), false, Pawn);
	for (int32 Index = 0; Index < Count; ++Index)
	{
		const float X = FMath::Clamp(BallX - 350.f - Index * 220.f, SectorStart + 200.f, GateLocation.X - 300.f);
		const float Y = (Index % 2 == 0 ? 1.f : -1.f) * FMath::FRandRange(0.f, 300.f);
		const FVector Top(X, Y, GateLocation.Z + 1500.f);
		FHitResult Hit;
		if (!GetWorld()->LineTraceSingleByChannel(Hit, Top, Top - FVector(0.f, 0.f, 4000.f), ECC_Visibility, Params))
		{
			continue;
		}
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		GetWorld()->SpawnActor<ASnowPickup>(PickupClass, Hit.Location + FVector(0.f, 0.f, 80.f), FRotator::ZeroRotator, SpawnParams);
	}
}

void ASnowGameMode::AddTime(float Seconds)
{
	RemainingTime += Seconds;
	OnTimeChanged.Broadcast(RemainingTime);
}

void ASnowGameMode::RegisterFlakeCollected()
{
	Stats.FlakesCollected++;
}

void ASnowGameMode::ShowMessage(const FText& Message, FLinearColor Color)
{
	OnMessage.Broadcast(Message, Color);
}

void ASnowGameMode::RestartLevel()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}

void ASnowGameMode::GoToMainMenu()
{
	UGameplayStatics::OpenLevel(this, MainMenuLevel);
}

void ASnowGameMode::SetSnowState(ESnowGameState NewState)
{
	State = NewState;
	OnStateChanged.Broadcast(State);
}

void ASnowGameMode::SaveInitialCheckpoint()
{
	//el primer checkpoint es donde aparece la bola
	if (const APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		CheckpointTransform = Pawn->GetActorTransform();
		CheckpointTransform.SetScale3D(FVector::OneVector);
		return;
	}

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		CheckpointTransform = It->GetActorTransform();
		return;
	}
}

void ASnowGameMode::FindSun()
{
	for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It)
	{
		if (Sun == nullptr || It->ActorHasTag(SunTag))
		{
			Sun = *It;
		}
	}

	//para poder girar la luz durante la partida tiene que ser movable
	if (Sun != nullptr && Sun->GetRootComponent() != nullptr)
	{
		Sun->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	}
}

//el tiempo restante se ve en el cielo, el sol sube y brilla mas a medida que se acaba
void ASnowGameMode::UpdateSun()
{
	if (Sun == nullptr || TimeLimit <= 0.f)
	{
		return;
	}

	const float Alpha = FMath::Clamp(1.f - RemainingTime / TimeLimit, 0.f, 1.f);
	Sun->SetActorRotation(FRotator(FMath::Lerp(SunStartPitch, SunEndPitch, Alpha), SunYaw, 0.f));

	if (ULightComponent* Light = Sun->GetLightComponent())
	{
		Light->SetIntensity(FMath::Lerp(SunStartIntensity, SunEndIntensity, Alpha));
	}
}

ASnowballPawn* ASnowGameMode::GetSnowPawn() const
{
	return Cast<ASnowballPawn>(UGameplayStatics::GetPlayerPawn(this, 0));
}

#undef LOCTEXT_NAMESPACE
