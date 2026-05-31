#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TListaEnlazada.h"
#include "GestorCamino.generated.h"

class ABloqueCamino;
class AEnemyActor;

UCLASS(Blueprintable)
class LABORATORIO04_API AGestorCamino : public AActor
{
    GENERATED_BODY()

public:
    AGestorCamino();

    virtual void BeginPlay() override;

    // Tamano de cada bloque en unidades UE
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite)
    float TamanioBloque;

    // Clase Blueprint del bloque (asignar en editor)
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite)
    TSubclassOf<ABloqueCamino> ClaseBloque;

    // Clase Blueprint del enemigo (asignar en editor)
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AEnemyActor> ClaseEnemigo;

    // Numero de columnas del grid
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "2"))
    int32 Columnas;

    // Numero de filas del grid
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "2"))
    int32 Filas;

    // Mapa del grid: 0 = camino, 1 = pared
    UPROPERTY(Category = "Camino", EditAnywhere, BlueprintReadWrite)
    TArray<int32> MapaGrid;

    UFUNCTION(BlueprintCallable, Category = "Camino")
    void GenerarCamino();

    UFUNCTION(BlueprintCallable, Category = "Camino")
    void SpawnEnemigo();

    UFUNCTION(BlueprintCallable, Category = "Camino")
    int32 ObtenerCantidadBloquesCamino() const;

    UFUNCTION(BlueprintCallable, Category = "Camino")
    ABloqueCamino* ObtenerBloqueCamino(int32 Indice);

    UFUNCTION(BlueprintCallable, Category = "Camino")
    FVector ObtenerPosicionWaypoint(int32 Indice);

private:
    // Lista template que almacena los bloques de camino
    TListaEnlazada<ABloqueCamino*> ListaBloquesCamino;

    // Referencia UPROPERTY para evitar que el GC destruya los actores
    UPROPERTY()
    TArray<ABloqueCamino*> TodosLosBloques;
};
