// Fill out your copyright notice in the Description page of Project Settings.


#include "TankPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h" // Essential for forward declaration to work
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"

#include "GameFramework/FloatingPawnMovement.h"
#include "DrawDebugHelpers.h"





// Sets default values
ATankPawn::ATankPawn()
{
	// Create and assign components to respective pointers
	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));

	FloatingPawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("PawnMovement"));

	// Setup attachments
	CameraComp->SetupAttachment(SpringArmComp);
	SpringArmComp->SetupAttachment(CapsuleComp); //Spring arm is attached to rootcomponent
}

// Called when the game starts or when spawned
void ATankPawn::BeginPlay()
{
	Super::BeginPlay();

	PlayerControllerRef = Cast<APlayerController>(Controller);

	if (PlayerControllerRef)
	{
		 if (ULocalPlayer* LocalPlayer = PlayerControllerRef->GetLocalPlayer())
		 { 
			 // Alt Static Access // Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

			 // Instance Access Method
			 if (UEnhancedInputLocalPlayerSubsystem*
				 LocalPlayerSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			 {
				 LocalPlayerSubsystem->AddMappingContext(DefaultMappingContext, 0);
			 }
		 }
	}
}

// Called every frame
void ATankPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

		if (PlayerControllerRef)
		{
			FHitResult HitResult; // Passing by reference to HitResultUnderCursor
		
			if (PlayerControllerRef->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, HitResult))
			{
				RotateTurrent(HitResult.ImpactPoint);

				if (bDebugSphere)
				{
					DrawDebugSphere(this->GetWorld(),
						HitResult.ImpactPoint, // Use Impact Pointer instead of Location - end point of trace if it doesn't hit anything
						24.0f, // Sphere radius
						12, // Num Segments
						FColor::Red, // Color
						false, // Persistance lines false
						-1.0f); // Redraw every frame
				}
			}
		}
}

// Called to bind functionality to input
void ATankPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Triggered, this , &ATankPawn::MoveInput);

		EnhancedInputComp->BindAction(TurnAction, ETriggerEvent::Triggered , this, &ATankPawn::TurnInput);
		
	}

}

void ATankPawn::MoveInput(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>(); // Gets the 1 if W pressed -1 if S pressed

	UE_LOG(LogTemp, Display, TEXT("MoveInput: %f"), InputValue);

	this->AddMovementInput(this->GetActorForwardVector(), InputValue); // Moves pawn in direction its facing
}

void ATankPawn::TurnInput(const FInputActionValue& Value)
{
	float InputValue = Value.Get<float>(); // Gets the A , D inputs 

	UE_LOG(LogTemp, Display, TEXT("LookInput: %f"), InputValue);

	this->AddControllerYawInput(InputValue); // Tells controller to rotate

}
