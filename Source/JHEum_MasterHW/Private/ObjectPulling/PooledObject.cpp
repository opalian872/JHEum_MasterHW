// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectPulling/PooledObject.h"
//#include "ObjectPulling/MyObjectPool.h"
#include "ObjectPulling/MyObjectPoolWorldSubSystem.h"

void UPooledObject::Init(UMyObjectPoolWorldSubSystem* OwnerSubsystem)
{
	bIsPoolActive = false;
	ObjectPool = OwnerSubsystem;
}

void UPooledObject::RecycleSelf()
{
	//ObjectPool->RecyclePooledObject(this);
	if (IsValid(ObjectPool))
	{
		ObjectPool->RecyclePooledObject(this);
	}
}

void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	ObjectPool->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}