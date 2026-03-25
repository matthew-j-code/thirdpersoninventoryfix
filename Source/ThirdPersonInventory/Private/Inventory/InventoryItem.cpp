#include "Inventory/InventoryItem.h"

// check if inventory item struct is valid

bool FInventoryItem::Validate() const {
	if (ItemID <= 0) {
		return false;
	}

	if (ItemName.IsEmpty()) {
		return false;
	}

	if (ItemDescription.IsEmpty()) {
		return false;
	}

	return true;
}

bool FInventoryItem::CanStack(const FInventoryItem& Other) const {
	if (!bIsStackable || !Other.bIsStackable) {
		return false;
	}
	if (ItemID != Other.ItemID) {
		return false;
	}
	return true;
}

