// This game was built by Vster's Games, and is made and owned by vster.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "QueryRHI.generated.h"

class UGravityShiftGameInstance;

UENUM(BlueprintType)
enum ECurrentRHI
{
	CRHI_Vulkan UMETA(DisplayName = "Vulkan"), CRHI_DX11 UMETA(DisplayName = "DX11"), CRHI_DX12 UMETA(DisplayName = "DX12"), CRHI_Metal UMETA(DisplayName = "Metal")
};

UCLASS()
class UQueryRHI : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game Version")
	static FString GetGameVersion();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static FString GetRHIName();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static ECurrentRHI GetCurrentRHI();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Misc")
	static bool IsGamePackaged();
	
	UFUNCTION(BlueprintCallable, Category = "Misc", meta = (Tooltip = "This only works when the game is packaged"))
	static void RestartGame();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (Tooltip = "This will return false if the windows version of the game is running on Linux through Wine/Proton"))
	static bool IsOnLinux();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (Tooltip = "This will also return true if the game is running through Wine/Proton on Linux"))
	static bool IsOnWindows();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS")
	static bool IsOnMacOS();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static bool UsingVulkan();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static bool UsingDX11();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static bool UsingDX12();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static bool UsingDirectX();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RHI")
	static bool UsingMetal();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HDR")
	static bool IsHDRSupported(bool CheckDisplaySupportAsWell = true);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HDR")
	static bool DoesDisplaySupportHDR();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (DisplayName = "Is Running Through Wine/Proton", Tooltip = "If the player is running the Windows version of the game on Linux they would use wine or proton"))
	static bool IsRunningThroughWineProton();
};