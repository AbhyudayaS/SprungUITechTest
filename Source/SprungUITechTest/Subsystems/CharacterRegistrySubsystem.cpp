// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterRegistrySubsystem.h"
#include "SprungUITechTest/Settings/UISettings.h"
#include "SprungUITechTest/Data/GameDataAsset.h"
#include "SprungUITechTest/Utility/DataTableUtility.h"


void UCharacterRegistrySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	const UUISettings* Settings = UUISettings::Get();
	if (!Settings)
	{
		UE_LOG(LogTemp, Error,
			TEXT("CharacterRegistrySubsystem: UUISettings not found."));
		return;
	}
	if (Settings->GameDataAsset.IsNull())
	{
		UE_LOG(LogTemp, Error,
			TEXT("CharacterRegistrySubsystem: GameDataAsset is not set. "
				 "Assign it in Project Settings → Game → Sprung UI Settings."));
		return;
	}
	
	UGameDataAsset* Asset = Settings->GameDataAsset.LoadSynchronous();
	if (!IsValid(Asset))
	{
		UE_LOG(LogTemp, Error,
			TEXT("CharacterRegistrySubsystem: Failed to load GameDataAsset."));
		return;
	}
 
	LoadData(Asset);
}

void UCharacterRegistrySubsystem::LoadData(UGameDataAsset* Asset)
{
	CachedCharacters.Empty();
	CachedCharacterClasses.Empty();
	CharacterById.Empty();
	CharactersByClass.Empty();
	bDataLoaded = false;

	CachedCharacters =
		DataTableUtility::ReadRows<FCharacterData>(Asset->CharacterDataTable);
	CachedCharacterClasses =
		DataTableUtility::ReadRows<FCharacterClassData>(Asset->CharacterClassDataTable);
	BuildLookupMaps();
	bDataLoaded = true;

	
	UE_LOG(LogTemp, Log,
		TEXT("CharacterRegistrySubsystem: loaded %d characters, %d classes."),
		CachedCharacters.Num(), CachedCharacterClasses.Num());
	
}

void UCharacterRegistrySubsystem::BuildLookupMaps()
{
	CharacterById.Reserve(CachedCharacters.Num());
	for (const FCharacterData& Char : CachedCharacters)
	{
		CharacterById.Add(Char.CharacterId, Char);
		CharactersByClass.FindOrAdd(Char.CharacterClass).Add(Char);
	}
}

/*
 * Accessors
 */

const TArray<FCharacterData>& UCharacterRegistrySubsystem::GetAllCharacters() const
{
	return CachedCharacters;
}

const TArray<FCharacterClassData>& UCharacterRegistrySubsystem::GetAllCharacterClasses() const
{
   return CachedCharacterClasses;
}

const TArray<FCharacterData>& UCharacterRegistrySubsystem::GetCharactersByClass(ECharacterClass CharacterClass) const
{
	const TArray<FCharacterData>* Found = CharactersByClass.Find(CharacterClass);
	return Found ? *Found : EmptyArray;
}

const FCharacterData* UCharacterRegistrySubsystem::GetCharacterById(FName CharacterId) const
{
		return CharacterById.Find(CharacterId);
}



