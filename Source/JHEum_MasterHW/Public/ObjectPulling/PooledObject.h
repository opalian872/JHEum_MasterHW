// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"

class UMyObjectPoolWorldSubSystem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class JHEUM_MASTERHW_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:	
	void Init(UMyObjectPoolWorldSubSystem* OwnerSubsystem);

	//ÀÚ¸ê¹öÆ°
	UFUNCTION(BlueprintCallable)
	void RecycleSelf();

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	bool bIsPoolActive;

private:
	//TObjectPtr<class AMyObjectPool> ObjectPool;
	TObjectPtr<class UMyObjectPoolWorldSubSystem> ObjectPool;


	//ÀÚ¸ê¹öÆ°
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
		
};
