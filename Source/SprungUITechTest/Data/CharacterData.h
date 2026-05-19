// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include"Engine/DataTable.h"
#include"CharacterData.generated.h"

// ─────────────────────────────────────────────────────────────────────────────
// ECharacterClass
//   'All' is a filter  used by category buttons and the selection
//   service. Individual FCharacterData rows should never use All as their class.
// ─────────────────────────────────────────────────────────────────────────────
UENUM(BlueprintType)
enum class ECharacterClass : uint8
{
	All      UMETA(DisplayName = "All"),
	Support  UMETA(DisplayName = "Support"),
	Tank     UMETA(DisplayName = "Tank"),
	Brawler  UMETA(DisplayName = "Brawler"),
	Assassin UMETA(DisplayName = "Assassin")
};

 
// ─────────────────────────────────────────────────────────────────────────────
// FCharacterData  
// ─────────────────────────────────────────────────────────────────────────────
USTRUCT(BlueprintType)
struct FCharacterData : public FTableRowBase
{
	GENERATED_BODY()
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FName CharacterId;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FText DisplayName;
 
	// Must be Support / Tank / Brawler / Assassin — never All.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	ECharacterClass CharacterClass = ECharacterClass::Support;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	bool bLocked = false;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FText CharacterLevel ;
 
	// Soft reference avoids hard-loading every texture at DataTable load time.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	TSoftObjectPtr<UTexture2D> Portrait;
};

// ─────────────────────────────────────────────────────────────────────────────
// FCharacterClassData  
// ─────────────────────────────────────────────────────────────────────────────
USTRUCT(BlueprintType)
struct FCharacterClassData : public FTableRowBase
{
	GENERATED_BODY()
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Class")
	FName ClassId;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Class")
	FText ClassName;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Class")
	TSoftObjectPtr<UTexture2D> Icon;
 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Class")
	ECharacterClass ClassType = ECharacterClass::All;
};