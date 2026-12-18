//
// Created by pmboulnois on 02/12/2026.
//

#ifndef UNTITLED2_DEFENSETOWER_H
#define UNTITLED2_DEFENSETOWER_H

#endif //UNTITLED2_DEFENSETOWER_H
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseUnit.h"
#include "DefenseTower.generated.h"

UCLASS();
class VOTREJEU_API ADefenseTower : public AActor
{
	GENERATED_BODY();

public:
	ADefenseTower();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	// --- Garnison & Défense ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Garrison");
	int32 MaxGarrisonCapacity = 3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tower|Garrison");
	TArray<TObjectPtr<ABaseUnit>> GarrisonedArchers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Combat");
	float AttackRange = 1600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Combat");
	float BaseFireInterval = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Combat");
	float DamagePerArcher = 18.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Season");
	float SeasonRangeMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower|Season");
	float SeasonDamageMultiplier = 1.0f;

protected:
	float FireCooldownTimer = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower|Garrison");
	FVector ExitOffset = FVector(220.f, 0.f, 0.f);

public:
	// --- Gestion de la garnison ---
	UFUNCTION(BlueprintCallable, Category = "Tower|Garrison");
	virtual bool AssignArcherToTower(ABaseUnit* ArcherUnit);

	UFUNCTION(BlueprintCallable, Category = "Tower|Garrison");
	virtual bool RemoveArcherFromTower(ABaseUnit* ArcherUnit);

	UFUNCTION(BlueprintCallable, Category = "Tower|Garrison");
	virtual void ReleaseAllArchers();

	UFUNCTION(BlueprintPure, Category = "Tower|Garrison");
	bool HasActiveGarrison() const;

	// --- Saisons & Tir ---
	UFUNCTION(BlueprintCallable, Category = "Tower|Season");
	virtual void ApplyTowerSeasonModifiers(float RangeMult, float DamageMult);

	UFUNCTION(BlueprintPure, Category = "Tower|Combat");
	virtual ABaseUnit* FindTargetEnemy() const;

protected:
	virtual void FireAtTarget(ABaseUnit* TargetEnemy);

	UFUNCTION(BlueprintNativeEvent, Category = "Tower|Combat");
	void OnTowerFired(ABaseUnit* TargetEnemy, float TotalDamage, int32 ArcherCount);
	virtual void OnTowerFired_Implementation(ABaseUnit* TargetEnemy, float TotalDamage, int32 ArcherCount);

private:
	void CleanupInvalidArchers();
};