#pragma once

#include "CoreMinimal.h"
#include "Inventory/InventoryItem.h"
#include "InventorySlot.generated.h"



USTRUCT(BlueprintType)

struct THIRDPERSONINVENTORY_API FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FInventoryItem Item;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentQuantity = 0;

	UPROPERTY(BlueprintReadOnly)

	int32 SlotIndex = -1;


	bool IsEmpty() const;
	bool IsFull() const;
	bool CanAddItem(const FInventoryItem& NewItem, int32 QuantityToAdd) const;
	int RemainingCapacity() const;
	int AddItem(const FInventoryItem& NewItem, int32 QuantityToAdd);
	int RemoveItem(int32 QuantityToRemove);
	void ClearSlot();
	void SwapWith(FInventorySlot& Other);
	int MaxStackSize() const;
	bool Validate() const;
};