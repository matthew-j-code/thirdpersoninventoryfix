// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/UniformGridPanel.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Inventory/InventoryItem.h"
#include "Inventory/InventoryComponent.h"
#include "InventorySlotWidget.h"
#include "ItemDetailWidget.h"
#include "InventoryWidget.generated.h"

/**
 * 
 */
class UInventorySlotWidget;
class UItemDetailWidget;

UCLASS(BlueprintType, Blueprintable)
class THIRDPERSONINVENTORY_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetInventoryComponent(UInventoryComponent* InInventoryComponent);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void OpenInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void CloseInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void TogglingInventory();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SelectItem(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ClearSelection();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void FilterByType(EItemType ItemType);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ShowAllItems();

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RefreshInventory();



protected:

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	UInventoryComponent* InventoryComponent;

	UPROPERTY(meta = (BindWidget))
	class UUniformGridPanel* InventoryGrid;

	UPROPERTY(meta = (BindWidget))
	class UButton* AllButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* WeaponButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* ArmourButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* MiscButton;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TSubclassOf<UInventorySlotWidget> SlotWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TSubclassOf<UItemDetailWidget> ItemDetailWidgetClass;

	UPROPERTY()
	TArray<UInventorySlotWidget*> SlotWidgets;

	UPROPERTY()
	UItemDetailWidget* CurrentDetailWidget;

	EItemType CurrentFilter;
	bool bShowingAllItems;

	int32 SelectedSlotIndex;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Layout")
	int32 SlotsPerRow = 5;

	UFUNCTION()
	void OnAllButtonClicked();

	UFUNCTION()
	void OnWeaponButtonClicked();

	UFUNCTION()
	void OnArmourButtonClicked();

	UFUNCTION()
	void OnMiscButtonClicked();

	UFUNCTION()
	void OnInventoryUpdated(int32 SlotIndex, FInventorySlot InventorySlot);

	void CreateSlotWidgets();

	void UpdateSlotWidget(int32 SlotIndex);

	void UpdateFilterButtonStates();

	void UpdateAllSlotHighlights();

	bool ShouldShowSlot(const FInventorySlot& InventorySlot) const;
	
	UInventorySlotWidget* GetSlotWidget(int32 SlotIndex) const;

	bool IsValidSlotIndex(int32 SlotIndex) const;

	UPROPERTY(meta = (BindWidget))
	class UItemDetailWidget* ItemDetailPanel;


	public:
		UFUNCTION(BlueprintPure, Category = "Inventory")
		int32 GetSelectedSlotIndex() const {return SelectedSlotIndex;}

		UFUNCTION(BlueprintPure, Category = "Inventory")
		UInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }

		UFUNCTION(BlueprintPure, Category = "Inventory")
		bool IsSlotHighlighted(int32 SlotIndex) const;

		UFUNCTION(BlueprintCallable, Category = "Inventory")
		void OnSlotClicked(int32 SlotIndex);

		UFUNCTION(BlueprintCallable, Category = "Inventory")
		void OnSlotDragStarted(int32 SlotIndex);

		UFUNCTION(BlueprintCallable, Category = "Inventory")
		void OnSlotDragEnded(int32 SlotIndex, bool bWasSuccessful);

		UFUNCTION()
		void HandleSlotClicked(class UInventorySlotWidget* ClickedSlot);

		

	
};
