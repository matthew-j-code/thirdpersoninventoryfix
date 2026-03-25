// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/InventorySlot.h"
#include "Inventory/InventoryItem.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInventoryUpdated, int32, SlotIndex, FInventorySlot, Slot);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class THIRDPERSONINVENTORY_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryUpdated OnInventoryUpdated;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventorySlot> InventorySlots;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	bool ConfigurationType = false;
	
	void InitializeInventory();

	int32 FindEmptySlotIndex() const;

	int32 FindItemSlotIndex(int32 ItemID) const;

	bool IsValidSlotIndex(int32 SlotIndex) const;

	virtual void BeginPlay() override;
	
public:	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 MaxSlots = 20;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 AddItem(const FInventoryItem& Item, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 RemoveItem(int32 ItemID, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SwapSlots(int32 SlotIndexA, int32 SlotIndexB);

	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInventorySlot GetSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	TArray<FInventorySlot> GetAllSlots() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetMaxSlots() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsInventoryFull() const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetItemCount(int32 ItemID) const;

	



		
};
