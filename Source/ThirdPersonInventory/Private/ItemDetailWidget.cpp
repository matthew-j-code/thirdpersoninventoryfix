// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemDetailWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Inventory/InventoryItem.h"



void UItemDetailWidget::NativeConstruct()
{
	Super::NativeConstruct();
	ClearDisplay();
}

void UItemDetailWidget::SetItemData(const FInventorySlot& SlotData)
{
	CurrentSlotData = SlotData;
	UpdateDisplay();
}

void UItemDetailWidget::UpdateDisplay()
{
	if (CurrentSlotData.IsEmpty())
	{
		ClearDisplay();
		return;
	}

	const FInventoryItem& Item = CurrentSlotData.Item;

	if (LargeItemIcon && Item.Icon)
	{
		LargeItemIcon->SetBrushFromTexture(Item.Icon);
		LargeItemIcon->SetVisibility(ESlateVisibility::Visible);
	}
	else if (LargeItemIcon)
	{
		LargeItemIcon->SetBrush(FSlateBrush());
		LargeItemIcon->SetVisibility(ESlateVisibility::Hidden);
	}

	if (ItemNameText)
		ItemNameText->SetText(FText::FromString(Item.ItemName));

	if (ItemDescriptionText)
		ItemDescriptionText->SetText(FText::FromString(Item.ItemDescription));

	if (ItemTypeText)
	{
		FString TypeString;

		switch (Item.ItemType)
		{
		case EItemType::Weapon: TypeString = TEXT("Weapon"); break;
		case EItemType::Armour: TypeString = TEXT("Armour"); break;
		case EItemType::Misc: TypeString = TEXT("Miscellaneous"); break;
		}
		ItemTypeText->SetText(FText::FromString(TypeString));
	}

	if (ItemValueText)
		ItemValueText->SetText(FText::FromString(FString::Printf(TEXT("Value: %d"), Item.Value)));

	if (ItemQuantityText)
		ItemQuantityText->SetText(FText::FromString(FString::Printf(TEXT("Quantity: %d"), CurrentSlotData.CurrentQuantity)));
}

void UItemDetailWidget::ClearDisplay()
{
	if (LargeItemIcon)
	{
		LargeItemIcon->SetBrush(FSlateBrush());
		LargeItemIcon->SetVisibility(ESlateVisibility::Hidden);
	}

	if (ItemNameText)
		ItemNameText->SetText(FText::FromString(TEXT("No Item Selected")));

	if (ItemDescriptionText)
		ItemDescriptionText->SetText(FText::GetEmpty());

	if (ItemTypeText)
		ItemTypeText->SetText(FText::GetEmpty());

	if (ItemValueText)
		ItemValueText->SetText(FText::GetEmpty());

	if (ItemQuantityText)
		ItemQuantityText->SetText(FText::GetEmpty());

}