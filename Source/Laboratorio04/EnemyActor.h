#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnemyActor.generated.h"

class AGestorCamino;

UCLASS(Blueprintable)
class LABORATORIO04_API AEnemyActor : public APawn
{
    GENERATED_BODY()

public:
    AEnemyActor();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(Category = "Enemigo", VisibleDefaultsOnly, BlueprintReadOnly)
    class UStaticMeshComponent* MeshEnemigo;

    UPROPERTY(Category = "Enemigo", EditAnywhere, BlueprintReadWrite)
    float VelocidadMovimiento;

    UPROPERTY(Category = "Enemigo", EditAnywhere, BlueprintReadWrite)
    float Vida;

    // Radio para considerar que llego al waypoint
    UPROPERTY(Category = "Enemigo", EditAnywhere, BlueprintReadWrite)
    float ToleranciaWaypoint;

    UFUNCTION(BlueprintCallable, Category = "Enemigo")
    void RecibirDanio(float Danio);

private:
    UPROPERTY()
    AGestorCamino* Gestor;

    int32 IndiceWaypointActual;
    FVector WaypointObjetivo;

    void BuscarGestorCamino();
    void AvanzarAlSiguienteWaypoint();
};
