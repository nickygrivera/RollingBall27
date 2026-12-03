#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/Pawn.h"
#include "SnowballPawn.generated.h"

class UAudioComponent;
class UCameraComponent;
class UInputAction;
class UNiagaraComponent;
class UNiagaraSystem;
class USnowMassComponent;
class USoundBase;
class USpringArmComponent;
class UStaticMeshComponent;
class ASnowGameMode;

//bola de nieve del jugador, es la evolucion del rollingpawn del año pasado
//se mueve con fisicas, salta solo si toca el suelo y su tamaño depende del snowmasscomponent
UCLASS()
class ROLLINGBALL27_API ASnowballPawn : public APawn
{
	GENERATED_BODY()

public:
	ASnowballPawn();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void FellOutOfWorld(const UDamageType& DamageType) override;

	//la llaman los obstaculos, empuja la bola, le quita nieve y da feedback
	void ApplyHit(const FVector& FromLocation, float KnockbackStrength, float SnowDamage);

	//la llama el trampolin para lanzar la bola hacia arriba
	void Launch(float UpVelocity);

	//la llama el gamemode al caer al agua o al vacio
	void RespawnAt(const FTransform& SpawnTransform);

	void AddCameraTrauma(float Amount);
	void PlayScreenFlash(const FLinearColor& Color, float Intensity) const;

	USnowMassComponent* GetSnowMass() const { return SnowMass; }
	bool IsGrounded() const { return bGrounded; }

protected:
	virtual void BeginPlay() override;

private:
	void Move(const FInputActionValue& InputActionValue);
	void Jump();

	bool CheckGrounded() const;
	bool CanReceiveInput() const;
	ASnowGameMode* GetSnowGameMode() const;

	void OnLanded(float ImpactSpeed);
	void ClampSpeed(FVector Velocity);
	void ApplyBrake(const FVector& Velocity, float DeltaTime);
	void UpdateRollingFeedback(const FVector& Velocity, float DeltaTime);
	void UpdateCamera(const FVector& Velocity, float DeltaTime);

	UFUNCTION()
	void HandleMelted();

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USnowMassComponent> SnowMass;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UAudioComponent> RollingAudio;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UNiagaraComponent> TrailEffect;

	//asignar ia_move e ia_jump en bp_snowballpawn
	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputAction> JumpAction;

	//aceleracion en cm/s2, se usa como aceleracion y no como fuerza para que al crecer no se vuelva lenta
	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float MoveAcceleration = 1500.f;

	//porcentaje de control que se mantiene en el aire
	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float AirControl = 0.35f;

	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float JumpVelocity = 650.f;

	//limites de velocidad para que la bola no atraviese paredes por ir demasiado rapido
	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float MaxSpeed = 1800.f;

	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float MaxFallSpeed = 2800.f;

	//frenada en cm/s2 cuando no se pulsa nada, la bola se para poco a poco y no en seco
	//probar con otros valores, mas alto frena antes
	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float BrakeDeceleration = 500.f;

	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float GroundCheckDistance = 15.f;

	//tiempo tras un golpe en el que no se recibe otro, evita que un obstaculo quite nieve varias veces seguidas
	UPROPERTY(EditDefaultsOnly, Category="Movement")
	float HitCooldown = 0.8f;

	UPROPERTY(EditDefaultsOnly, Category="Camera")
	float BaseArmLength = 900.f;

	//cuanto se aleja la camara al crecer la bola, 0 nada y 1 lo mismo que la escala
	UPROPERTY(EditDefaultsOnly, Category="Camera")
	float ArmScaleInfluence = 0.6f;

	//angulo de vision en parado, al ir rapido se abre un poco para que se note la velocidad
	UPROPERTY(EditDefaultsOnly, Category="Camera")
	float BaseFieldOfView = 85.f;

	UPROPERTY(EditDefaultsOnly, Category="Camera")
	float SpeedFieldOfViewBoost = 14.f;

	//cuanto se adelanta la camara en la direccion en la que va la bola
	//probar con otros valores, con mucho adelanto marea un poco
	UPROPERTY(EditDefaultsOnly, Category="Camera")
	float LookAheadDistance = 220.f;

	UPROPERTY(EditDefaultsOnly, Category="Camera|Shake")
	float ShakeMaxOffset = 22.f;

	UPROPERTY(EditDefaultsOnly, Category="Camera|Shake")
	float ShakeMaxRoll = 3.f;

	UPROPERTY(EditDefaultsOnly, Category="Camera|Shake")
	float ShakeFrequency = 18.f;

	UPROPERTY(EditDefaultsOnly, Category="Camera|Shake")
	float TraumaDecay = 1.6f;

	//velocidad vertical minima para que el aterrizaje tenga shake y sonido
	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	float LandImpactSpeed = 600.f;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	float TrailMinSpeed = 250.f;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> JumpSound;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> LandSound;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> HitSound;

	//sonido en bucle de rodar sobre la nieve, el volumen y el pitch dependen de la velocidad
	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> RollingSound;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<UNiagaraSystem> TrailSystem;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<UNiagaraSystem> LandEffect;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<UNiagaraSystem> HitEffect;

	bool bGrounded = false;
	bool bWasGrounded = false;
	float LastVerticalSpeed = 0.f;
	float LastHitTime = -100.f;
	float LastMoveInputTime = -100.f;
	float CameraTrauma = 0.f;
	float ShakeTime = 0.f;
};
