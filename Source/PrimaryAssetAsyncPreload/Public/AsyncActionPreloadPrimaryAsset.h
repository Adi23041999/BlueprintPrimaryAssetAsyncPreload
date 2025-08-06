// Copyright (c) 2025 Adrian Koziol - Game Programmer.

#pragma once

#include <Kismet/BlueprintAsyncActionBase.h>
#include <Engine/StreamableManager.h>
#include <Templates/SubclassOf.h>
#include "AsyncActionPreloadPrimaryAsset.generated.h"

/** Base class of all asset manager preload calls */
UCLASS(Abstract)
class UAsyncActionPreloadPrimaryAssetBase : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	/** Execute the actual load */
	virtual void Activate() override;

protected:

	/** Called from asset manager */
	virtual void HandleLoadCompleted();

	/** Gets all UObjects matching AssetsToLoad that are already in memory */
	virtual void GetCurrentlyLoadedAssets(TArray<UObject*>& PrimaryAssetList, TArray<UObject*>& BundleAssetsList);

	/** Specific assets requested */
	TArray<FPrimaryAssetId> AssetsToLoad;

	/** Bundle states */
	TArray<FName> LoadBundles;

	/** Whether to call RecursivelyExpandBundleData */
	bool bLoadRecursive = false;

	/** Handle of load request */
	TSharedPtr<FStreamableHandle> LoadHandle;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPrimaryAssetPreloaded, UObject*, PrimaryAsset, const TArray<UObject*>&, BundleAssets);

UCLASS()
class UAsyncActionPreloadPrimaryAsset : public UAsyncActionPreloadPrimaryAssetBase
{
	GENERATED_BODY()

public:
	/**
	 * Preload a primary asset object into memory. Preload does NOT prevent assets from being unloaded from memory.
	 * Loaded assets should be kept as UPROPERTY after the load completes or they will be removed on the next garbage collection cycle.
	 * The completed event will happen when the load succeeds or fails, you should cast the Loaded object to verify it is the correct type.
	 * If LoadBundles is specified, those bundles are loaded along with the asset.
	 * @param bLoadRecursive If true, this will call RecursivelyExpandBundleData and recurse into sub bundles of other primary assets loaded by a bundle reference.
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", Category = "AssetManager", AutoCreateRefTerm = "LoadBundles", WorldContext = "WorldContextObject"))
	static UAsyncActionPreloadPrimaryAsset* AsyncPreloadPrimaryAsset(UObject* WorldContextObject, FPrimaryAssetId PrimaryAsset, const TArray<FName>& LoadBundles, bool bLoadRecursive = false);

	UPROPERTY(BlueprintAssignable)
	FOnPrimaryAssetPreloaded Completed;

protected:

	/** Called from asset manager */
	virtual void HandleLoadCompleted() override;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPrimaryAssetClassPreloaded, TSubclassOf<UObject>, PrimaryAssetClass, const TArray<UObject*>&, BundleAssets);

UCLASS()
class UAsyncActionPreloadPrimaryAssetClass : public UAsyncActionPreloadPrimaryAssetBase
{
	GENERATED_BODY()

public:
	/**
	 * Preload a primary asset class into memory. Preload does NOT prevent assets from being unloaded from memory.
	 * Loaded assets should be kept as UPROPERTY after the load completes or they will be removed on the next garbage collection cycle.
	 * The completed event will happen when the load succeeds or fails, you should cast the Loaded class to verify it is the correct type.
	 * If LoadBundles is specified, those bundles are loaded along with the asset.
	 * @param bLoadRecursive If true, this will call RecursivelyExpandBundleData and recurse into sub bundles of other primary assets loaded by a bundle reference.
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", Category = "AssetManager", AutoCreateRefTerm = "LoadBundles", WorldContext = "WorldContextObject"))
	static UAsyncActionPreloadPrimaryAssetClass* AsyncPreloadPrimaryAssetClass(UObject* WorldContextObject, FPrimaryAssetId PrimaryAsset, const TArray<FName>& LoadBundles, bool bLoadRecursive = false);

	UPROPERTY(BlueprintAssignable)
	FOnPrimaryAssetClassPreloaded Completed;

protected:

	/** Called from asset manager */
	virtual void HandleLoadCompleted() override;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPrimaryAssetListPreloaded, const TArray<UObject*>&, PrimaryAssets, const TArray<UObject*>&, BundleAssets);

UCLASS()
class UAsyncActionPreloadPrimaryAssetList : public UAsyncActionPreloadPrimaryAssetBase
{
	GENERATED_BODY()

public:
	/**
	 * Preload a list of primary asset objects into memory. Preload does NOT prevent assets from being unloaded from memory.
	 * Loaded assets should be kept as UPROPERTY after the load completes or they will be removed on the next garbage collection cycle.
	 * The completed event will happen when the load succeeds or fails, and the Loaded list will contain all of the requested assets found at completion.
	 * If LoadBundles is specified, those bundles are loaded along with the assets.
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", Category = "AssetManager", AutoCreateRefTerm = "LoadBundles", WorldContext = "WorldContextObject"))
	static UAsyncActionPreloadPrimaryAssetList* AsyncPreloadPrimaryAssetList(UObject* WorldContextObject, const TArray<FPrimaryAssetId>& PrimaryAssetList, const TArray<FName>& LoadBundles, bool bLoadRecursive = false);

	UPROPERTY(BlueprintAssignable)
	FOnPrimaryAssetListPreloaded Completed;

protected:

	/** Called from asset manager */
	virtual void HandleLoadCompleted() override;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPrimaryAssetClassListPreloaded, const TArray<TSubclassOf<UObject>>&, PrimaryAssetClasses, const TArray<UObject*>&, BundleAssets);

UCLASS()
class UAsyncActionPreloadPrimaryAssetClassList : public UAsyncActionPreloadPrimaryAssetBase
{
	GENERATED_BODY()

public:
	/**
	 * Preload a list of primary asset classes into memory. Preload does NOT prevent assets from being unloaded from memory.
	 * Loaded assets should be kept as UPROPERTY after the load completes or they will be removed on the next garbage collection cycle.
	 * The completed event will happen when the load succeeds or fails, and the Loaded list will contain all of the requested classes found at completion.
	 * If LoadBundles is specified, those bundles are loaded along with the assets.
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", Category = "AssetManager", AutoCreateRefTerm = "LoadBundles", WorldContext = "WorldContextObject"))
	static UAsyncActionPreloadPrimaryAssetClassList* AsyncPreloadPrimaryAssetClassList(UObject* WorldContextObject, const TArray<FPrimaryAssetId>& PrimaryAssetList, const TArray<FName>& LoadBundles, bool bLoadRecursive = false);

	UPROPERTY(BlueprintAssignable)
	FOnPrimaryAssetClassListPreloaded Completed;

protected:

	/** Called from asset manager */
	virtual void HandleLoadCompleted() override;
};