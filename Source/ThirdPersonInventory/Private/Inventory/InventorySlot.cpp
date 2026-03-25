#include "Inventory/InventorySlot.h" 
#include "Math/UnrealMathUtility.h"

bool FInventorySlot::IsEmpty() const {
	return CurrentQuantity <= 0 || Item.ItemID == 0;
}


bool FInventorySlot::IsFull() const {
	return CurrentQuantity >= MaxStackSize();
}

bool FInventorySlot::CanAddItem(const FInventoryItem& NewItem, int32 QuantityToAdd ) const {
	if (NewItem.Validate() == false) {
		return false;
	}
	if(QuantityToAdd <= 0) {
		return false;
	}
	if(CurrentQuantity == 0) {
		return true;
	}
	if (NewItem.ItemID == Item.ItemID && Item.bIsStackable && CurrentQuantity < MaxStackSize()) {
		return true;
		
	}
	return false;
}

int FInventorySlot::RemainingCapacity() const {
	return MaxStackSize() - CurrentQuantity;
}

int FInventorySlot::AddItem(const FInventoryItem& NewItem, int32 QuantityToAdd) {
	if (!CanAddItem(NewItem, QuantityToAdd)) {
		return QuantityToAdd;
	}
	if (CurrentQuantity == 0) {
		Item = NewItem;
	}

	int SpaceLeft = RemainingCapacity();
	int AmountToAdd = FMath::Min(SpaceLeft, QuantityToAdd);
	CurrentQuantity += AmountToAdd;
	return QuantityToAdd - AmountToAdd;
}

int FInventorySlot::RemoveItem(int32 QuantityToRemove) {
	if (IsEmpty() || QuantityToRemove <= 0) {
		return QuantityToRemove;
	}
	int AmountToRemove = FMath::Min(CurrentQuantity, QuantityToRemove);
	CurrentQuantity -= AmountToRemove;
	if (CurrentQuantity == 0) {
		ClearSlot();
	}
	return QuantityToRemove - AmountToRemove;

}

void FInventorySlot::ClearSlot() {
	CurrentQuantity = 0;
	Item = FInventoryItem();
}

void FInventorySlot::SwapWith(FInventorySlot& Other) {

	FInventoryItem TempItem = Item;
	int TempQuantity = CurrentQuantity;

	Item = Other.Item;
	CurrentQuantity = Other.CurrentQuantity;

	Other.Item = TempItem;
	Other.CurrentQuantity = TempQuantity;
}

int FInventorySlot::MaxStackSize() const {
	return Item.MaxStackSize; 
}

bool FInventorySlot::Validate() const {
	
	if(!IsEmpty() && Item.ItemID <= 0) {
		return false;
	}
	return true;
	
}