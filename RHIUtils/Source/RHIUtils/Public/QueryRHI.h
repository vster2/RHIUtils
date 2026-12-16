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
class RHIUTILS_API UQueryRHI : public UBlueprintFunctionLibrary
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
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (DisplayName = "Get SDL Driver", Tooltip = "This is only for a native Linux game and will return if it's running through native Wayland or X11, this is only relevant on UE 5.7+ because on earlier versions you can't run the game through native Wayland."))
	static FString GetSDLDriver();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (Tooltip = "This is only for a native Linux game and will check if it's running through native Wayland or X11, this is only relevant on UE 5.7+ because on earlier versions you can't run the game through native Wayland."))
	static bool UsingNativeWayland();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HDR")
	static bool IsHDRSupported(bool CheckDisplaySupportAsWell = true);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HDR")
	static bool DoesDisplaySupportHDR();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "OS", meta = (DisplayName = "Is Running Through Wine/Proton", Tooltip = "If the player is running the Windows version of the game on Linux they would use wine or proton"))
	static bool IsRunningThroughWineProton();
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RT", meta = (Tooltip = "This checks if it's supported by the GPU and the current RHI. This can still return true if hardware ray tracing support is disabled in project settings."))
	static bool IsRayTracingSupported();
};
