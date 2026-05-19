// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SprungUITechTest/Data/CharacterData.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CharacterRegistrySubsystem.generated.h"

class UGameDataAsset;
/**
	UCharacterRepositorySubsystem
	Read-only data store. On Initialize() it reads USprungUISettings to find
	the GameDataAsset, loads it synchronously and caches the DataTable rows
*/
UCLASS()
class SPRUNGUITECHTEST_API UCharacterRegistrySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	const TArray<FCharacterData>& GetAllCharacters() const;
	
	const TArray<FCharacterClassData>& GetAllCharacterClasses() const;
	
	// Returns the subset of characters matching CharacterClass.	
	const TArray<FCharacterData>& GetCharactersByClass(ECharacterClass CharacterClass) const;

	// Returns nullptr when CharacterId is not found.
	const FCharacterData* GetCharacterById(FName CharacterId) const;
	
	bool IsDataLoaded() const { return bDataLoaded; }

private:
	void LoadData(UGameDataAsset* Asset);
	void BuildLookupMaps();
	
	UPROPERTY()
	TArray<FCharacterData> CachedCharacters;

	UPROPERTY()
	TArray<FCharacterClassData> CachedCharacterClasses;

	TMap<FName, FCharacterData> CharacterById;
	
	TMap<ECharacterClass, TArray<FCharacterData>> CharactersByClass;
	
	TArray<FCharacterData> EmptyArray;

	bool bDataLoaded = false;
};
