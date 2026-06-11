// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "MyObjectPoolSettings.generated.h"

/**
 * 
 */
class UMyObjectPoolDataAsset;

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Object Pool"))
class JHEUM_MASTERHW_API UMyObjectPoolSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "Object Pool")
	TSoftObjectPtr<UMyObjectPoolDataAsset> PoolDataAsset;
};
