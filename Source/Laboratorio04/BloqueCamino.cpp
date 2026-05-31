#include "BloqueCamino.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ABloqueCamino::ABloqueCamino()
{
    PrimaryActorTick.bCanEverTick = false;

    MeshBloque = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshBloque"));
    RootComponent = MeshBloque;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshCubo(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (MeshCubo.Succeeded())
        MeshBloque->SetStaticMesh(MeshCubo.Object);

    TipoBloque = ETipoBloque::Camino;
    IndiceEnLista = -1;
}

void ABloqueCamino::ConfigurarBloque(ETipoBloque Tipo, int32 Indice)
{
    TipoBloque = Tipo;
    IndiceEnLista = Indice;

    if (Tipo == ETipoBloque::Camino)
    {
        // Tile plano para el piso del camino
        MeshBloque->SetRelativeScale3D(FVector(2.0f, 2.0f, 0.2f));
        MeshBloque->SetCollisionProfileName(TEXT("NoCollision"));

        if (MaterialCamino)
            MeshBloque->SetMaterial(0, MaterialCamino);
    }
    else
    {
        // Cubo alto como pared/obstaculo
        MeshBloque->SetRelativeScale3D(FVector(2.0f, 2.0f, 2.5f));
        MeshBloque->SetCollisionProfileName(TEXT("BlockAll"));

        if (MaterialPared)
            MeshBloque->SetMaterial(0, MaterialPared);
    }
}
