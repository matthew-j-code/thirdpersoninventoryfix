// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryComponent.h"
#include "Inventory/InventoryItem.h"
#include "Inventory/InventorySlot.h"


// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{

	PrimaryComponentTick.bCanEverTick = false;
	MaxSlots = 20;




}

void UInventoryComponent::InitializeInventory() {
	if (MaxSlots <= 0 || MaxSlots > 100) {
		MaxSlots = 20;
	}
	InventorySlots.SetNum(MaxSlots);

	for (int32 i = 0; i < InventorySlots.Num(); i++) {
		InventorySlots[i].SlotIndex = i;
		InventorySlots[i].ClearSlot();
	}
}

int32 UInventoryComponent::FindEmptySlotIndex() const {
	for (int32 i = 0; i < InventorySlots.Num(); i++) {
		if (InventorySlots[i].IsEmpty()) {
			return i;
		}
		
	}
	return -1;
}

int32 UInventoryComponent::FindItemSlotIndex(int32 ItemID) const {
	for(int32 i = 0; i <InventorySlots.Num(); i++) {
		if (!InventorySlots[i].IsEmpty() && InventorySlots[i].Item.ItemID == ItemID) {
			return i;
		}
	}
	return -1;
}

bool UInventoryComponent::IsValidSlotIndex(int32 SlotIndex) const {
	if (SlotIndex >= 0 && SlotIndex < InventorySlots.Num())
		return true;
	return false;
}

int32 UInventoryComponent::AddItem(const FInventoryItem& Item, int32 Quantity) {
	if(Item.Validate() == false || Quantity <= 0) {
		return Quantity;
	}
	int32 StackableSlot = FindItemSlotIndex(Item.ItemID);
	if (StackableSlot != -1) {
		int32 Remaining = InventorySlots[StackableSlot].AddItem(Item, Quantity);
		OnInventoryUpdated.Broadcast(StackableSlot, InventorySlots[StackableSlot]);
		int32 EmptySlot = FindEmptySlotIndex();
		while (Remaining > 0 && EmptySlot != -1) {
			Remaining = InventorySlots[EmptySlot].AddItem(Item, Remaining);
			OnInventoryUpdated.Broadcast(EmptySlot, InventorySlots[EmptySlot]);
			EmptySlot = FindEmptySlotIndex();

		}
		return Remaining;

	}
	else {
		int32 EmptySlot = FindEmptySlotIndex();
		while (Quantity > 0 && EmptySlot != -1) {
			Quantity = InventorySlots[EmptySlot].AddItem(Item, Quantity);
			OnInventoryUpdated.Broadcast(EmptySlot, InventorySlots[EmptySlot]);
			EmptySlot = FindEmptySlotIndex();
		}
		return Quantity;
	}
}

int32 UInventoryComponent::RemoveItem(int32 ItemID, int32 Quantity) {
	if(ItemID <= 0 || Quantity <= 0) {
		return Quantity;
	}
	int32 RemainingToRemove = Quantity;
	
	
	for (int32 i = 0; i < InventorySlots.Num(); i++) {
		if (!InventorySlots[i].IsEmpty() && InventorySlots[i].Item.ItemID == ItemID) {
			int32 StillToRemove = InventorySlots[i].RemoveItem(RemainingToRemove);
			if (StillToRemove != RemainingToRemove) {
				OnInventoryUpdated.Broadcast(i, InventorySlots[i]);
			}
			RemainingToRemove = StillToRemove;

			if (RemainingToRemove <= 0) {
				break;
			}
		}
	}
	return Quantity - RemainingToRemove;
}

bool UInventoryComponent::SwapSlots(int32 SlotIndexA, int32 SlotIndexB) {
	if(!IsValidSlotIndex(SlotIndexA) || !IsValidSlotIndex(SlotIndexB) || SlotIndexA == SlotIndexB) {
		return false;
	}
	FInventorySlot& SlotA = InventorySlots[SlotIndexA];
	FInventorySlot& SlotB = InventorySlots[SlotIndexB];

	SlotA.SwapWith(SlotB);

	OnInventoryUpdated.Broadcast(SlotIndexA, SlotA);
	OnInventoryUpdated.Broadcast(SlotIndexB, SlotB);
	
	return true;

}

FInventorySlot UInventoryComponent::GetSlot(int32 SlotIndex) const {
	if(IsValidSlotIndex(SlotIndex)) {
		return InventorySlots[SlotIndex];
	}
	return FInventorySlot();
}

TArray<FInventorySlot> UInventoryComponent::GetAllSlots() const {
	return InventorySlots;
}

int32 UInventoryComponent::GetMaxSlots() const {
	return MaxSlots;
}

bool UInventoryComponent::IsInventoryFull() const {
	if(FindEmptySlotIndex() == -1) {
		return true;
	}
	else{
		return false;
	}
}

int32 UInventoryComponent::GetItemCount(int32 ItemID) const {
	int32 TotalCount = 0;
	for (int32 i = 0; i < InventorySlots.Num(); i++) {
		if (!InventorySlots[i].IsEmpty() && InventorySlots[i].Item.ItemID == ItemID) {
			TotalCount += InventorySlots[i].CurrentQuantity;
		}
	}
	return TotalCount;
}


// Called when the game starts
void UInventoryComponent::BeginPlay() 
{
	Super::BeginPlay();

	InitializeInventory();



	
}


