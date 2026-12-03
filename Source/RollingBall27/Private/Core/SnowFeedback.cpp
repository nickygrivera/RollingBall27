#include "Core/SnowFeedback.h"

#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundBase.h"

void SnowFeedback::PlayAt(const UObject* WorldContext, USoundBase* Sound, UNiagaraSystem* Effect, const FVector& Location, float Volume)
{
	if (WorldContext == nullptr)
	{
		return;
	}

	if (Sound != nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(WorldContext, Sound, Location, Volume);
	}

	if (Effect != nullptr)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(WorldContext, Effect, Location);
	}
}

void SnowFeedback::ApplyGreyboxColor(UStaticMeshComponent* Mesh, const FLinearColor& Color, bool bTransient)
{
	if (Mesh == nullptr)
	{
		return;
	}

	//el material m_greybox tiene un parametro color que se cambia por instancia
	static const FSoftObjectPath GreyboxMaterialPath(TEXT("/Game/Greybox/M_Greybox.M_Greybox"));
	UMaterialInterface* BaseMaterial = Cast<UMaterialInterface>(GreyboxMaterialPath.TryLoad());
	if (BaseMaterial == nullptr)
	{
		return;
	}

	UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(BaseMaterial, Mesh);
	//en el editor se marca como transient para que no se guarde dentro del nivel, solo sirve de vista previa
	if (bTransient)
	{
		Material->SetFlags(RF_Transient);
	}
	Material->SetVectorParameterValue(TEXT("Color"), Color);
	Mesh->SetMaterial(0, Material);
}
