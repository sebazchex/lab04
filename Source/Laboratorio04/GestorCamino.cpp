#include "GestorCamino.h"
#include "BloqueCamino.h"
#include "EnemyActor.h"
#include "Engine/World.h"

AGestorCamino::AGestorCamino()
{
    PrimaryActorTick.bCanEverTick = false;

    TamanioBloque = 200.0f;
    Columnas = 7;
    Filas = 7;

    // 0 = camino, 1 = pared  (camino en espiral)
    MapaGrid = {
        1, 1, 1, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 1,
        1, 0, 1, 1, 1, 0, 1,
        1, 0, 1, 0, 0, 0, 1,
        1, 0, 1, 0, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 1,
        1, 1, 1, 1, 1, 1, 1
    };
}

void AGestorCamino::BeginPlay()
{
    Super::BeginPlay();
    GenerarCamino();
}

void AGestorCamino::GenerarCamino()
{
    UWorld* World = GetWorld();
    if (!World || !ClaseBloque) return;

    // Limpiar lista y actores previos
    ListaBloquesCamino.Limpiar();
    for (ABloqueCamino* B : TodosLosBloques)
        if (B) B->Destroy();
    TodosLosBloques.Empty();

    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (int32 Fila = 0; Fila < Filas; Fila++)
    {
        for (int32 Col = 0; Col < Columnas; Col++)
        {
            int32 Idx = Fila * Columnas + Col;
            if (Idx >= MapaGrid.Num()) continue;

            FVector Posicion = GetActorLocation()
                + FVector(Col * TamanioBloque, Fila * TamanioBloque, 0.0f);

            ABloqueCamino* Bloque = World->SpawnActor<ABloqueCamino>(
                ClaseBloque, Posicion, FRotator::ZeroRotator, Params);
            if (!Bloque) continue;

            ETipoBloque Tipo = (MapaGrid[Idx] == 0) ? ETipoBloque::Camino : ETipoBloque::Pared;

            if (Tipo == ETipoBloque::Camino)
                Bloque->ConfigurarBloque(Tipo, ListaBloquesCamino.Tamanio());
            else
                Bloque->ConfigurarBloque(Tipo, -1);

            // Guardar en UPROPERTY para que el GC no destruya el actor
            TodosLosBloques.Add(Bloque);

            // Solo los bloques de camino van a la lista enlazada
            if (Tipo == ETipoBloque::Camino)
                ListaBloquesCamino.Agregar(Bloque);
        }
    }
}

void AGestorCamino::SpawnEnemigo()
{
    UWorld* World = GetWorld();
    if (!World || !ClaseEnemigo || ListaBloquesCamino.EstaVacia()) return;

    FVector PosInicial = ObtenerPosicionWaypoint(0);
    World->SpawnActor<AEnemyActor>(ClaseEnemigo, PosInicial, FRotator::ZeroRotator);
}

int32 AGestorCamino::ObtenerCantidadBloquesCamino() const
{
    return ListaBloquesCamino.Tamanio();
}

ABloqueCamino* AGestorCamino::ObtenerBloqueCamino(int32 Indice)
{
    if (Indice < 0 || Indice >= ListaBloquesCamino.Tamanio())
        return nullptr;
    return ListaBloquesCamino.Obtener(Indice);
}

FVector AGestorCamino::ObtenerPosicionWaypoint(int32 Indice)
{
    ABloqueCamino* Bloque = ObtenerBloqueCamino(Indice);
    if (!Bloque) return FVector::ZeroVector;

    // Z +110 para que el enemigo quede encima del tile de camino
    return Bloque->GetActorLocation() + FVector(0.0f, 0.0f, 110.0f);
}
