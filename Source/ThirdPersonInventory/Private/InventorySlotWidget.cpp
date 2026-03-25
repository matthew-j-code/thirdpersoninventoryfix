// Fill out your copyright notice in the Description page of Project Settings.


#include "InventorySlotWidget.h"
#include "InventoryWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInstanceDynamic.h" 

void UInventorySlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateAllDisplays();
}

void UInventorySlotWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UInventorySlotWidget::SetSlotIndex(int32 Index) {
	SlotIndex = Index;
}

int32 UInventorySlotWidget::GetSlotIndex() const
{
	return SlotIndex;
}

void UInventorySlotWidget::SetParentInventoryWidget(UInventoryWidget* Parent)
{
	ParentInventoryWidget = Parent;
}

void UInventorySlotWidget::SetSlotData(const FInventorySlot& SlotData)
{
	CurrentSlotData = SlotData;
	UpdateAllDisplays();
}

void UInventorySlotWidget::SetSelected(bool bSelected)
{
	if (bIsSelected == bSelected)
	{
		return;
	}

	bIsSelected = bSelected;
	UpdateBackgroundDisplay();
}

void UInventorySlotWidget::SetHighlighted(bool bHighlighted) {
	if (bIsHighlighted == bHighlighted)
	{
		return;
	}

	bIsHighlighted = bHighlighted;
	UpdateBackgroundDisplay();

	if (HoverOverlay) {
		if (bHighlighted) {
			HoverOverlay->SetVisibility(ESlateVisibility::Visible);
		}
		else {
			HoverOverlay->SetVisibility(ESlateVisibility::Hidden);
		}
		
	}
}

void UInventorySlotWidget::UpdateItemDisplay() {
	if (!ItemIcon) return;

	if (CurrentSlotData.Item.Icon)
	{
		ItemIcon->SetBrushFromTexture(CurrentSlotData.Item.Icon);
		ItemIcon->SetVisibility(ESlateVisibility::Visible);
	}
	else {
		ItemIcon->SetBrush(FSlateBrush());
		ItemIcon->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UInventorySlotWidget::UpdateQuantityDisplay()
{
	if (!QuantityText) return;

	if (CurrentSlotData.CurrentQuantity <= 0)
	{
		QuantityText->SetText(FText::GetEmpty());
		QuantityText->SetVisibility(ESlateVisibility::Hidden);
	}
	else if (CurrentSlotData.CurrentQuantity == 1)
	{
		QuantityText->SetText(FText::GetEmpty());
		QuantityText->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		QuantityText->SetText(FText::AsNumber(CurrentSlotData.CurrentQuantity));
		QuantityText->SetVisibility(ESlateVisibility::Visible);
	}
}

void UInventorySlotWidget::UpdateBackgroundDisplay()
{
	if (!SlotBackground) return;

	if (bIsSelected)
	{
		SlotBackground->SetColorAndOpacity(FLinearColor::Yellow);

	}
	else if (bIsHighlighted)
	{
		SlotBackground->SetColorAndOpacity(FLinearColor::White);
	}
	else
	{
		SlotBackground->SetColorAndOpacity(FLinearColor::Gray);
	}
}

FReply UInventorySlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{

		bIsBeingDragged = false; 
		DragStartPosition = InMouseEvent.GetScreenSpacePosition();


		NotifyParentOfClick();
		return FReply::Handled().DetectDrag(this->TakeWidget(), EKeys::LeftMouseButton);
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UInventorySlotWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	SetHighlighted(true);
}

void UInventorySlotWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	SetHighlighted(false);
}

void UInventorySlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) {
	if (!HasValidItem()) return;

	UDragDropOperation* DragOp = NewObject<UDragDropOperation>();
	DragOp->Payload = this;
	DragOp->DefaultDragVisual = this;

	OutOperation = DragOp;

	if (ParentInventoryWidget) {
		ParentInventoryWidget->OnSlotDragStarted(GetSlotIndex());
	}
}

bool UInventorySlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->Payload) return false;

	UInventorySlotWidget* DraggedSlot = Cast<UInventorySlotWidget>(InOperation->Payload);
	if (!DraggedSlot) return false;

	if (ParentInventoryWidget && ParentInventoryWidget->GetInventoryComponent())
	{
		ParentInventoryWidget->GetInventoryComponent()->SwapSlots(DraggedSlot->GetSlotIndex(), this->GetSlotIndex());
		return true;
	}
	return false;
}

bool UInventorySlotWidget::IsEmpty() const
{
	return CurrentSlotData.CurrentQuantity <= 0 || CurrentSlotData.Item.Icon == nullptr;
}

bool UInventorySlotWidget::HasValidItem() const
{
	return !IsEmpty();
}

FString UInventorySlotWidget::GetDisplayName() const
{
	return CurrentSlotData.IsEmpty() ? TEXT("Empty") : CurrentSlotData.Item.ItemName;
}

void UInventorySlotWidget::NotifyParentOfClick()
{
	if (ParentInventoryWidget)
	{
		ParentInventoryWidget->HandleSlotClicked(this);
	}
	else
	{
		SetSelected(!bIsSelected);
	}
}

void UInventorySlotWidget::UpdateAllDisplays()
{
	UpdateItemDisplay();
	UpdateQuantityDisplay();
	UpdateBackgroundDisplay();
}