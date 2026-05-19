// Fill out your copyright notice in the Description page of Project Settings.


#include "UCharacterScreenController.h"
#include "Components/PanelWidget.h"
#include "Components/WrapBox.h"
#include "SprungUITechTest/Subsystems/CharacterRegistrySubsystem.h"
#include "SprungUITechTest/Widgets/CharacterCardWidget.h"
#include "SprungUITechTest/Widgets/ClassButtonWidget.h"

void UCharacterScreenController::Initialize(UWrapBox* InCharacterGrid, UWrapBox* InClassContainer,
                                            TSubclassOf<UCharacterCardWidget> InCardClass,
                                            TSubclassOf<UClassButtonWidget> InButtonClass)
{
	UGameInstance* GI = GetWorld()->GetGameInstance();
	CharacterRegistry = GI->GetSubsystem<UCharacterRegistrySubsystem>();
	
	if (!CharacterRegistry || !CharacterRegistry->IsDataLoaded())
	{
		UE_LOG(LogTemp, Error, TEXT("CharacterScreenController: CharacterRegistry not ready."));
		return;
	}
	PlayerController = GI->GetPrimaryPlayerController(false);
	CharacterWrapBox = InCharacterGrid;
	ClassWrapBox = InClassContainer;
	CharacterCardClass = InCardClass;
	ClassButtonClass = InButtonClass;

	CreateClassButtons();
	RefreshFilter();
}

// ─────────────────────────────────────────────────────────────────────────────
// Public API
// ─────────────────────────────────────────────────────────────────────────────
 
void UCharacterScreenController::SetClassFilter(ECharacterClass InClass)
{
	if (ActiveClass == InClass) { return; }
 
	ActiveClass = InClass;
	SetActiveClassButton(ActiveClass);
	RefreshFilter();
}
 
void UCharacterScreenController::SetShowLocked(bool bInShowLocked)
{
	if (bShowLocked == bInShowLocked) { return; }
 
	bShowLocked = bInShowLocked;
	RefreshFilter();
}
 
void UCharacterScreenController::SelectCharacter(FName CharacterId)
{
	if (SelectedId == CharacterId) { return; }
 
	UpdateSelectedCard(CharacterId);
	SelectedId = CharacterId;
}

// ─────────────────────────────────────────────────────────────────────────────
// State — filter and selection
// ─────────────────────────────────────────────────────────────────────────────
 
void UCharacterScreenController::RefreshFilter()
{
	FilteredCharacters.Empty();
 
	if (!CharacterRegistry) { return; }
 
	const TArray<FCharacterData>& Source =
		(ActiveClass == ECharacterClass::All)
		? CharacterRegistry->GetAllCharacters()
		: CharacterRegistry->GetCharactersByClass(ActiveClass);
 
	FilteredCharacters.Reserve(Source.Num());
 
	for (const FCharacterData& Char : Source)
	{
		if (!bShowLocked && Char.bLocked) { continue; }
		FilteredCharacters.Add(Char);
	}

	// Activate the first card
	if (!bHasInitialized && FilteredCharacters.Num() > 0)
	{		
		SelectedId       = FilteredCharacters[0].CharacterId;
		bHasInitialized  = true;
	}
	RebuildGrid();
}


// ─────────────────────────────────────────────────────────────────────────────
// Widget lifecycle — grid
// ─────────────────────────────────────────────────────────────────────────────
 
void UCharacterScreenController::RebuildGrid()
{
    ReturnAllCardsToPool();
    CharacterIdToCard.Empty();
    CurrentSelectedId = SelectedId;
 
    for (const FCharacterData& CharData : FilteredCharacters)
    {
        UCharacterCardWidget* Card = AcquireCard();
        if (!Card)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("CharacterScreenController::RebuildGrid — AcquireCard returned null."));
            continue;
        }

    	// Find the matching class data in the cached array
    	TSoftObjectPtr<UTexture2D> ClassIcon;
    	const TArray<FCharacterClassData>& AllClasses = CharacterRegistry->GetAllCharacterClasses();
    	if (const FCharacterClassData* ClassData = AllClasses.FindByPredicate(
			[&CharData](const FCharacterClassData& C)
			{
				return C.ClassType == CharData.CharacterClass;
			}))
    	{
    		ClassIcon = ClassData->Icon;
    	}
        Card->SetCharacterData(CharData, ClassIcon);
        Card->SetSelected(CharData.CharacterId == SelectedId);
        Card->SetVisibility(ESlateVisibility::Visible);
    	CharacterWrapBox->AddChild(Card);
    	Card->CardAction();
        ActiveCards.Add(Card);
        CharacterIdToCard.Add(CharData.CharacterId, Card);
    }
}
 
