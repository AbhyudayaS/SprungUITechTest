// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterCardWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "Engine/StreamableManager.h"
#include "Engine/AssetManager.h"
#include "Kismet/KismetTextLibrary.h"

void UCharacterCardWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SelectButton)
	{
		SelectButton->OnClicked.AddDynamic(this, &ThisClass::HandleClicked);
		SelectButton->OnHovered.AddDynamic(this, &ThisClass::HandleHovered);
		SelectButton->OnUnhovered.AddDynamic(this, &ThisClass::HandleUnhovered);
	}
}

void UCharacterCardWidget::SetCharacterData(const FCharacterData& InData, TSoftObjectPtr<UTexture2D> InClassIcon)
{
	CharacterData = InData;

	if (CharacterNameText)
	{
		CharacterNameText->SetText(UKismetTextLibrary::TextToUpper(CharacterData.DisplayName));
	}

	if (CharacterPointsText)
	{
		CharacterPointsText->SetText(CharacterData.CharacterLevel);
	}

	if (ClassIcon)
	{
		if (InClassIcon.IsValid())
		{
			ClassIcon->SetBrushFromTexture(InClassIcon.Get());
		}
		else if (!InClassIcon.IsNull())
		{
			TWeakObjectPtr<UCharacterCardWidget> WeakThis(this);
			TSoftObjectPtr<UTexture2D> SoftIcon = InClassIcon;

			UAssetManager::GetStreamableManager().RequestAsyncLoad(
				SoftIcon.ToSoftObjectPath(),
				[WeakThis, SoftIcon]()
				{
					if (UCharacterCardWidget* Widget = WeakThis.Get())
					{
						if (Widget->ClassIcon)
						{
							Widget->ClassIcon->SetBrushFromTexture(SoftIcon.Get());
						}
					}
				});
		}
	}

	bIsLocked = CharacterData.bLocked;
	
	BP_OnLockedChanged(CharacterData.bLocked);

	RequestPortraitLoad();
}

void UCharacterCardWidget::SetSelected(bool bInSelected)
{
	BP_OnSelectedChanged(bInSelected);
}

// ─────────────────────────────────────────────────────────────────────────────

void UCharacterCardWidget::HandleClicked()
{
	OnCharacterCardClicked.Broadcast(CharacterData.CharacterId);
}

void UCharacterCardWidget::HandleHovered()
{
	BP_OnHovered();
}

void UCharacterCardWidget::HandleUnhovered()
{
	BP_OnUnhovered();
}

void UCharacterCardWidget::RequestPortraitLoad()
{
	if (PortraitLoadHandle.IsValid())
	{
		PortraitLoadHandle->CancelHandle();
		PortraitLoadHandle.Reset();
	}

	if (CharacterData.Portrait.IsNull())
	{
		if (PortraitImage) { PortraitImage->SetBrushFromTexture(nullptr); }
		return;
	}

	if (CharacterData.Portrait.IsValid())
	{
		if (PortraitImage) { PortraitImage->SetBrushFromTexture(CharacterData.Portrait.Get()); }
		return;
	}

	TWeakObjectPtr<UCharacterCardWidget> WeakThis(this);
	TSoftObjectPtr<UTexture2D> SoftPortrait = CharacterData.Portrait;

	PortraitLoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
		SoftPortrait.ToSoftObjectPath(),
		[WeakThis, SoftPortrait]()
		{
			if (UCharacterCardWidget* Widget = WeakThis.Get())
			{
				if (Widget->PortraitImage)
				{
					Widget->PortraitImage->SetBrushFromTexture(SoftPortrait.Get());
				}
			}
		});
}
