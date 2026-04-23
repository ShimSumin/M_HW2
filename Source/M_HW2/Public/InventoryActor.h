#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InventoryActor.generated.h"
USTRUCT(BlueprintType)
struct FItemData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 ItemID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString RequiredTitle;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Count;

    FItemData()
    {
        ItemID = -1;
        ItemName = TEXT("");
        RequiredTitle = TEXT("");
        Count = 0;
    }

    FItemData(int32 InID, FString InName, FString InTitle, int32 InCount)
    {
        ItemID = InID;
        ItemName = InName;
        RequiredTitle = InTitle;
        Count = InCount;
    }
};

UCLASS()
class M_HW2_API AInventoryActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AInventoryActor();

protected:
	virtual void BeginPlay() override;

public:	
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FItemData> Inventory;

    UPROPERTY()
    TMap<int32, FItemData> ItemMap;

    UPROPERTY()
    TSet<FString> OwnedTitles;

    void AddItem(const FItemData& NewItem);
    void UseItem(int32 ItemID);
    bool CanUseItem(const FItemData& Item);
    void AddTitle(const FString& Title);

};
