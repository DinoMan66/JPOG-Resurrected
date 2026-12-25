// AFrontEndController (SimJP.exe): the front end's task. Its constructor is kept apart from the class factories in
// ARegisteredClasses.cpp, which call it out of line.
#include "AFrontEndController.h"

void AFrontEndController::OnDestroy()
{
    TTask::OnDestroy();
}

bool AFrontEndController::OnCreate()
{
    return TTask::OnCreate();
}

AFrontEndController::~AFrontEndController()
{
}

AFrontEndController::AFrontEndController()
{
}
