// Fill out your copyright notice in the Description page of Project Settings.


#include "ClassButtonWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/StreamableManager.h"
#include "Engine/AssetManager.h"
#include "Kismet/KismetTextLibrary.h"

void UClassButtonWidget::NativeConstruct()
{
    Super::NativeConstruct();
 
    if (ClassSelectButton)
    {        
        ClassSelectButton->OnClicked.AddDynamic(this,   &ThisClass::HandleClicked);
        ClassSelectButton->OnHovered.AddDynamic(this,   &ThisClass::HandleHovered);
        ClassSelectButton->OnUnhovered.AddDynamic(this, &ThisClass::HandleUnhovered);
    }
}
 
void UClassButtonWidget::InitializeClassButton(const FCharacterClassData& InData)
{
    ClassData = InData;
 
    if (ClassText)
    {
        ClassText->SetText(UKismetTextLibrary::TextToUpper(ClassData.ClassName));
    }
    if (IconImage)
    {
        IconImage->SetBrushFromTexture(ClassData.Icon.Get());
    }
 
    RequestIconLoad();
}
 
void UClassButtonWidget::SetActive(bool bInActive)
{
    if (bActive == bInActive) { return; }
 
    bActive = bInActive;
    BP_OnActiveChanged(bActive);
}
 
// ─────────────────────────────────────────────────────────────────────────────
 
void UClassButtonWidget::HandleClicked()
{
    OnClassButtonClicked.Broadcast(ClassData.ClassType);
}
 
void UClassButtonWidget::HandleHovered()
{
    BP_OnHovered();
}
 
void UClassButtonWidget::HandleUnhovered()
{
    BP_OnUnhovered();
}
 
void UClassButtonWidget::RequestIconLoad()
{
    if (IconLoadHandle.IsValid())
    {
        IconLoadHandle->CancelHandle();
        IconLoadHandle.Reset();
    }
 
    if (ClassData.Icon.IsNull())
    {
        if (IconImage) { IconImage->SetBrushFromTexture(nullptr); }
        return;
    }
 
    if (ClassData.Icon.IsValid())
    {
        if (IconImage) { IconImage->SetBrushFromTexture(ClassData.Icon.Get()); }
        return;
    }
 
    TWeakObjectPtr<UClassButtonWidget> WeakThis(this);
    TSoftObjectPtr<UTexture2D>         SoftIcon = ClassData.Icon;
 
    IconLoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
        SoftIcon.ToSoftObjectPath(),
        [WeakThis, SoftIcon]()
        {
            if (UClassButtonWidget* Widget = WeakThis.Get())
            {
                if (Widget->IconImage)
                {
                    Widget->IconImage->SetBrushFromTexture(SoftIcon.Get());
                }
            }
        });
}