#pragma once

#include "CoreMinimal.h"

class USoundBase;
class UNiagaraSystem;
class UStaticMeshComponent;

//funciones de ayuda que usan todos los actores para no repetir el mismo codigo de sonido, particulas y color
namespace SnowFeedback
{
	//reproduce un sonido y unas particulas en un punto, si alguno no esta asignado simplemente no hace nada
	ROLLINGBALL27_API void PlayAt(const UObject* WorldContext, USoundBase* Sound, UNiagaraSystem* Effect, const FVector& Location, float Volume = 1.f);

	//pinta un mesh con el material greybox y el color indicado, se usa mientras no hay assets definitivos
	ROLLINGBALL27_API void ApplyGreyboxColor(UStaticMeshComponent* Mesh, const FLinearColor& Color, bool bTransient);
}
