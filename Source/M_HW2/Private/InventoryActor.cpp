#include "InventoryActor.h"

// Sets default values
AInventoryActor::AInventoryActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AInventoryActor::BeginPlay()
{
	Super::BeginPlay();
	AddTitle(TEXT("Warrior"));

	AddItem(FItemData(101, TEXT("Sword"), TEXT("Warrior"), 1));
	AddItem(FItemData(102, TEXT("Shield"), TEXT("Knight"), 1));
	AddItem(FItemData(103, TEXT("Potion"), TEXT(""), 3));

	UseItem(101);
	UseItem(102);
}

void AInventoryActor::AddItem(const FItemData& NewItem)
{
	Inventory.Add(NewItem);
	ItemMap.Add(NewItem.ItemID, NewItem);

	UE_LOG(LogTemp, Warning, TEXT("ADD : %s"), *NewItem.ItemName);
}

void AInventoryActor::AddTitle(const FString& Title)
{
	OwnedTitles.Add(Title);

	UE_LOG(LogTemp, Warning, TEXT("ADD TITLE: %s"), *Title);
}

bool AInventoryActor::CanUseItem(const FItemData& Item)
{
	if (Item.RequiredTitle.IsEmpty())
	{
		return true;
	}

	return OwnedTitles.Contains(Item.RequiredTitle);
}

void AInventoryActor::UseItem(int32 ItemID)
{
    FItemData* FoundItem = ItemMap.Find(ItemID);

    if (!FoundItem)
    {
        UE_LOG(LogTemp, Warning, TEXT("Empty Item"));
        return;
    }

    if (CanUseItem(*FoundItem))
    {
        UE_LOG(LogTemp, Warning, TEXT("Item used : %s"), *FoundItem->ItemName);

        FoundItem->Count--;

        if (FoundItem->Count <= 0)
        {
            ItemMap.Remove(ItemID);

            Inventory.RemoveAll([ItemID](const FItemData& Item)
                {
                    return Item.ItemID == ItemID;
                });

            UE_LOG(LogTemp, Warning, TEXT("Item consumed"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("error"));
    }
}