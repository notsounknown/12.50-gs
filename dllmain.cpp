// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "MinHook.h"
#include "Utils.h"
#include "Misc.h"
#include "GameMode.h"
#include "Player.h"

void Main() {
    AllocConsole();
	FILE* f;
	freopen_s(&f, "CONOUT$", "w", stdout);
    Sleep(1000);

    MH_Initialize();
    Misc::HookFunctions();
    GameMode::HookFunctions();
	Player::HookFunctions();
	MH_EnableHook(MH_ALL_HOOKS);

    *(bool*)GIsClient = false;
    UWorld::GetWorld()->OwningGameInstance->LocalPlayers.Remove(0);
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Apollo_Terrain", nullptr);
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        thread(Main).detach();
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

