#pragma once

#include "CoreMinimal.h"
#include "Core/SnowTypes.h"
#include "UI/SnowWidgetBase.h"
#include "GameHUDWidget.generated.h"

class ASnowballPawn;
class UImage;
class UProgressBar;
class USnowMassComponent;
class UTextBlock;

//hud de la partida: barra de nieve, tiempo, cuenta atras, mensajes y flash de pantalla
//no pregunta nada cada frame, se suscribe a los delegates del gamemode y del snowmasscomponent
//para rediseñarlo en wbp_gamehud hay que usar estos mismos nombres de variable
UCLASS()
class ROLLINGBALL27_API UGameHUDWidget : public USnowWidgetBase
{
	GENERATED_BODY()

public:
	void BindToPawn(ASnowballPawn* Pawn);
	void PlayFlash(const FLinearColor& Color, float Intensity);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual bool HasDesignedLayout() const override { return TimeText != nullptr; }
	virtual void BuildDefaultLayout() override;

private:
	UFUNCTION()
	void HandleSnowChanged(float NewSnow, float Delta);

	UFUNCTION()
	void HandleTimeChanged(float RemainingTime);

	UFUNCTION()
	void HandleCountdown(int32 SecondsLeft);

	UFUNCTION()
	void HandleMessage(const FText& Message, FLinearColor Color);

	UFUNCTION()
	void HandleStateChanged(ESnowGameState NewState);

	void RefreshSnow(float Snow, float MaxSnow);

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UProgressBar> SnowBar;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> SnowText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> GoalText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> TimeText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> CountdownText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UImage> FlashImage;

	UPROPERTY(Transient)
	TObjectPtr<USnowMassComponent> BoundSnowMass;

	float GoalSnow = 0.f;
	float MessageTimer = 0.f;
	float CountdownTimer = 0.f;
	float FlashAlpha = 0.f;
	float SnowPulse = 0.f;
	FLinearColor FlashColor = FLinearColor::White;
};
