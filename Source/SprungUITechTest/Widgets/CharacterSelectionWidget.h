// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterSelectionWidget.generated.h"

class UPanelWidget;
class UScrollBox;
class UCheckBox;
class UWrapBox;
class UCharacterScreenController;
class UCharacterCardWidget;
class UClassButtonWidget;

/**
 * 
 */
UCLASS(Abstract)
class SPRUNGUITECHTEST_API UCharacterSelectionWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

protected:
	// ── Bound widgets ─────────────────────────────────────────────────────

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> CharacterScrollBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> CharacterWrapBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> ClassWrapBox;

	// Checked = show locked characters.  Unchecked = hide them.
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCheckBox> ShowLockedCheckBox;
	
	// ── Set in Blueprint defaults ─────────────────────────────────────────
 
	UPROPERTY(EditDefaultsOnly, Category = "UI|Classes")
	TSubclassOf<UCharacterCardWidget> CharacterCardClass;
 
	UPROPERTY(EditDefaultsOnly, Category = "UI|Classes")
	TSubclassOf<UClassButtonWidget> ClassButtonClass;
private:
 
	UFUNCTION()
	void HandleShowLockedChanged(bool bIsChecked);
 
	UPROPERTY()
	TObjectPtr<UCharacterScreenController> Controller;
};
