#include "EnemyActor.h"
#include "GestorCamino.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AEnemyActor::AEnemyActor()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshEnemigo"));
    RootComponent = MeshEnemigo;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshEsfera(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (MeshEsfera.Succeeded())
        MeshEnemigo->SetStaticMesh(MeshEsfera.Object);

    MeshEnemigo->SetRelativeScale3D(FVector(0.8f));
    MeshEnemigo->SetCollisionProfileName(TEXT("Pawn"));

    VelocidadMovimiento  = 300.0f;
    Vida                 = 100.0f;
    ToleranciaWaypoint   = 60.0f;
    IndiceWaypointActual = 0;
    Gestor               = nullptr;
    WaypointObjetivo     = FVector::ZeroVector;
}

void AEnemyActor::BeginPlay()
{
    Super::BeginPlay();
    BuscarGestorCamino();
}

void AEnemyActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!Gestor || Gestor->ObtenerCantidadBloquesCamino() == 0)
        return;

    FVector PosActual = GetActorLocation();
    FVector Direccion = WaypointObjetivo - PosActual;
    float   Distancia = Direccion.Size();

    if (Distancia < ToleranciaWaypoint)
    {
        AvanzarAlSiguienteWaypoint();
        return;
    }

    Direccion.Normalize();

    // Rotar el enemigo hacia donde se mueve
    FRotator Rot = Direccion.Rotation();
    SetActorRotation(Rot);

    SetActorLocation(PosActual + Direccion * VelocidadMovimiento * DeltaSeconds, true);
}

void AEnemyActor::BuscarGestorCamino()
{
    AActor* Encontrado = UGameplayStatics::GetActorOfClass(GetWorld(), AGestorCamino::StaticClass());
    Gestor = Cast<AGestorCamino>(Encontrado);

    if (Gestor && Gestor->ObtenerCantidadBloquesCamino() > 0)
    {
        IndiceWaypointActual = 0;
        WaypointObjetivo = Gestor->ObtenerPosicionWaypoint(0);
    }
}

void AEnemyActor::AvanzarAlSiguienteWaypoint()
{
    if (!Gestor) return;

    IndiceWaypointActual++;
    if (IndiceWaypointActual >= Gestor->ObtenerCantidadBloquesCamino())
        IndiceWaypointActual = 0; // Vuelve al inicio (loop)

    WaypointObjetivo = Gestor->ObtenerPosicionWaypoint(IndiceWaypointActual);
}

void AEnemyActor::RecibirDanio(float Danio)
{
    Vida -= Danio;
    if (Vida <= 0.0f)
        Destroy();
}
