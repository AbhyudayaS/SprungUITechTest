// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UISettings.generated.h"

class UGameDataAsset;

UCLASS(Config = Game, DefaultConfig,
	   Meta = (DisplayName = "Sprung UI Settings"))
class SPRUNGUITECHTEST_API UUISettings  : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	// Appears under Project Settings → Game → Sprung UI Settings.
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly,
			  Category = "Data")
	TSoftObjectPtr<UGameDataAsset> GameDataAsset;

	static const UUISettings* Get()
	{
		return GetDefault<UUISettings>();
	}
};
