// AMissionController's task functions.
#include "AMissionController.h"
#include "AMission.h"
#include "AOptions.h"


// On creation the controller registers its script functions and the
// missions' action functions, listens for the options being loaded, and reads
// the list of missions.
bool AMissionController::OnCreate()
{
    RegisterInternalFunctions();
    AMission::RegisterActionFunctions();
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    LoadMissionsList();
    return TTask::OnCreate();
}

// When the options are loaded the controller reads its mission flags from
// them, then writes them back.
bool AMissionController::OnOptionLoad(AMissionController* controller, AOptions* options, AOptionLoadEvent* event)
{
    controller->DeserialiseOptions(*options);
    controller->SerialiseOptions(*options);
    return true;
}
