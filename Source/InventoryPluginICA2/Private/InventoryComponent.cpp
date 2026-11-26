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
	Items.Add(ItemProperties);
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
	for (int i = 1; i < Items.Num(); i++)
	{
		FItemProperties StoredItem = Items[i];
		int j = i - 1;
		
		while (j >= 0 && Items[j].ItemWeight > StoredItem.ItemWeight)
		{
			Items[j + 1] = Items[j];
			j--;
		}
		
		Items[j + 1] = StoredItem;
	}
}

void UInventoryComponent::SortInventoryBySize()
{
	for (int i = 1; i < Items.Num(); i++)
	{
		FItemProperties StoredItem = Items[i];
		int j = i - 1;
		
		while (j >= 0 && Items[j].ItemSize > StoredItem.ItemSize)
		{
			Items[j + 1] = Items[j];
			j--;
		}
		
		Items[j + 1] = StoredItem;
	}
}

void UInventoryComponent::SortInventoryByName()
{
	for (int i = 1; i < Items.Num(); i++)
	{
		FItemProperties StoredItem = Items[i];
		int j = i - 1;
		
		while (j >= 0 && Items[j].ItemName.CompareToCaseIgnored(StoredItem.ItemName) > 0)
		{
			Items[j + 1] = Items[j];
			j--;
		}
		
		Items[j + 1] = StoredItem;
	}
}

