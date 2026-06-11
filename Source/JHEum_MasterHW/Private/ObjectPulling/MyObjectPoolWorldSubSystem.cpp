// Fill out your copyright notice in the Description page of Project Settings.

#include "ObjectPulling/MyObjectPoolWorldSubSystem.h"
#include "ObjectPulling/PooledObject.h"
#include "ObjectPulling/MyObjectPoolSettings.h"
#include "ObjectPulling/MyObjectPoolDataAsset.h"

void UMyObjectPoolWorldSubSystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);


	const UMyObjectPoolSettings* Settings = GetDefault<UMyObjectPoolSettings>();

	if (!IsValid(Settings))
	{
		return;
	}

	UMyObjectPoolDataAsset* DataAsset =	Settings->PoolDataAsset.LoadSynchronous();

	if (!IsValid(DataAsset))
	{
		UE_LOG(LogTemp, Warning, TEXT("Object Pool Data Asset is not assigned."));
		return;
	}

	PooledObjectData = DataAsset->PooledObjectData;

	FActorSpawnParameters SpawnParams;
	for (int32 PoolIndex = 0; PoolIndex < PooledObjectData.Num(); PoolIndex++)
	{
		FWorldSingleObjectPool CurrentPoolIndex;
		SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
		SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int32 ObjectIndex = 0; ObjectIndex < PooledObjectData[PoolIndex].PoolSize; ObjectIndex++)
		{
			AActor* SpawnedActor = InWorld.SpawnActor(
				PooledObjectData[PoolIndex].ActorTemplate,
				&FVector::ZeroVector,
				&FRotator::ZeroRotator,
				SpawnParams);

			if (!IsValid(SpawnedActor))
			{
				continue;
			}

			SpawnedActor->SetActorLabel(SpawnedActor->GetName());
			CurrentPoolIndex.PooledActors.Add(SpawnedActor);
			SpawnedActor->SetActorHiddenInGame(true);
			SpawnedActor->SetActorEnableCollision(false);
			SpawnedActor->SetActorTickEnabled(false);
		}

		Pools.Add(CurrentPoolIndex);
	}
}

void UMyObjectPoolWorldSubSystem::Deinitialize()
{
	Broadcast_PoolerCleanup();
	OnPoolerCleanup.Clear();
	Pools.Empty();

	Super::Deinitialize();
}

void UMyObjectPoolWorldSubSystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();

	for (FWorldSingleObjectPool& Pool : Pools)
	{
		for (AActor* PooledActor : Pool.PooledActors)
		{
			RecycleActor(PooledActor);
		}
	}
}

AActor* UMyObjectPoolWorldSubSystem::GetPooledActor(FString Name)
{
	int32 CurrentPoolIndex = INDEX_NONE;

	for (int32 PoolIndex = 0; PoolIndex < Pools.Num(); PoolIndex++)
	{
		if (PooledObjectData.IsValidIndex(PoolIndex) &&
			PooledObjectData[PoolIndex].ActorName == Name)
		{
			CurrentPoolIndex = PoolIndex;
			break;
		}
	}

	if (CurrentPoolIndex == INDEX_NONE)
	{
		return nullptr;
	}

	for (int32 ObjectIndex = 0;
		ObjectIndex < Pools[CurrentPoolIndex].PooledActors.Num();
		ObjectIndex++)
	{
		AActor* PooledActor = Pools[CurrentPoolIndex].PooledActors[ObjectIndex];

		if (!IsValid(PooledActor))
		{
			RegenItem(CurrentPoolIndex, ObjectIndex);
			PooledActor = Pools[CurrentPoolIndex].PooledActors[ObjectIndex];
		}

		if (IsValid(PooledActor) && PooledActor->IsHidden())
		{
			PooledActor->SetActorHiddenInGame(false);
			PooledActor->SetActorEnableCollision(true);
			PooledActor->SetActorTickEnabled(true);
			return PooledActor;
		}
	}

	if (!PooledObjectData[CurrentPoolIndex].bCanGrow)
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[CurrentPoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(
		PooledObjectData[CurrentPoolIndex].ActorTemplate,
		&FVector::ZeroVector,
		&FRotator::ZeroRotator,
		SpawnParams);

	if (!IsValid(SpawnedActor))
	{
		return nullptr;
	}

	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
	Pools[CurrentPoolIndex].PooledActors.Add(SpawnedActor);
	return SpawnedActor;
}

void UMyObjectPoolWorldSubSystem::RecyclePooledObject(UPooledObject* PoolCompRef)
{
	if (IsValid(PoolCompRef))
	{
		RecycleActor(PoolCompRef->GetOwner());
	}
}

void UMyObjectPoolWorldSubSystem::RecycleActor(AActor* PooledActor)
{
	if (!IsValid(PooledActor))
	{
		return;
	}

	PooledActor->SetActorHiddenInGame(true);
	PooledActor->SetActorEnableCollision(false);
	PooledActor->SetActorTickEnabled(false);
}

void UMyObjectPoolWorldSubSystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	if (!PooledObjectData.IsValidIndex(PoolIndex) ||
		!Pools.IsValidIndex(PoolIndex) ||
		!Pools[PoolIndex].PooledActors.IsValidIndex(PositionIndex))
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Name = FName(FString::Printf(TEXT("%s"), *PooledObjectData[PoolIndex].ActorName));
	SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = GetWorld()->SpawnActor(
		PooledObjectData[PoolIndex].ActorTemplate,
		&FVector::ZeroVector,
		&FRotator::ZeroRotator,
		SpawnParams);

	if (!IsValid(SpawnedActor))
	{
		return;
	}

	SpawnedActor->SetActorLabel(SpawnedActor->GetName());
	Pools[PoolIndex].PooledActors[PositionIndex] = SpawnedActor;
	SpawnedActor->SetActorHiddenInGame(true);
	SpawnedActor->SetActorEnableCollision(false);
	SpawnedActor->SetActorTickEnabled(false);
}
