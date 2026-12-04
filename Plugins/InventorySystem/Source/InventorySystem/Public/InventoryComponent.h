// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemClass.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryModified);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INVENTORYSYSTEM_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(BlueprintAssignable)
	FOnInventoryModified OnInventoryModifiedDelegate;
	
	UFUNCTION(BlueprintCallable, Category="Items")
	bool AddItem(const FItemProperties& ItemProperties);
	
	UFUNCTION(BlueprintCallable, Category="Items")
	bool RemoveItem(int32 ItemIndex);
	
	UFUNCTION(BlueprintPure, Category="Items")
	int32 GetItemCount() const;
	
	UFUNCTION(BlueprintPure, Category="Items")
	float GetTotalWeight() const;
	
	UFUNCTION(BlueprintPure, Category="Items")
	float GetTotalSize() const;
	
	UFUNCTION(BlueprintPure, Category="Items")
	TArray<FItemProperties> GetItems() const;
	
	UFUNCTION(BlueprintCallable, Category="Items")
	void SortInventoryByWeight();
	
	UFUNCTION(BlueprintCallable, Category="Items")
	void SortInventoryBySize();
	
	UFUNCTION(BlueprintCallable, Category="Items")
	void SortInventoryByName();
	
	UFUNCTION(BlueprintPure, Category="Items")
	TArray<FItemProperties> SearchInventoryByName(const FString& SearchQuery) const;
	
	UFUNCTION(BlueprintPure, Category="Inventory Capacity")
	float GetMovementSpeedMultiplier() const;
	
	UFUNCTION(BlueprintPure, Category="Inventory Capacity")
	float GetMaxWeight() const;
	
	UFUNCTION(BlueprintPure, Category="Inventory Capacity")
	float GetMaxSize() const;

private:
	UPROPERTY()
	TArray<FItemProperties> Items;
	
	UPROPERTY(EditAnywhere, Category="Inventory Capacity", meta=(ClampMin="0.01"))
	float MaxWeight = 20.0f;
	UPROPERTY(EditAnywhere, Category="Inventory Capacity", meta=(ClampMin="0.0"))
	float MaxSize = 15.0f;
	
	UPROPERTY(EditAnywhere, Category="Inventory Capacity", meta=(ClampMin="0.0"))
	float SpeedPenaltyStrength = 1.2f;
	UPROPERTY(EditAnywhere, Category="Inventory Capacity", meta=(ClampMin="0.05", ClampMax="1.0"))
	float MinimumMovementMultiplier = 0.05f;

	enum class ESortingProperty
	{
		Weight,
		Size,
		Name
	};
	
	void SortInventory(ESortingProperty SortingProperty);
};