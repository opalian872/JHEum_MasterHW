// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ObjectPulling/PooledObjectData.h"
#include "MyObjectPoolWorldSubSystem.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWorldPoolerCleanupSignature);

USTRUCT(BlueprintType)
struct FWorldSingleObjectPool
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	TArray<TObjectPtr<AActor>> PooledActors;
};


UCLASS()
class JHEUM_MASTERHW_API UMyObjectPoolWorldSubSystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Deinitialize() override;
	
	UPROPERTY()
	FWorldPoolerCleanupSignature OnPoolerCleanup;

	UFUNCTION(BlueprintCallable)
	void Broadcast_PoolerCleanup();

	UFUNCTION(BlueprintCallable)
	AActor* GetPooledActor(FString Name);

	UFUNCTION(BlueprintCallable)
	void RecyclePooledObject(class UPooledObject* PoolCompRef);

	UFUNCTION(BlueprintCallable)
	void RecycleActor(AActor* PooledActor);


	//레시피
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPooledObjectData> PooledObjectData;
protected:
	//만들어 둔 액터를 모아둔 장소
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FWorldSingleObjectPool> Pools;

private:
	void RegenItem(int32 PoolIndex, int32 PositionIndex);

	
};

