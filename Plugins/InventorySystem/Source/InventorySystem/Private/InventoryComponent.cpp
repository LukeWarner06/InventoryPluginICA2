// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UInventoryComponent::AddItem(const FItemProperties& ItemProperties)
{
	if (ItemProperties.ItemSize < 0 || ItemProperties.ItemWeight < 0)
	{
		return false;
	}
	
	float ProjectedSize = GetTotalSize() + ItemProperties.ItemSize;
	
	if (ProjectedSize > MaxSize)
	{
		return false;
	}
	
	Items.Add(ItemProperties);
	OnInventoryModifiedDelegate.Broadcast();
	return true;
}

int32 UInventoryComponent::GetItemCount() const
{
	return Items.Num();
}

bool UInventoryComponent::RemoveItem(int32 ItemIndex)
{
	if (Items.IsValidIndex(ItemIndex))
	{
		Items.RemoveAt(ItemIndex);
		OnInventoryModifiedDelegate.Broadcast();
		return true;
	}
	
	return false;
}

float UInventoryComponent::GetTotalWeight() const
{
	float TotalWeight = 0.f;
	
	for (const FItemProperties& currentItem : Items)
	{
		TotalWeight += currentItem.ItemWeight;
	}
	
	return TotalWeight;
}

float UInventoryComponent::GetTotalSize() const
{
	float TotalSize = 0.f;
	
	for (const FItemProperties& currentItem : Items)
	{
		TotalSize += currentItem.ItemSize;
	}
	
	return TotalSize;
}

TArray<FItemProperties> UInventoryComponent::GetItems() const
{
	return Items;
}

void UInventoryComponent::SortInventoryByWeight()
{
	SortInventory(ESortingProperty::Weight);
}

void UInventoryComponent::SortInventoryBySize()
{
	SortInventory(ESortingProperty::Size);
}

void UInventoryComponent::SortInventoryByName()
{
	SortInventory(ESortingProperty::Name);
}

TArray<FItemProperties> UInventoryComponent::SearchInventoryByName(const FString& SearchQuery) const
{
	TArray<FItemProperties> MatchingItems;
	
	for (const FItemProperties& CurrentItem : Items)
	{
		FString ItemNameString = CurrentItem.ItemName.ToString();
		
		if (ItemNameString.Contains(SearchQuery))
		{
			MatchingItems.Add(CurrentItem);
		}
	}
	
	return MatchingItems;
}

float UInventoryComponent::GetMovementSpeedMultiplier() const
{
	float CurrentWeight = GetTotalWeight();
	
	if (MaxWeight <= 0)
	{
		return 1.0f;
	}
	
	if (CurrentWeight <= MaxWeight)
	{
		return 1.0f;
	}
	
	float ExcessWeight = CurrentWeight - MaxWeight;
	float ExcessWeightRatio = ExcessWeight / MaxWeight;
	float MovementPenalty = ExcessWeightRatio * SpeedPenaltyStrength;
	float DesiredMovementSpeed  = 1.0f - MovementPenalty;
	
	float ClampedMovementMultiplier = FMath::Clamp(MinimumMovementMultiplier, 0.05f, 1.0f);
	
	return FMath::Clamp(DesiredMovementSpeed, ClampedMovementMultiplier, 1.0f);
}

float UInventoryComponent::GetMaxWeight() const
{
	return MaxWeight;
}

float UInventoryComponent::GetMaxSize() const
{
	return MaxSize;
}

void UInventoryComponent::SortInventory(ESortingProperty SortingProperty)
{
	bool ItemMoved = false;
	
	for (int i = 1; i < Items.Num(); i++)
	{
		FItemProperties StoredItem = Items[i];
		int j = i - 1;
		
		while (j >= 0)
		{
			bool ShouldSwitch = false;
			
			switch (SortingProperty)
			{
			case ESortingProperty::Weight:
				ShouldSwitch = Items[j].ItemWeight > StoredItem.ItemWeight;
				break;
			case ESortingProperty::Size:
				ShouldSwitch = Items[j].ItemSize > StoredItem.ItemSize;
				break;
			case ESortingProperty::Name:
				ShouldSwitch = Items[j].ItemName.CompareToCaseIgnored(StoredItem.ItemName) > 0;
				break;
			}
			
			if (!ShouldSwitch)
			{
				break;
			}
			
			Items[j + 1] = Items[j];
			j--;
			ItemMoved = true;
		}
		
		Items[j + 1] = StoredItem;
	}
	if (ItemMoved)
	{
		OnInventoryModifiedDelegate.Broadcast();
	}
}
