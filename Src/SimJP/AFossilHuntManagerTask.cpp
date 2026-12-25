// AFossilHuntManager (SimJP.exe): the task callback. It is kept apart from AFossilHuntManager.cpp so that it calls
// Load out of line, as the original does.
#include "AFossilHuntManager.h"
#include "AGameController.h"

// While a park is being set up (AGameController::IsInitialisePark), the fossil hunt settings are read from the data file.
bool AFossilHuntManager::OnCreate()
{
    if (AGameController::IsInitialisePark() == true)
        Load("Data/FslHunt.ini");
    return true;
}
