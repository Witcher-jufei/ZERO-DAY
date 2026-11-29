#include "ZDGameMode.h"

#include "ZDPlayerCharacter.h"

AZDGameMode::AZDGameMode()
{
    DefaultPawnClass = AZDPlayerCharacter::StaticClass();
}
