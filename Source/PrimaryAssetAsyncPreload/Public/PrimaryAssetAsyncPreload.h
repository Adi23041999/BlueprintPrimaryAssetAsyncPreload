// Copyright (c) 2025 Adrian Koziol - Game Programmer.

#pragma once

#include "Modules/ModuleManager.h"

class FPrimaryAssetAsyncPreloadModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
