// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryWidget.h"
#include "InventorySlotWidget.h"
#include "ItemDetailWidget.h"   
#include "Components/UniformGridPanel.h"
#include "Components/Button.h"
#include "Components/Widget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"

void UInventoryWidget::NativeConstruct()
{
	UE_LOG(LogTemp, Warning, TEXT("=== UInventoryWidget::NativeConstruct() START ==="));

	Super::NativeConstruct();

	// CRITICAL: Validate all widget bindings
	if (!InventoryGrid)
	{
		UE_LOG(LogTemp, Error, TEXT("CRITICAL ERROR: InventoryGrid is NULL! Check Widget Bindings in Blueprint!"));
		return;
	}

	if (!AllButton || !WeaponButton || !ArmourButton || !MiscButton)
	{
		UE_LOG(LogTemp, Error, TEXT("CRITICAL ERROR: One or more filter buttons is NULL! Check Widget Bindings!"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("All widget bindings validated successfully"));

	// Initialize state
	CurrentFilter = EItemType::Misc;
	bShowingAllItems = true;
	SelectedSlotIndex = -1;
	SlotsPerRow = 5;

	// Bind button events
	AllButton->OnClicked.AddDynamic(this, &UInventoryWidget::OnAllButtonClicked);
	WeaponButton->OnClicked.AddDynamic(this, &UInventoryWidget::OnWeaponButtonClicked);
	ArmourButton->OnClicked.AddDynamic(this, &UInventoryWidget::OnArmourButtonClicked);
	MiscButton->OnClicked.AddDynamic(this, &UInventoryWidget::OnMiscButtonClicked);

	UE_LOG(LogTemp, Warning, TEXT("Button bindings complete"));
}

void UInventoryWidget::NativeDestruct()
{
	if (InventoryComponent)
	{
		InventoryComponent->OnInventoryUpdated.RemoveDynamic(this, &UInventoryWidget::OnInventoryUpdated);
	}
	Super::NativeDestruct();
}

void UInventoryWidget::SetInventoryComponent(UInventoryComponent* InInventoryComponent)
{
	UE_LOG(LogTemp, Warning, TEXT("SetInventoryComponent called"));

	if (!InInventoryComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("SetInventoryComponent: InInventoryComponent is NULL!"));
		return;
	}

	InventoryComponent = InInventoryComponent;

	// Bind to inventory updates
	InventoryComponent->OnInventoryUpdated.AddDynamic(this, &UInventoryWidget::OnInventoryUpdated);

	UE_LOG(LogTemp, Warning, TEXT("Inventory component set, about to create slot widgets"));

	// Create the slot widgets
	CreateSlotWidgets();

	// Initial refresh
	RefreshInventory();

	UE_LOG(LogTemp, Warning, TEXT("SetInventoryComponent complete"));
}

void UInventoryWidget::OpenInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("=== OpenInventory called ==="));

	// Make widget visible
	SetVisibility(ESlateVisibility::Visible);

	// Force layout update
	InvalidateLayoutAndVolatility();
	ForceLayoutPrepass();

	// Set input mode
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = true;

		UE_LOG(LogTemp, Warning, TEXT("Input mode set, mouse cursor shown"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("OpenInventory: Could not get PlayerController!"));
	}

	RefreshInventory();

	UE_LOG(LogTemp, Warning, TEXT("OpenInventory complete - Visibility: %d"), (int32)GetVisibility());
}

void UInventoryWidget::CloseInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("CloseInventory called"));

	SetVisibility(ESlateVisibility::Collapsed);

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}

	ClearSelection();
}

void UInventoryWidget::TogglingInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("TogglingInventory - Current visibility: %d"), (int32)GetVisibility());

	if (GetVisibility() == ESlateVisibility::Visible)
	{
		CloseInventory();
	}
	else
	{
		OpenInventory();
	}
}

void UInventoryWidget::SelectItem(int32 SlotIndex)
{
	SelectedSlotIndex = SlotIndex;

	for (int32 i = 0; i < SlotWidgets.Num(); i++)
	{
		if (SlotWidgets[i])
		{
			bool bIsSelected = (i == SlotIndex);
			SlotWidgets[i]->SetSelected(bIsSelected);
		}
	}
}

void UInventoryWidget::ClearSelection()
{
	SelectedSlotIndex = -1;

	for (int32 i = 0; i < SlotWidgets.Num(); i++)
	{
		if (SlotWidgets[i])
		{
			SlotWidgets[i]->SetSelected(false);
		}
	}
}

void UInventoryWidget::FilterByType(EItemType ItemType)
{
	CurrentFilter = ItemType;
	bShowingAllItems = false;

	UpdateAllSlotHighlights();
}

void UInventoryWidget::ShowAllItems()
{
	bShowingAllItems = true;

	UpdateAllSlotHighlights();
}

void UInventoryWidget::RefreshInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("RefreshInventory called - SlotWidgets count: %d"), SlotWidgets.Num());

	for (int32 i = 0; i < SlotWidgets.Num(); i++)
	{
		UpdateSlotWidget(i);
	}

	UpdateAllSlotHighlights();
}

void UInventoryWidget::OnAllButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("All Button Clicked"));
	ShowAllItems();
}

void UInventoryWidget::OnWeaponButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Weapon Button Clicked"));
	FilterByType(EItemType::Weapon);
}

void UInventoryWidget::OnArmourButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Armour Button Clicked"));
	FilterByType(EItemType::Armour);
}

void UInventoryWidget::OnMiscButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Misc Button Clicked"));
	FilterByType(EItemType::Misc);
}

