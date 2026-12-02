// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemClass.generated.h"

USTRUCT(BlueprintType)
struct INVENTORYSYSTEM_API FItemProperties
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item Properties")
	FText ItemName = FText::FromString("Default Item");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item Properties")
	float ItemWeight = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item Properties")
	float ItemSize = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item Properties")
	class UTexture2D* ItemIcon = nullptr;
};

UCLASS()
class INVENTORYSYSTEM_API AItemClass : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItemClass();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FItemProperties ItemData;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category="Item")
	FText GetItemName() const { return ItemData.ItemName; }
	UFUNCTION(BlueprintCallable, Category="Item")
	float GetItemWeight() const { return ItemData.ItemWeight; }
	UFUNCTION(BlueprintCallable, Category="Item")
	float GetItemSize() const { return ItemData.ItemSize; }
	UFUNCTION(BlueprintCallable, Category="Item")
	UTexture2D* GetItemIcon() const { return ItemData.ItemIcon; }
};
