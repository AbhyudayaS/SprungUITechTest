// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameDataAsset.generated.h"

class UDataTable;

UCLASS(BlueprintType)
class SPRUNGUITECHTEST_API UGameDataAsset: public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// Rows: FCharacterData
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TObjectPtr<UDataTable> CharacterDataTable;
 
	// Rows: FCharacterClassData  (put the 'All' entry first)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TObjectPtr<UDataTable> CharacterClassDataTable;
};
