// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Inventory/InventorySlot.h"
#include "ItemDetailWidget.generated.h"

/**
 *
 */
UCLASS(BlueprintType, Blueprintable)
class THIRDPERSONINVENTORY_API UItemDetailWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
		class UImage* LargeItemIcon;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* ItemNameText;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* ItemDescriptionText;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* ItemTypeText;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* ItemValueText;

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* ItemQuantityText;

	UFUNCTION(BlueprintCallable, Category = "Item Detail")
	void SetItemData(const FInventorySlot& SlotData);

	UFUNCTION(BlueprintCallable, Category = "Item Detail")
	void ClearDisplay();

protected:
	virtual void NativeConstruct() override;

private:
	void UpdateDisplay();
	
	UPROPERTY()
	FInventorySlot CurrentSlotData;
	
};
