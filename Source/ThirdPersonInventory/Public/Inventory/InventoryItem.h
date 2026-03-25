#pragma once

#include "CoreMinimal.h"
#include "Engine/Texture2D.h"
#include "InventoryItem.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
    Misc UMETA(DisplayName="Misc"),
    Weapon UMETA(DisplayName="Weapon"),
    Armour UMETA(DisplayName="Armour")
};

USTRUCT(BlueprintType)
struct THIRDPERSONINVENTORY_API FInventoryItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 ItemID = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString ItemName = "";

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemDescription = "";

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EItemType ItemType = EItemType::Misc;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsStackable = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 MaxStackSize = 12;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Icon = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Value = 0;

    

	bool Validate() const;

	bool CanStack(const FInventoryItem& Other) const;
};