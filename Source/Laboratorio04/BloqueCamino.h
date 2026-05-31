#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BloqueCamino.generated.h"

UENUM(BlueprintType)
enum class ETipoBloque : uint8
{
    Camino  UMETA(DisplayName = "Camino"),
    Pared   UMETA(DisplayName = "Pared")
};

UCLASS(Blueprintable)
class LABORATORIO04_API ABloqueCamino : public AActor
{
    GENERATED_BODY()

public:
    ABloqueCamino();

    UPROPERTY(Category = "Bloque", VisibleDefaultsOnly, BlueprintReadOnly)
    class UStaticMeshComponent* MeshBloque;

    UPROPERTY(Category = "Bloque", EditAnywhere, BlueprintReadWrite)
    ETipoBloque TipoBloque;

    UPROPERTY(Category = "Bloque", VisibleAnywhere, BlueprintReadOnly)
    int32 IndiceEnLista;

    UPROPERTY(Category = "Bloque", EditAnywhere, BlueprintReadWrite)
    class UMaterialInterface* MaterialCamino;

    UPROPERTY(Category = "Bloque", EditAnywhere, BlueprintReadWrite)
    class UMaterialInterface* MaterialPared;

    void ConfigurarBloque(ETipoBloque Tipo, int32 Indice);
};
