// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/StreamableManager.h"
#include "SprungUITechTest/Data/CharacterData.h"
#include "ClassButtonWidget.generated.h"

class UCheckBox;
class UButton;
class UImage;
class UTextBlock;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnClassButtonClicked, ECharacterClass);
/**
 * 
 */
UCLASS()
class SPRUNGUITECHTEST_API UClassButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void InitializeClassButton(const FCharacterClassData& InData);

	// Drive the Active visual state.
	// CharacterScreenController deactivates the previous button first.
	void SetActive(bool bInActive);

	bool IsActive() const { return bActive; }
	ECharacterClass GetClassType() const { return ClassData.ClassType; }

	FOnClassButtonClicked OnClassButtonClicked;

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "ClassButton|State")
	void BP_OnActiveChanged(bool bIsActive);

	UFUNCTION(BlueprintImplementableEvent, Category = "ClassButton|State")
	void BP_OnHovered();

	UFUNCTION(BlueprintImplementableEvent, Category = "ClassButton|State")
	void BP_OnUnhovered();

	UPROPERTY(BlueprintReadOnly,meta = (BindWidget))
	TObjectPtr<UButton> ClassSelectButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> IconImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ClassText;

private:
	UFUNCTION()
	void HandleClicked();

	UFUNCTION()
	void HandleHovered();

	UFUNCTION()
	void HandleUnhovered();

	void RequestIconLoad();

	FCharacterClassData ClassData;
	bool bActive = false;

	TSharedPtr<FStreamableHandle> IconLoadHandle;
};
