#pragma once

#include "CoreMinimal.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/InventorySlot.h"


class UInventoryWidget;


#include "InventorySlotWidget.generated.h"

/**
 * 
 */


UCLASS(BlueprintType, Blueprintable)
class THIRDPERSONINVENTORY_API UInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetSlotIndex(int32 Index);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetSlotIndex() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetParentInventoryWidget(UInventoryWidget* Parent);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetSlotData(const FInventorySlot& SlotData);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetSelected(bool bSelected);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SetHighlighted(bool bHighlighted);

	void UpdateItemDisplay();
	void UpdateQuantityDisplay();
	void UpdateBackgroundDisplay();
	void UpdateAllDisplays();

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGemotry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeomtry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool IsEmpty() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool HasValidItem() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FString GetDisplayName() const;





protected:

	UPROPERTY(meta = (BindWidget))
	class UImage* ItemIcon;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* QuantityText;

	UPROPERTY(meta = (BindWidget))
	class UImage* SlotBackground;

	UPROPERTY(meta = (BindWidget))
	class UWidget* HoverOverlay;

private:
	
	int32 SlotIndex = -1;
	UInventoryWidget* ParentInventoryWidget = nullptr;
	FInventorySlot CurrentSlotData;
	bool bIsSelected = false;
	bool bIsHighlighted = false;

	bool bIsBeingDragged = false;
	FVector2D DragStartPosition;

	void NotifyParentOfClick();










};
