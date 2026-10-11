// This game was built by Vster's Games, and is made and owned by vster.

#include "QueryRHI.h"
#include "RHI.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/PlatformProcess.h"
#include "Engine/Engine.h"
#include "Misc/ConfigCacheIni.h"

#if PLATFORM_WINDOWS
#include "Windows/WindowsHWrapper.h"
#include <windows.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include "HDRCmd.h"
#endif

#if PLATFORM_LINUX && ((ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 7) || ENGINE_MAJOR_VERSION > 5)
#include <SDL3/SDL_video.h>
#endif

FString UQueryRHI::GetGameVersion()
{
	FString ProjectVersion = "";
    
	if (GConfig)
	{
		GConfig->GetString(TEXT("/Script/EngineSettings.GeneralProjectSettings"), TEXT("ProjectVersion"), ProjectVersion, GGameIni);
	}
	
	return ProjectVersion;
}

FString UQueryRHI::GetRHIName()
{
	return GDynamicRHI->GetName();
}

ECurrentRHI UQueryRHI::GetCurrentRHI()
{
	if (UsingDX11())
	{
		return CRHI_DX11;
	}
	else if (UsingDX12())
	{
		return CRHI_DX12;
	}
	else if (UsingMetal())
	{
		return CRHI_Metal;
	}
	else
	{
		return CRHI_Vulkan;
	}
}

bool UQueryRHI::IsGamePackaged()
{
	return !UE_EDITOR;
}

void UQueryRHI::RestartGame()
{
#if !UE_EDITOR
	FString ExePath = FPlatformProcess::ExecutablePath();
	FString CMDLine = FCommandLine::Get();
	FPlatformProcess::CreateProc(*ExePath, *CMDLine, true, false, false, nullptr, 0, nullptr, nullptr);
	
	FPlatformMisc::RequestExit(false);
#else
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "Game is not packaged and will not restart.");
#endif
}

bool UQueryRHI::IsOnLinux()
{
	return UGameplayStatics::GetPlatformName().Equals("Linux", ESearchCase::IgnoreCase);
}

bool UQueryRHI::IsOnWindows()
{
	return UGameplayStatics::GetPlatformName().Equals("Windows", ESearchCase::IgnoreCase);
}

bool UQueryRHI::IsOnMacOS()
{
	return UGameplayStatics::GetPlatformName().Equals("Mac", ESearchCase::IgnoreCase);
}

bool UQueryRHI::UsingVulkan()
{
	return GetRHIName() == "Vulkan";
}

bool UQueryRHI::UsingDX11()
{
	return GetRHIName() == "D3D11" || GetRHIName() == "DX11";
}

bool UQueryRHI::UsingDX12()
{
	return GetRHIName() == "D3D12" || GetRHIName() == "DX12";
}

bool UQueryRHI::UsingDirectX()
{
	return GetRHIName() == "D3D12" || GetRHIName() == "DX12" || GetRHIName() == "D3D11" || GetRHIName() == "DX11";
}

bool UQueryRHI::UsingMetal()
{
	return GetRHIName() == "Metal";
}

FString UQueryRHI::GetSDLDriver()
{
#if PLATFORM_LINUX && ((ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 7) || ENGINE_MAJOR_VERSION > 5)
	return SDL_GetCurrentVideoDriver();
#else
	return "Not On Linux";
#endif
}

bool UQueryRHI::UsingNativeWayland()
{
#if PLATFORM_LINUX && ((ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 7) || ENGINE_MAJOR_VERSION > 5)
	return GetSDLDriver().Equals("Wayland", ESearchCase::IgnoreCase);
#else
	return "Not On Linux";
#endif
}

bool UQueryRHI::IsHDRSupported(bool CheckDisplaySupportAsWell)
{
	bool Result = false;
	
	if (CheckDisplaySupportAsWell == true)
	{
		return DoesDisplaySupportHDR();
	}
	
	if (UGameUserSettings* GameSettings = GEngine->GetGameUserSettings())
	{
		Result = GameSettings->SupportsHDRDisplayOutput() && (UsingDirectX() || UsingMetal());
	}
	
	return Result;
}

bool UQueryRHI::DoesDisplaySupportHDR()
{
#if PLATFORM_WINDOWS
	return UHDRCmd::GetWindowsHDRStatus() != WHDR_Unsupported;
#else
	return IsHDRSupported(false);
#endif
}

bool UQueryRHI::IsRunningThroughWineProton()
{
#if PLATFORM_WINDOWS
	HMODULE NtdllModule = GetModuleHandleA("ntdll.dll");
	
	if (NtdllModule)
	{
		FARPROC WineGetVersion = GetProcAddress(NtdllModule, "wine_get_version");
		
		if (WineGetVersion != nullptr)
		{
			return true;
		}
	}
#endif
	return false;
}

bool UQueryRHI::IsRayTracingSupported()
{
	return GRHISupportsRayTracing;
}
