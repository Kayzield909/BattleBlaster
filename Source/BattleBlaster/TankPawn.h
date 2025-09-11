// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"

#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"

#include "TankPawn.generated.h"

// Forward declare the classes here
class UCameraComponent;

// UCLASS(ClassGroup = Camera, Meta = (BlueprintSpawnableComponent), HideCategories = (Mobility), MinimalAPI)
class USpringArmComponent;

class UInputMappingContext;

// class UInputAction;
// class UInputComponent;

class UFloatingPawnMovement;

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATankPawn : public ABasePawn
{
	GENERATED_BODY()
	
public:
	// Sets default values for this pawn's properties
	ATankPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	// Declares Class Components pointers

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(VisibleAnywhere, Category = "Movement")
	UFloatingPawnMovement* FloatingPawnMovement;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* CameraComp;

	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArmComp;

	// Declares Class member functions

	void MoveInput(const FInputActionValue& Value);

};
