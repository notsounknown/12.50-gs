#pragma once
#include "pch.h"

template <typename T = AActor>
TArray<T*> GetAll() {
    TArray<AActor*> ret;
    UGameplayStatics::GetAllActorsOfClass(UWorld::GetWorld(), T::StaticClass(), &ret);
    return ret;
}

template <typename T = AActor>
TArray<T*> GetAll(UClass* Class) {
    TArray<AActor*> ret;
    UGameplayStatics::GetAllActorsOfClass(UWorld::GetWorld(), Class, &ret);
    return ret;
}





template<typename T = AActor>
T* SpawnActorUnfinished(UClass* Class, FVector Loc, FRotator Rot = {}, AActor* Owner = nullptr)
{
    FTransform Transform(Loc, Rot);

    return (T*)UGameplayStatics::GetDefaultObj()->BeginDeferredActorSpawnFromClass(UWorld::GetWorld(), Class, Transform, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn, Owner);
}


template<typename T = AActor>
T* FinishSpawnActor(AActor* Actor, FVector Loc, FRotator Rot)
{
    FTransform Transform(Loc, Rot);

    return (T*)UGameplayStatics::GetDefaultObj()->FinishSpawningActor(Actor, Transform);
}

template<typename T = AActor>
T* SpawnActor(UClass* Class, FVector Loc, FRotator Rot = {}, AActor* Owner = nullptr)
{
    return (T*)SpawnActor(Class, Loc, Rot, Owner);
}

template<typename T = AActor>
T* SpawnActor(UClass* Class, FTransform Transform, AActor* Owner = nullptr)
{
    return (T*)SpawnActor(Class, Transform, Owner);
}

template<typename T>
T* SpawnActor(FVector Loc, FRotator Rot, AActor* Owner = nullptr)
{
    return (T*)SpawnActor(T::StaticClass(), Loc, Rot, Owner);
}

template<typename T>
T* SpawnActor(FTransform Transform, AActor* Owner = nullptr)
{
    return (T*)SpawnActor(T::StaticClass(), Transform, Owner);
}

template<typename ...Args>
void Log(Args && ...args)
{
    cout << "LogAtlas: Display: ";
    (cout << ... << args);
    cout << endl;
}


inline void* nullptrForHook = nullptr;

template<typename T = void*>
__forceinline void Hook(uintptr_t ptr, void* detour, T& og = nullptrForHook) {
    MH_CreateHook(LPVOID(ptr), detour, is_same_v<T, void*> ? nullptr : (LPVOID*)&og);
}

template<typename U, typename T = void*>
__forceinline void Hook(uint32_t idx, void* detour, T& og = nullptrForHook) {
    auto VTable = (void**)U::GetDefaultObj()->VTable;
    if (!is_same_v<T, void*>)
        og = (T)VTable[idx];

    DWORD vpog;
    VirtualProtect(VTable + idx, 8, PAGE_EXECUTE_READWRITE, &vpog);
    VTable[idx] = detour;
    VirtualProtect(VTable + idx, 8, vpog, &vpog);
}

template<typename U>
__forceinline void HookEvery(uint32_t idx, void* detour) {
    for (int i = 0; i < UObject::GObjects->Num(); i++) {
        auto Obj = UObject::GObjects->GetByIndex(i);
        if (Obj->IsA<U>()) {
            auto VTable = Obj->VTable;

            DWORD vpog;
            VirtualProtect(VTable + idx, 8, PAGE_EXECUTE_READWRITE, &vpog);
            VTable[idx] = detour;
            VirtualProtect(VTable + idx, 8, vpog, &vpog);
        }
    }
}

__forceinline void PatchByte(uintptr_t ptr, uint8_t byte)
{
    DWORD og;
    VirtualProtect(LPVOID(ptr), 1, PAGE_EXECUTE_READWRITE, &og);
    *(uint8_t*)(ptr) = byte;
    VirtualProtect(LPVOID(ptr), 1, og, &og);
}

__forceinline void PatchU32(uintptr_t ptr, uint32_t u32) {
    DWORD og;
    VirtualProtect(LPVOID(ptr), 4, PAGE_EXECUTE_READWRITE, &og);
    *(uint32_t*)(ptr) = u32;
    VirtualProtect(LPVOID(ptr), 4, og, &og);
}

void NullCall(uint64_t Offset) {
    for (int i = 0; i < 5; i++) PatchByte(ImageBase + Offset + i, 0x90); // call -> nop
}

__forceinline UObject* InternalFindObject(string ObjectPath, UClass* Class)
{
    UObject* (*StaticFindObjectInternal)(UClass * Class, UObject * Package, const wchar_t* OrigInName, bool ExactClass) = decltype(StaticFindObjectInternal)(StaticFindObject);
    return StaticFindObjectInternal(Class, nullptr, wstring(ObjectPath.begin(), ObjectPath.end()).c_str(), false);
}


__forceinline UObject* InternalLoadObject(string Path, UClass* InClass, UObject* Outer = nullptr)
{
    UObject* (*StaticLoadObjectInternal)(UClass * Class, UObject * InOuter, const TCHAR * Name, const TCHAR * Filename, uint32_t LoadFlags, UObject * Sandbox, bool bAllowObjectReconciliation) = decltype(StaticLoadObjectInternal)(StaticLoadObject);
    return StaticLoadObjectInternal(InClass, Outer, wstring(Path.begin(), Path.end()).c_str(), nullptr, 0, nullptr, false);
}

UObject* FindObject(const char* ObjectPath, UClass* Class) {
    auto Object = InternalFindObject(ObjectPath, Class);
    return Object ? Object : InternalLoadObject(ObjectPath, Class);
}

template <typename T>
__forceinline T* FindObject(const char* ObjectPath, UClass* Class = T::StaticClass())
{
    return (T*)FindObject(ObjectPath, Class);
}


template <typename T>
__forceinline T* FindObject(string ObjectPath, UClass* Class = T::StaticClass())
{
    return (T*)FindObject(ObjectPath.c_str(), Class);
}