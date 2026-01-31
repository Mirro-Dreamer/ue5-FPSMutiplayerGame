// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TextRenderComponent.h" 
#include "MyBox.generated.h"

//class UStaticMeshComponent;
//class USceneComponent;
//class UTextRenderComponent;
UCLASS()
class FPS_ARENASURVIVAL_API AMyBox : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyBox();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="MyComponent")
	TObjectPtr<UStaticMeshComponent>  BaseMesh;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category ="MyComponent")
	TObjectPtr<USceneComponent> Root;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category ="MyComponent")
	TObjectPtr<UTextRenderComponent> TextRender;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyComponent")
	TObjectPtr<UTextRenderComponent> ValueTextRender;

	UPROPERTY(ReplicatedUsing= OnRep_RepValue, BlueprintReadOnly, Category = "MyVar")
	int32 RepValue;

	UFUNCTION()
	void CheckAuthority();
	
	FTimerHandle TextTimer;
	UFUNCTION(BlueprintCallable, Category = "RepFunction")
	void DecreaseReplicated();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps)const override;
	UFUNCTION(BlueprintCallable,Category="MyFunction")
	void UpdateRepValue(int32 newValue);

	UFUNCTION(BlueprintCallable, Category = "OnRepFunction")
	void OnRep_RepValue();
};
