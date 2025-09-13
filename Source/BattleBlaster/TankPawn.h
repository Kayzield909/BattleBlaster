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

private:
	// Declares Input

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* TurnAction;

	// Declares Class Components' pointers

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	UFloatingPawnMovement* FloatingPawnMovement;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* CameraComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArmComp;

	// Declares Reference Variables
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Variable Refs", meta = (AllowPrivateAccess = "true"))
	APlayerController* PlayerControllerRef;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug", meta = (AllowPrivateAccess = "true"))
	bool bDebugSphere;

	// Declares Class member functions

	void MoveInput(const FInputActionValue& Value); // Moving tank back and forth

	void TurnInput(const FInputActionValue& Value); // Turning tank left, right



};
