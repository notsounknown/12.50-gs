#pragma once
#include "pch.h"
#include "Utils.h"

bool RetTrue() {
	return true;
}

void (*TickFlushOG)(UNetDriver*);
void TickFlushHook(UNetDriver* Driver) {
	if (Driver->ReplicationDriver) ((void (*)(UReplicationDriver*)) ServerReplicateActors)(Driver->ReplicationDriver);
	return TickFlushOG(Driver);
}

int GetNetMode() {
	return 1;
}

void* (*DispatchRequestOG)(__int64, __int64, __int64);
void* DispatchRequestHook(__int64 a1, __int64 a2, __int64 a3) {
	return DispatchRequestOG(a1, a2, 3);
}

namespace Misc {
	void HookFunctions() {
		Hook(TickFlush, TickFlushHook, TickFlushOG);
		Hook(WorldNetMode, GetNetMode);
		PatchByte(EncryptionPatch, 0x74);
		PatchByte(GameSessionPatch, 0x85);
		Hook(DispatchRequest, DispatchRequestHook, DispatchRequestOG);

		for (auto& NullFunc : NullFuncs) PatchByte(NullFunc, 0xC3);
		for (auto& RetTrueFunc : RetTrueFuncs) Hook(RetTrueFunc, RetTrue);
	}
}