void UInventoryWidget::OnInventoryUpdated(int32 SlotIndex, FInventorySlot InventorySlot)
{
	UE_LOG(LogTemp, Warning, TEXT("OnInventoryUpdated: Slot %d"), SlotIndex);
	UpdateSlotWidget(SlotIndex);
}

void UInventoryWidget::CreateSlotWidgets()
{
	UE_LOG(LogTemp, Warning, TEXT("=== CreateSlotWidgets START ==="));

	// CRITICAL: Validate everything before proceeding
	if (!InventoryGrid)
	{
		UE_LOG(LogTemp, Error, TEXT("CreateSlotWidgets FAILED: InventoryGrid is NULL!"));
		return;
	}

	if (!SlotWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("CreateSlotWidgets FAILED: SlotWidgetClass is NULL! Set this in the Blueprint!"));
		return;
	}

	if (!InventoryComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("CreateSlotWidgets FAILED: InventoryComponent is NULL!"));
		return;
	}

	// Clear existing slots
	InventoryGrid->ClearChildren();
	SlotWidgets.Empty();

	int32 TotalSlots = InventoryComponent->GetMaxSlots();
	UE_LOG(LogTemp, Warning, TEXT("Creating %d slot widgets"), TotalSlots);

	for (int32 i = 0; i < TotalSlots; i++)
	{
		UInventorySlotWidget* NewSlot = CreateWidget<UInventorySlotWidget>(this, SlotWidgetClass);

		if (!NewSlot)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to create slot widget %d!"), i);
			continue;
		}

		NewSlot->SetSlotIndex(i);
		NewSlot->SetParentInventoryWidget(this);

		int32 Row = i / SlotsPerRow;
		int32 Column = i % SlotsPerRow;

		InventoryGrid->AddChildToUniformGrid(NewSlot, Row, Column);
		SlotWidgets.Add(NewSlot);

		UpdateSlotWidget(i);

		UE_LOG(LogTemp, Log, TEXT("Created slot %d at Row=%d, Col=%d"), i, Row, Column);
	}

	UE_LOG(LogTemp, Warning, TEXT("CreateSlotWidgets COMPLETE: Created %d widgets"), SlotWidgets.Num());
}

void UInventoryWidget::UpdateSlotWidget(int32 SlotIndex)
{
	if (!IsValidSlotIndex(SlotIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("UpdateSlotWidget: Invalid slot index %d"), SlotIndex);
		return;
	}

	if (SlotIndex >= SlotWidgets.Num() || !SlotWidgets[SlotIndex])
	{
		UE_LOG(LogTemp, Warning, TEXT("UpdateSlotWidget: Slot widget %d is null or out of bounds"), SlotIndex);
		return;
	}

	UInventorySlotWidget* SlotWidget = SlotWidgets[SlotIndex];
	FInventorySlot SlotData = InventoryComponent->GetSlot(SlotIndex);

	SlotWidget->SetSlotData(SlotData);
}

void UInventoryWidget::UpdateAllSlotHighlights()
{
	for (int32 i = 0; i < SlotWidgets.Num(); i++)
	{
		if (SlotWidgets[i])
		{
			bool bShouldGlow = IsSlotHighlighted(i);
			SlotWidgets[i]->SetHighlighted(bShouldGlow);
		}
	}
}

bool UInventoryWidget::ShouldShowSlot(const FInventorySlot& InventorySlot) const
{
	if (bShowingAllItems)
		return true;

	if (InventorySlot.IsEmpty())
		return false;

	return (InventorySlot.Item.ItemType == CurrentFilter);
}

UInventorySlotWidget* UInventoryWidget::GetSlotWidget(int32 SlotIndex) const
{
	if (SlotIndex >= 0 && SlotIndex < SlotWidgets.Num())
	{
		return SlotWidgets[SlotIndex];
	}
	return nullptr;
}

bool UInventoryWidget::IsValidSlotIndex(int32 SlotIndex) const
{
	return InventoryComponent && (SlotIndex >= 0 && SlotIndex < InventoryComponent->GetMaxSlots());
}

bool UInventoryWidget::IsSlotHighlighted(int32 SlotIndex) const
{
	if (bShowingAllItems)
		return false;

	if (!InventoryComponent)
		return false;

	FInventorySlot InventorySlot = InventoryComponent->GetSlot(SlotIndex);

	if (InventorySlot.IsEmpty())
		return false;

	return (InventorySlot.Item.ItemType == CurrentFilter);
}

void UInventoryWidget::OnSlotClicked(int32 SlotIndex)
{
	SelectItem(SlotIndex);
}

void UInventoryWidget::UpdateFilterButtonStates()
{
	// Implementation for visual button state updates if needed
}

void UInventoryWidget::OnSlotDragStarted(int32 SlotIndex)
{
	// Implementation for drag start
}

void UInventoryWidget::OnSlotDragEnded(int32 SlotIndex, bool bWasSuccessful)
{
	// Implementation for drag end
}

void UInventoryWidget::HandleSlotClicked(UInventorySlotWidget* ClickedSlot) {
	if (!ClickedSlot) return;

	int32 SlotIndex = ClickedSlot->GetSlotIndex();

	if (SelectedSlotIndex == SlotIndex)
	{
		ClearSelection();
		if (ItemDetailPanel)
			ItemDetailPanel->ClearDisplay();
	}
	else
	{
		SelectItem(SlotIndex);
		if (ItemDetailPanel && InventoryComponent)
		{
			FInventorySlot SlotData = InventoryComponent->GetSlot(SlotIndex);
			ItemDetailPanel->SetItemData(SlotData);
		}
	}
}