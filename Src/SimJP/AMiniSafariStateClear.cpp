// AMiniSafariState (SimJP.exe): leaving its sub-states.
#include "AMiniSafariState.h"

void AMiniSafariState::ClearState_TakePhoto()
{
    AMiniGameState::ClearState_TakePhoto();
    f554e70();
}

void AMiniSafariState::ClearState_UserDriveVehicle()
{
    AMiniGameState::ClearState_UserDriveVehicle();
    f554e70();
}
