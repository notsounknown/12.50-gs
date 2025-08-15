#pragma once
#include "pch.h"
#include "Utils.h"

void (*ServerAcknowledgePossessionOG)(AFortPlayerControllerAthena* PC, APawn* Pawn);
void ServerAcknowledgePossessionHook(AFortPlayerControllerAthena* PC, APawn* Pawn)
{
	PC->AcknowledgedPawn = Pawn;

	((AFortPlayerStateAthena*)PC->PlayerState)->HeroType = PC->CosmeticLoadoutPC.Character->HeroDefinition;
	((void (*) (APlayerState*, APawn*)) ApplyCharacterCustomization)(PC->PlayerState, Pawn);

	return ServerAcknowledgePossessionOG(PC, Pawn);
}

class Player {
public:
	static void HookFunctions() {
		Hook<AFortPlayerControllerAthena>(ServerAcknowledgePossessionVft, ServerAcknowledgePossessionHook, ServerAcknowledgePossessionOG);
	}
};