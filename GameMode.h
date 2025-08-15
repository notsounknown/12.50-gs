#pragma once
#include "pch.h"
#include "Utils.h"

bool (*ReadyToStartMatchOG)(AFortGameModeAthena*);
bool ReadyToStartMatchHook(AFortGameModeAthena* GM) {
	static bool bSetupPlaylist = false;
	auto GS = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
	if (!bSetupPlaylist) {
		bSetupPlaylist = true;
		GM->WarmupRequiredPlayerCount = 1;

		auto Playlist = FindObject<UFortPlaylistAthena>("/Game/Athena/Playlists/Playlist_DefaultSolo.Playlist_DefaultSolo");
		GS->CurrentPlaylistInfo.BasePlaylist = Playlist;
		GS->CurrentPlaylistInfo.OverridePlaylist = Playlist;
		GS->CurrentPlaylistInfo.PlaylistReplicationKey++;
		GS->CurrentPlaylistInfo.MarkArrayDirty();

		GS->CurrentPlaylistId = Playlist->PlaylistId;

		GM->CurrentPlaylistName = Playlist->PlaylistName;
		GM->CurrentPlaylistId = Playlist->PlaylistId;
	}

	static bool hitWarmupStarts = false;
	if (!hitWarmupStarts) {
		auto WarmupStarts = GetAll<AFortPlayerStartWarmup>();
		auto WarmupNum = WarmupStarts.Num();
		WarmupStarts.Free();
		if (WarmupNum == 0) return false;
		hitWarmupStarts = true;
	}
        if (!GS->MapInfo) return false;

	static bool bListening = false;
	if (!bListening) {
		bListening = true;
		GS->OnRep_CurrentPlaylistInfo();
		GS->OnRep_CurrentPlaylistId();

		using CreateNetDriverType = UNetDriver * (*)(UEngine*, UWorld*, FName);
		using InitListenType = bool(*)(UNetDriver*, UWorld*, FURL&, bool, FString&);
		using SetWorldType = void(*)(UNetDriver*, UWorld*);

		auto GND = UKismetStringLibrary::Conv_StringToName(L"GameNetDriver");
		auto NetDriver = ((CreateNetDriverType)CreateNetDriver)(UEngine::GetEngine(), UWorld::GetWorld(), GND);
		NetDriver->World = UWorld::GetWorld();
		NetDriver->NetDriverName = GND;

		UWorld::GetWorld()->NetDriver = NetDriver;
		for (auto& Collection : UWorld::GetWorld()->LevelCollections) Collection.NetDriver = NetDriver;

		FString Err;
		FURL URL;
		URL.Port = 7777;

		((InitListenType)InitListen)(NetDriver, UWorld::GetWorld(), URL, false, Err);
		((SetWorldType)SetWorld)(NetDriver, UWorld::GetWorld());

		GM->bWorldIsReady = true;
	}
	ReadyToStartMatchOG(GM);
	return GM->AlivePlayers.Num() > 0;
}

APawn* SpawnDefaultPawnForHook(AFortGameModeAthena* GM, AFortPlayerControllerAthena* PC, AActor* StartSpot) {
	return GM->SpawnDefaultPawnAtTransform(PC, StartSpot->GetTransform());
}



void (*HandleStartingNewPlayerOG)(AGameModeBase*, APlayerController*);
void HandleStartingNewPlayerHook(AGameModeBase* GM, APlayerController* NewPlayer) {
	auto GS = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
	if (GS->GamePhase >= EAthenaGamePhase::Aircraft) return NewPlayer->ClientReturnToMainMenu(L"womp womp");
	AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)NewPlayer->PlayerState;

	PlayerState->SquadId = PlayerState->TeamIndex - 3;
	PlayerState->OnRep_SquadId();

	FGameMemberInfo Member;
	Member.MostRecentArrayReplicationKey = -1;
	Member.ReplicationID = -1;
	Member.ReplicationKey = -1;
	Member.TeamIndex = PlayerState->TeamIndex;
	Member.SquadId = PlayerState->SquadId;
	Member.MemberUniqueId = PlayerState->UniqueId;

	GS->GameMemberInfoArray.Members.Add(Member);
	GS->GameMemberInfoArray.MarkArrayDirty();

	return HandleStartingNewPlayerOG(GM, NewPlayer);
}

namespace GameMode {
	void HookFunctions() {
		Hook(ReadyToStartMatch, ReadyToStartMatchHook, ReadyToStartMatchOG);
		Hook<AFortGameModeAthena>(SpawnDefaultPawnForVft, SpawnDefaultPawnForHook);
		Hook<AFortGameModeAthena>(HandleStartingNewPlayerVft, HandleStartingNewPlayerHook, HandleStartingNewPlayerOG);
	}
}
