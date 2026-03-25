// Copyright Epic Games, Inc. All Rights Reserved.

#include "ThirdPersonInventoryCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Inventory/InventoryComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Inventory/InventoryItem.h"
#include "Inventory/InventorySlot.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "InputAction.h"
#include "InventoryWidget.h"
#include "InputMappingContext.h"

// Define the log category
DEFINE_LOG_CATEGORY(LogTemplateCharacter);

AThirdPersonInventoryCharacter::AThirdPersonInventoryCharacter()
{
    // Set size for collision capsule
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

    // Don't rotate when the controller rotates
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Configure character movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
    GetCharacterMovement()->JumpZVelocity = 500.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 500.f;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
    GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

    // Camera boom
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 400.f;
    CameraBoom->bUsePawnControlRotation = true;

    // Follow camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    // Inventory component
    InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));

    // Load the input mapping context
    static ConstructorHelpers::FObjectFinder<UInputMappingContext> MappingContextObj(
        TEXT("/Game/Input/IMC_Default.IMC_Default")
    );
    if (MappingContextObj.Succeeded())
    {
        PlayerMappingContext = MappingContextObj.Object;
        UE_LOG(LogTemplateCharacter, Warning, TEXT("SUCCESS: IMC_Default loaded successfully"));
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: Could not load IMC_Default"));
    }

    // Load the OpenInventory input action
    static ConstructorHelpers::FObjectFinder<UInputAction> OpenInventoryActionObj(
        TEXT("/Game/Input/Actions/IA_OpenInventory.IA_OpenInventory")
    );
    if (OpenInventoryActionObj.Succeeded())
    {
        OpenInventoryAction = OpenInventoryActionObj.Object;
        UE_LOG(LogTemplateCharacter, Warning, TEXT("SUCCESS: IA_OpenInventory loaded successfully"));
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: Could not load IA_OpenInventory"));
    }
}

void AThirdPersonInventoryCharacter::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemplateCharacter, Warning, TEXT("=== BeginPlay: Starting ==="));

    // Setup input mapping context
    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        UE_LOG(LogTemplateCharacter, Warning, TEXT("Player Controller found"));

        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            UE_LOG(LogTemplateCharacter, Warning, TEXT("Enhanced Input Subsystem found"));

            if (PlayerMappingContext)
            {
                Subsystem->AddMappingContext(PlayerMappingContext, 0);
                UE_LOG(LogTemplateCharacter, Warning, TEXT("SUCCESS: IMC_Default added to subsystem"));
            }
            else
            {
                UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: PlayerMappingContext is NULL"));
            }
        }
        else
        {
            UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: Could not get Enhanced Input Subsystem"));
        }

        // Create the inventory widget ONCE in BeginPlay
        if (!InventoryWidget && InventoryWidgetClass)
        {
            UE_LOG(LogTemplateCharacter, Warning, TEXT("Creating Inventory Widget..."));

            InventoryWidget = CreateWidget<UInventoryWidget>(PC, InventoryWidgetClass);

            if (InventoryWidget)
            {
                UE_LOG(LogTemplateCharacter, Warning, TEXT("Inventory Widget created successfully"));

                // Set the inventory component BEFORE adding to viewport
                InventoryWidget->SetInventoryComponent(InventoryComponent);

                // Add to viewport but start hidden
                InventoryWidget->AddToViewport(10); // High Z-order to be on top
                InventoryWidget->SetVisibility(ESlateVisibility::Collapsed);

                UE_LOG(LogTemplateCharacter, Warning, TEXT("Inventory Widget added to viewport (collapsed)"));
            }
            else
            {
                UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED to create Inventory Widget!"));
            }
        }
        else if (!InventoryWidgetClass)
        {
            UE_LOG(LogTemplateCharacter, Error, TEXT("CRITICAL: InventoryWidgetClass is NULL! Set this in the Character Blueprint!"));
        }
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: No Player Controller"));
    }
    UTexture2D* SwordIcon = LoadObject<UTexture2D>(nullptr, TEXT("/Game/UI/Icons/brutal-helm.brutal-helm"));
	UTexture2D* HelmetIcon = LoadObject<UTexture2D>(nullptr, TEXT("/Game/UI/Icons/gladius.gladius"));
    //TEST ITEM EXAMPLES
    FInventoryItem Sword;
    Sword.ItemID = 1;
    Sword.ItemName = TEXT("Iron Sword");
    Sword.ItemDescription = TEXT("A sturdy iron sword with a sharp blade. Reliable in combat.");
    Sword.ItemType = EItemType::Weapon;
    Sword.bIsStackable = false;
    Sword.MaxStackSize = 1;
    Sword.Value = 50;
    Sword.Icon = SwordIcon;
    InventoryComponent->AddItem(Sword, 1);

    
    FInventoryItem Helmet;
    Helmet.ItemID = 2;
    Helmet.ItemName = TEXT("Iron Helmet");
    Helmet.ItemDescription = TEXT("A solid iron helmet. Protects your head from blows.");
    Helmet.ItemType = EItemType::Armour;
    Helmet.bIsStackable = false;
    Helmet.MaxStackSize = 1;
    Helmet.Value = 35;
	Helmet.Icon = HelmetIcon;
    InventoryComponent->AddItem(Helmet, 1);

    UE_LOG(LogTemplateCharacter, Warning, TEXT("=== BeginPlay: Complete ==="));
}

void AThirdPersonInventoryCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    UE_LOG(LogTemplateCharacter, Warning, TEXT("SetupPlayerInputComponent: Starting"));

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        UE_LOG(LogTemplateCharacter, Warning, TEXT("Enhanced Input Component found"));

        // Jump bindings
        if (JumpAction)
        {
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }

        // Movement bindings
        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AThirdPersonInventoryCharacter::Move);
        }

        // Look bindings
        if (LookAction)
        {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AThirdPersonInventoryCharacter::Look);
        }

        if (MouseLookAction)
        {
            EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AThirdPersonInventoryCharacter::Look);
        }

        // Inventory toggle
        if (OpenInventoryAction)
        {
            EnhancedInputComponent->BindAction(OpenInventoryAction, ETriggerEvent::Started, this, &AThirdPersonInventoryCharacter::ToggleInventory);
            UE_LOG(LogTemplateCharacter, Warning, TEXT("SUCCESS: OpenInventoryAction bound successfully"));
        }
        else
        {
            UE_LOG(LogTemplateCharacter, Error, TEXT("FAILED: OpenInventoryAction is NULL"));  
        }

        if (CloseInventoryAction)
        {
            EnhancedInputComponent->BindAction(CloseInventoryAction, ETriggerEvent::Started, this, &AThirdPersonInventoryCharacter::CloseInventory);
        }
    }
    else
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component!"), *GetNameSafe(this));
    }
}

void AThirdPersonInventoryCharacter::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();
    DoMove(MovementVector.X, MovementVector.Y);
}

void AThirdPersonInventoryCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookVector = Value.Get<FVector2D>();
    DoLook(LookVector.X, LookVector.Y);
}

void AThirdPersonInventoryCharacter::DoMove(float Right, float Forward)
{
    if (Controller)
    {
        const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDir, Forward);
        AddMovementInput(RightDir, Right);
    }
}

void AThirdPersonInventoryCharacter::DoLook(float Yaw, float Pitch)
{
    if (Controller)
    {
        AddControllerYawInput(Yaw);
        AddControllerPitchInput(Pitch);
    }
}

void AThirdPersonInventoryCharacter::DoJumpStart()
{
    Jump();
}

void AThirdPersonInventoryCharacter::DoJumpEnd()
{
    StopJumping();
}

void AThirdPersonInventoryCharacter::ToggleInventory()
{
    UE_LOG(LogTemplateCharacter, Warning, TEXT("=== ToggleInventory called ==="));

    if (!InventoryWidget) return;

    InventoryWidget->OpenInventory();
}

void AThirdPersonInventoryCharacter::CloseInventory()
{
    if (!InventoryWidget) return;
	InventoryWidget->CloseInventory();
}
       

void AThirdPersonInventoryCharacter::AddTestItem()
{
    if (!InventoryComponent)
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("AddTestItem: InventoryComponent is NULL!"));
        return;
    }

    FInventoryItem TestItem;
    TestItem.ItemID = 1;
    TestItem.ItemName = TEXT("Iron Sword");
    TestItem.ItemDescription = TEXT("A sturdy iron sword with a sharp blade.");
    TestItem.ItemType = EItemType::Weapon;
    TestItem.Value = 50;
    TestItem.MaxStackSize = 1;
    // Note: You'll need to set TestItem.Icon in the Blueprint or load a texture here

    int32 Remaining = InventoryComponent->AddItem(TestItem, 1);
    UE_LOG(LogTemplateCharacter, Log, TEXT("Added Test Item '%s', Remaining: %d"), *TestItem.ItemName, Remaining);
}

void AThirdPersonInventoryCharacter::PrintInventoryContents()
{
    if (!InventoryComponent)
    {
        UE_LOG(LogTemplateCharacter, Error, TEXT("PrintInventoryContents: InventoryComponent is NULL!"));
        return;
    }

    const TArray<FInventorySlot>& Slots = InventoryComponent->GetAllSlots();
    UE_LOG(LogTemplateCharacter, Log, TEXT("=== Inventory Contents ==="));

    int32 ItemCount = 0;
    for (int32 i = 0; i < Slots.Num(); i++)
    {
        const FInventorySlot& Slot = Slots[i];
        if (!Slot.IsEmpty())
        {
            UE_LOG(LogTemplateCharacter, Log, TEXT("Slot %d: %s x%d"), i, *Slot.Item.ItemName, Slot.CurrentQuantity);
            ItemCount++;
        }
    }

    UE_LOG(LogTemplateCharacter, Log, TEXT("Total items: %d / %d slots"), ItemCount, Slots.Num());
}