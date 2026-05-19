// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterSelectionWidget.h"
#include "Components/CheckBox.h"
#include "SprungUITechTest/Controllers/UCharacterScreenController.h"


void UCharacterSelectionWidget::NativeConstruct()
{
	Super::NativeConstruct();
	// ── 2. Create and initialise the screen controller ────────────────────
	//   The controller owns both state and widget lifecycle from here on.

	Controller = NewObject<UCharacterScreenController>(this);
	Controller->Initialize(
		CharacterWrapBox,
		ClassWrapBox,
		CharacterCardClass,
		ClassButtonClass);

	// ── 3. Wire the Show Locked checkbox ──────────────────────────────────

	if (ShowLockedCheckBox)
	{
		// Default: checked = show all characters including locked ones.
		ShowLockedCheckBox->SetIsChecked(true);
		ShowLockedCheckBox->OnCheckStateChanged.AddDynamic(
			this, &ThisClass::HandleShowLockedChanged);
	}
}
void UCharacterSelectionWidget::HandleShowLockedChanged(bool bIsChecked)
{
	if (Controller)
	{
		Controller->SetShowLocked(bIsChecked);
	}
}