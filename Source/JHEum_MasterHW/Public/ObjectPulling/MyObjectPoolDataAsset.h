// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ObjectPulling/PooledObjectData.h"
#include "MyObjectPoolDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class JHEUM_MASTERHW_API UMyObjectPoolDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Object Pool")
	TArray<FPooledObjectData> PooledObjectData;
};
