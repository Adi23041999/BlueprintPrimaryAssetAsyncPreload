// Copyright (c) 2025 Adrian Koziol - Game Programmer.

#include "AsyncActionPreloadPrimaryAsset.h"
#include <Engine/AssetManager.h>

void UAsyncActionPreloadPrimaryAssetBase::Activate()
{
	check(UAssetManager::IsInitialized());
	UAssetManager& Manager = UAssetManager::Get();
	LoadHandle = Manager.PreloadPrimaryAssets(AssetsToLoad, LoadBundles, bLoadRecursive);

	if (LoadHandle.IsValid())
	{
		if (!LoadHandle->HasLoadCompleted())
		{
			LoadHandle->BindCompleteDelegate(FStreamableDelegate::CreateUObject(this, &UAsyncActionPreloadPrimaryAssetBase::HandleLoadCompleted));
			return;
		}
	}

	// Either load already succeeded, or it failed
	HandleLoadCompleted();
}

void UAsyncActionPreloadPrimaryAssetBase::HandleLoadCompleted()
{
	LoadHandle.Reset();
	SetReadyToDestroy();
}

void UAsyncActionPreloadPrimaryAssetBase::GetCurrentlyLoadedAssets(TArray<UObject*>& PrimaryAssetList, TArray<UObject*>& BundleAssetsList)
{
	check(UAssetManager::IsInitialized());
	UAssetManager& Manager = UAssetManager::Get();

	for (const FPrimaryAssetId& IdToLoad : AssetsToLoad)
	{
		// the Primary Asset object
		UObject* LoadedPrimaryAsset = Manager.GetPrimaryAssetObject(IdToLoad);
		if (LoadedPrimaryAsset)
		{
			PrimaryAssetList.Add(LoadedPrimaryAsset);
		}
		
		// bundle data
		if (LoadBundles.Num() > 0)
		{
			TArray<FSoftObjectPath> BundleAssets;
			Manager.GetPrimaryAssetLoadList(BundleAssets, IdToLoad, LoadBundles, bLoadRecursive);

			for (const FSoftObjectPath& BundleAsset : BundleAssets)
			{
				UObject* LoadedBundleAsset = BundleAsset.ResolveObject();
				if (LoadedBundleAsset && LoadedBundleAsset != LoadedPrimaryAsset)
				{
					BundleAssetsList.Add(LoadedBundleAsset);
				}
			}
		}
	}
}

UAsyncActionPreloadPrimaryAsset* UAsyncActionPreloadPrimaryAsset::AsyncPreloadPrimaryAsset(UObject* WorldContextObject, FPrimaryAssetId PrimaryAsset, const TArray<FName>& LoadBundles, bool bLoadRecursive)
{
	UAsyncActionPreloadPrimaryAsset* Action = NewObject<UAsyncActionPreloadPrimaryAsset>();
	Action->AssetsToLoad.Add(PrimaryAsset);
	Action->LoadBundles = LoadBundles;
	Action->bLoadRecursive = bLoadRecursive;
	Action->RegisterWithGameInstance(WorldContextObject);

	return Action;
}

void UAsyncActionPreloadPrimaryAsset::HandleLoadCompleted()
{
	UObject* PrimaryAssetLoaded = nullptr;
	TArray<UObject*> PrimaryAssetList, BundleAssetList;


	GetCurrentlyLoadedAssets(PrimaryAssetList, BundleAssetList);

	if (PrimaryAssetList.Num() > 0)
	{
		PrimaryAssetLoaded = PrimaryAssetList[0];
	}

	Super::HandleLoadCompleted();
	Completed.Broadcast(PrimaryAssetLoaded, BundleAssetList);
}

UAsyncActionPreloadPrimaryAssetClass* UAsyncActionPreloadPrimaryAssetClass::AsyncPreloadPrimaryAssetClass(UObject* WorldContextObject, FPrimaryAssetId PrimaryAsset, const TArray<FName>& LoadBundles, bool bLoadRecursive)
{
	UAsyncActionPreloadPrimaryAssetClass* Action = NewObject<UAsyncActionPreloadPrimaryAssetClass>();
	Action->AssetsToLoad.Add(PrimaryAsset);
	Action->LoadBundles = LoadBundles;
	Action->bLoadRecursive = bLoadRecursive;
	Action->RegisterWithGameInstance(WorldContextObject);

	return Action;
}

void UAsyncActionPreloadPrimaryAssetClass::HandleLoadCompleted()
{
	TSubclassOf<UObject> PrimaryAssetLoaded = nullptr;
	TArray<UObject*> PrimaryAssetList, BundleAssetList;

	GetCurrentlyLoadedAssets(PrimaryAssetList, BundleAssetList);

	if (PrimaryAssetList.Num() > 0)
	{
		PrimaryAssetLoaded = Cast<UClass>(PrimaryAssetList[0]);
	}

	Super::HandleLoadCompleted();
	Completed.Broadcast(PrimaryAssetLoaded, BundleAssetList);
}

UAsyncActionPreloadPrimaryAssetList* UAsyncActionPreloadPrimaryAssetList::AsyncPreloadPrimaryAssetList(UObject* WorldContextObject, const TArray<FPrimaryAssetId>& PrimaryAssetList, const TArray<FName>& LoadBundles, bool bLoadRecursive)
{
	UAsyncActionPreloadPrimaryAssetList* Action = NewObject<UAsyncActionPreloadPrimaryAssetList>();
	Action->AssetsToLoad = PrimaryAssetList;
	Action->LoadBundles = LoadBundles;
	Action->bLoadRecursive = bLoadRecursive;
	Action->RegisterWithGameInstance(WorldContextObject);

	return Action;
}

void UAsyncActionPreloadPrimaryAssetList::HandleLoadCompleted()
{
	TArray<UObject*> PrimaryAssetList, BundleAssetList;

	GetCurrentlyLoadedAssets(PrimaryAssetList, BundleAssetList);

	Super::HandleLoadCompleted();
	Completed.Broadcast(PrimaryAssetList, BundleAssetList);
}

UAsyncActionPreloadPrimaryAssetClassList* UAsyncActionPreloadPrimaryAssetClassList::AsyncPreloadPrimaryAssetClassList(UObject* WorldContextObject, const TArray<FPrimaryAssetId>& PrimaryAssetList, const TArray<FName>& LoadBundles, bool bLoadRecursive)
{
	UAsyncActionPreloadPrimaryAssetClassList* Action = NewObject<UAsyncActionPreloadPrimaryAssetClassList>();
	Action->AssetsToLoad = PrimaryAssetList;
	Action->LoadBundles = LoadBundles;
	Action->bLoadRecursive = bLoadRecursive;
	Action->RegisterWithGameInstance(WorldContextObject);

	return Action;
}

void UAsyncActionPreloadPrimaryAssetClassList::HandleLoadCompleted()
{
	TArray<TSubclassOf<UObject>> AssetClassList;
	TArray<UObject*> PrimaryAssetList, BundleAssetList;

	GetCurrentlyLoadedAssets(PrimaryAssetList, BundleAssetList);

	for (UObject* LoadedAsset : PrimaryAssetList)
	{
		UClass* LoadedClass = Cast<UClass>(LoadedAsset);

		if (LoadedClass)
		{
			AssetClassList.Add(LoadedClass);
		}
	}

	Super::HandleLoadCompleted();
	Completed.Broadcast(AssetClassList, BundleAssetList);
}
