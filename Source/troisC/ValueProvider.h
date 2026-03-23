#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ValueProvider.generated.h"

UINTERFACE(BlueprintType)
class UValueProvider : public UInterface
{
	GENERATED_BODY()
};

class IValueProvider
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	int32 GetValue() const;
};
