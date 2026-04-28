#include "ASGameMode.h"

#include "ASExplorerCharacter.h"

AASGameMode::AASGameMode()
{
	DefaultPawnClass = AASExplorerCharacter::StaticClass();
}