void UCharacterScreenController::UpdateSelectedCard(FName NewSelectedId)
{
    if (CurrentSelectedId == NewSelectedId) { return; }
 
    if (TObjectPtr<UCharacterCardWidget>* Prev = CharacterIdToCard.Find(CurrentSelectedId))
    {
        (*Prev)->SetSelected(false);
    }
 
    if (TObjectPtr<UCharacterCardWidget>* Next = CharacterIdToCard.Find(NewSelectedId))
    {
        (*Next)->SetSelected(true);
    }
 
    CurrentSelectedId = NewSelectedId;
}

// ─────────────────────────────────────────────────────────────────────────────
// Widget lifecycle — class buttons
// ─────────────────────────────────────────────────────────────────────────────
 
void UCharacterScreenController::CreateClassButtons()
{
    if (ClassButtons.Num() > 0) { return; }
 
    for (const FCharacterClassData& ClassData : CharacterRegistry->GetAllCharacterClasses())
    {
        UClassButtonWidget* Button =
            CreateWidget<UClassButtonWidget>(PlayerController, ClassButtonClass);
 
        if (!Button)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("CharacterScreenController::CreateClassButtons — "
                     "failed to create button for '%s'."),
                *ClassData.ClassName.ToString());
            continue;
        }
 
        Button->InitializeClassButton(ClassData);
        BindClassButtonDelegates(Button);
        ClassWrapBox->AddChild(Button);
        ClassButtons.Add(Button);
    }
 
    // Activate the first button (expected to be 'All') by default.
    if (ClassButtons.Num() > 0)
    {
        ClassButtons[0]->SetActive(true);
    }
}
 
void UCharacterScreenController::SetActiveClassButton(ECharacterClass ClassType)
{
    for (UClassButtonWidget* Button : ClassButtons)
    {
        if (Button)
        {
            Button->SetActive(Button->GetClassType() == ClassType);
        }
    }
}
 
// ─────────────────────────────────────────────────────────────────────────────
// Card pool
// ─────────────────────────────────────────────────────────────────────────────
 
UCharacterCardWidget* UCharacterScreenController::AcquireCard()
{
    if (PooledCards.Num() > 0)
    {
        return PooledCards.Pop(EAllowShrinking::No);
    }
 
    UCharacterCardWidget* New =
        CreateWidget<UCharacterCardWidget>(PlayerController, CharacterCardClass);
 
    if (New)
    {
        BindCardDelegates(New);
    }
 
    return New;
}
 
void UCharacterScreenController::ReturnAllCardsToPool()
{
    for (UCharacterCardWidget* Card : ActiveCards)
    {
        if (!Card) { continue; }
        Card->RemoveFromParent();
        Card->SetSelected(false);
        PooledCards.Add(Card);
    }
 
    ActiveCards.Empty();
}
 
// ─────────────────────────────────────────────────────────────────────────────
// Delegate binding  
// ─────────────────────────────────────────────────────────────────────────────
 
void UCharacterScreenController::BindCardDelegates(UCharacterCardWidget* Card)
{
    if (!Card) { return; }
    Card->OnCharacterCardClicked.RemoveAll(this);
    Card->OnCharacterCardClicked.AddUObject(this, &ThisClass::HandleCardClicked);
}
 
void UCharacterScreenController::BindClassButtonDelegates(UClassButtonWidget* Button)
{
    if (!Button) { return; }
    Button->OnClassButtonClicked.RemoveAll(this);
    Button->OnClassButtonClicked.AddUObject(this, &ThisClass::HandleClassButtonClicked);
}

void UCharacterScreenController::HandleCardClicked(FName CharacterId)
{
    SelectCharacter(CharacterId);
}
 
void UCharacterScreenController::HandleClassButtonClicked(ECharacterClass ClassType)
{
    SetClassFilter(ClassType);
}
 