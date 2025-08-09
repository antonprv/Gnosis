// Created by Anton Piruev in 2025. Any commercial use of derivative work is strictly prohibited.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */

 // Template function for debug casting with logging
template <typename T>
T* DebugCastWithLog(UObject* Obj)
{
#if UE_BUILD_SHIPPING
    return Cast<T>(Obj);
#else
    const FString ExpectedTypeName = T::StaticClass()->GetName();

    if (!Obj)
    {
        UE_LOG(LogTemp, Error, TEXT("DebugCast failed: Object is nullptr. Expected type: %s"), *ExpectedTypeName);
        return nullptr;
    }
    
    T* Result = Cast<T>(Obj);
    if (!Result)
    {
        UE_LOG(LogTemp, Error, TEXT("DebugCast failed: Object '%s' is not of type %s"),
            *Obj->GetName(), *ExpectedTypeName);
        checkNoEntry(); // Force crash in Debug/Dev builds
    }
    return Result;
#endif
}

// Performs a debug cast with automatic logging of type mismatches.
// In non-shipping builds: logs an error and triggers a check if the cast fails.
// In shipping builds: behaves like a regular Cast<> without logging or crash.
#define DEBUG_CAST_LOG(Type, Obj) DebugCastWithLog<Type>(Obj)

class GnosisUtils
{
public:
	GnosisUtils();
	~GnosisUtils();
};
