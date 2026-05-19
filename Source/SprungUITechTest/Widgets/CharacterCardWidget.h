// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/StreamableManager.h"
#include "Engine/AssetManager.h"
#include "SprungUITechTest/Data/CharacterData.h"
#include "CharacterCardWidget.generated.h"


class UButton;
class UImage;
class UTextBlock;
class UOverlay;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnCharacterCardClicked, FName /*CharacterId*/);

UCLASS()
class SPRUNGUITECHTEST_API UCharacterCardWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
 
	void SetCharacterData(const FCharacterData& InData, TSoftObjectPtr<UTexture2D> InClassIcon);
	void SetSelected(bool bInSelected);
	void CardAction();
	FOnCharacterCardClicked OnCharacterCardClicked;
protected:
 
	UFUNCTION(BlueprintImplementableEvent, Category = "Card|State")
	void BP_OnSelectedChanged(bool bSelected);
 
	UFUNCTION(BlueprintImplementableEvent, Category = "Card|State")
	void BP_OnLockedChanged(bool bLocked);
 
	UFUNCTION(BlueprintImplementableEvent, Category = "Card|State")
	void BP_OnHovered();
 
	UFUNCTION(BlueprintImplementableEvent, Category = "Card|State")
	void BP_OnUnhovered();

	UFUNCTION(BlueprintImplementableEvent, Category = "Card|State")
	void BP_OnCardAction();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SelectButton;
 
	UPROPERTY(BlueprintReadOnly,meta = (BindWidget))
	TObjectPtr<UImage> PortraitImage;

	UPROPERTY(BlueprintReadOnly,meta = (BindWidget))
	TObjectPtr<UImage> ClassIcon;
 
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CharacterNameText;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CharacterPointsText;
 
private:
	
	bool bIsLocked = false;
	
	UFUNCTION()
	void HandleClicked();
 
	UFUNCTION()
	void HandleHovered();
 
	UFUNCTION()
	void HandleUnhovered();
 
	void RequestPortraitLoad();
 
	FCharacterData CharacterData;
 
	TSharedPtr<FStreamableHandle> PortraitLoadHandle;
};
