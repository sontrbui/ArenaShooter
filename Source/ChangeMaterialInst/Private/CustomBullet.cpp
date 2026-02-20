// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomBullet.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/MeshComponent.h"

// Sets default values
ACustomBullet::ACustomBullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
 	PrimaryActorTick.bCanEverTick = true;

 	// Create collision component and set as root
 	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
 	CollisionComp->InitSphereRadius(15.0f);
 	CollisionComp->SetCollisionProfileName(TEXT("Projectile"));
 	CollisionComp->SetNotifyRigidBodyCollision(true);
 	CollisionComp->SetGenerateOverlapEvents(true);
 	RootComponent = CollisionComp;

 	// Bind to hit event
 	CollisionComp->OnComponentHit.AddDynamic(this, &ACustomBullet::OnHit);

 	// Create mesh component and attach to root
 	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
 	MeshComp->SetupAttachment(RootComponent);
 	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 	MeshComp->SetRelativeScale3D(FVector(0.15f));

 	// Try to assign a default sphere mesh from the Engine content
 	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
 	if (SphereMesh.Succeeded())
 	{
 		MeshComp->SetStaticMesh(SphereMesh.Object);
 	}

 	// Create and configure projectile movement component
 	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
 	ProjectileMovement->UpdatedComponent = CollisionComp;
 	ProjectileMovement->InitialSpeed = 5000.f;
 	ProjectileMovement->MaxSpeed = 5000.f;
	ProjectileMovement->Velocity = GetActorForwardVector() * ProjectileMovement->InitialSpeed;
 	ProjectileMovement->bRotationFollowsVelocity = true;
 	ProjectileMovement->bShouldBounce = true;
 	ProjectileMovement->ProjectileGravityScale = 0.5f;

}

// Called when the game starts or when spawned
void ACustomBullet::BeginPlay()
{
 	Super::BeginPlay();
 
}

// Called every frame
void ACustomBullet::Tick(float DeltaTime)
{
 	Super::Tick(DeltaTime);

}

void ACustomBullet::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	
 	// If we hit a character, create dynamic material instances for each material and tint red
 	ACharacter* HitCharacter = Cast<ACharacter>(OtherActor);
 	if (HitCharacter)
 	{
 		if (!(HitCharacter->IsPlayerControlled()))
 		{
		    if (USkeletalMeshComponent* SkelMesh = HitCharacter->GetMesh())
		    {
			    const int32 MatCount = SkelMesh->GetNumMaterials();
			    // Store original materials for later restore
			    TArray<UMaterialInterface*> OriginalMaterials;
			    OriginalMaterials.Reserve(MatCount);
			    for (int32 i = 0; i < MatCount; ++i)
			    {
				    OriginalMaterials.Add(SkelMesh->GetMaterial(i));
			    }

			    for (int32 i = 0; i < MatCount; ++i)
			    {
			    	SkelMesh->CreateAndSetMaterialInstanceDynamic(i)->SetVectorParameterValue(FName(TEXT("Paint Tint")), CharacterHitColor);
			    }

			    GetWorldTimerManager().SetTimer(
				    RestoreMaterialsTimerHandle,
				    FTimerDelegate::CreateLambda([SkelMesh, OriginalMaterials]()
				    {
					    for (int32 idx = 0; idx < OriginalMaterials.Num(); ++idx)
					    {
						    SkelMesh->SetMaterial(idx, OriginalMaterials[idx]);
					    }
				    }),
				    0.05f,
				    false
			    );
		    }
 		}
 	}
	
	// If we hit a static mesh, create dynamic material instances for each material and tint green
 	else if (OtherComp && OtherComp->IsA<UStaticMeshComponent>())
 	{
 		if (UStaticMeshComponent* StaticMesh = Cast<UStaticMeshComponent>(OtherComp))
 		{
 			UMaterialInterface* Mat = StaticMesh->GetMaterial(0);
 			if (Mat)
 			{
 				StaticMesh->CreateAndSetMaterialInstanceDynamic(0)->SetVectorParameterValue(FName(TEXT("Base Color")), ObjectHitColor);
 			}
 			
 			GetWorldTimerManager().SetTimer(
				 RestoreMaterialsTimerHandle,
				 FTimerDelegate::CreateLambda([StaticMesh, Mat]()
				 {
					 StaticMesh->SetMaterial(0, Mat);
				 }),
				 0.05f,
				 false
			);
 		}
 	}
	
	// Destroy the projectile after applying the tint
	Destroy();
}