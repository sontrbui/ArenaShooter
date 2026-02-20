// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "CustomBullet.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class UPrimitiveComponent;
struct FHitResult;

UCLASS()
class CHANGEMATERIALINST_API ACustomBullet : public AActor
{
	GENERATED_BODY()
	
public: 	
	// Sets default values for this actor's properties
	ACustomBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Hit callback for when the projectile hits something
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// Timer handle used for restoring original materials
	FTimerHandle RestoreMaterialsTimerHandle;

public: 	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Sphere collision component (will serve as root component)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionComp;

	// Static mesh component for the bullet's visible sphere
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComp;

	// Projectile movement component to handle movement
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterHitColor")
	FLinearColor CharacterHitColor = FLinearColor::Red;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ObjectHitColor")
	FLinearColor ObjectHitColor = FLinearColor::Green;

};
