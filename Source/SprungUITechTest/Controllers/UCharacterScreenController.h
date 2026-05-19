// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SprungUITechTest/Data/CharacterData.h"
#include "UCharacterScreenController.generated.h"

class UCharacterRegistrySubsystem;
class UPanelWidget;
class UWrapBox;
class UCharacterCardWidget;
class UClassButtonWidget;
class APlayerController;

/**
*	UCharacterScreenController
	Owns both the screen state and the widget lifecycle for the character
    selection screen.
*   State  — active class filter, show-locked flag, selected character ID, derived filtered character list.
*	Widgets — character card pool, class buttons, references to grid panels.
 */

UCLASS()
class SPRUNGUITECHTEST_API UCharacterScreenController : public UObject
{
	GENERATED_BODY()

public:
	void Initialize(
		UWrapBox* CharacterWrapBox,
		UWrapBox* InClassContainer,
		TSubclassOf<UCharacterCardWidget> InCardClass,
		TSubclassOf<UClassButtonWidget> InButtonClass);

	void SetClassFilter(ECharacterClass InClass);

	void SetShowLocked(bool bInShowLocked);

	void SelectCharacter(FName CharacterId);

	// ── Accessors ─────────────────────────────────────────────────────────

	FName GetSelectedCharacterId() const { return SelectedId; }
	ECharacterClass GetActiveClass() const { return ActiveClass; }
	bool GetShowLocked() const { return bShowLocked; }

private:
	// ── State ─────────────────────────────────────────────────────────────

	void RefreshFilter();

	ECharacterClass ActiveClass = ECharacterClass::All;
	bool bShowLocked = true;
	bool bHasInitialized = false;
	FName SelectedId = NAME_None;
	TArray<FCharacterData> FilteredCharacters;
	
	// ── Widget lifecycle ──────────────────────────────────────────────────

	void RebuildGrid();
	void CreateClassButtons();
	void SetActiveClassButton(ECharacterClass ClassType);
	void UpdateSelectedCard(FName NewSelectedId);

	UCharacterCardWidget* AcquireCard();
	void ReturnAllCardsToPool();
	void BindCardDelegates(UCharacterCardWidget* Card);
	void BindClassButtonDelegates(UClassButtonWidget* Button);

	UFUNCTION()
	void HandleCardClicked(FName CharacterId);

	UFUNCTION()
	void HandleClassButtonClicked(ECharacterClass ClassType);
	
	// ── Dependencies ──────────────────────────────────────────────────────

	UPROPERTY()
	TObjectPtr<UCharacterRegistrySubsystem> CharacterRegistry;
	
	UPROPERTY()
	TObjectPtr<APlayerController> PlayerController;

	UPROPERTY()
	TObjectPtr<UWrapBox> CharacterWrapBox;

	UPROPERTY()
	TObjectPtr<UWrapBox> ClassWrapBox;

	TSubclassOf<UCharacterCardWidget> CharacterCardClass;
	TSubclassOf<UClassButtonWidget> ClassButtonClass;

	// ── Pools ─────────────────────────────────────────────────────────────

	// Cards currently displayed in the grid.
	UPROPERTY()
	TArray<TObjectPtr<UCharacterCardWidget>> ActiveCards;

	// Cards removed from the grid but kept alive for reuse.
	UPROPERTY()
	TArray<TObjectPtr<UCharacterCardWidget>> PooledCards;

	// Class filter buttons — created once, never pooled.
	UPROPERTY()
	TArray<TObjectPtr<UClassButtonWidget>> ClassButtons;

	TMap<FName, TObjectPtr<UCharacterCardWidget>> CharacterIdToCard;

	FName CurrentSelectedId;
};
