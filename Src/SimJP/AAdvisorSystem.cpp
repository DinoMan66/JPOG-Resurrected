// AAdvisorSystem (SimJP.exe): the advisor task. Its constructor and destructor are kept apart from the class
// factories in ARegisteredClasses.cpp, which call the constructor out of line.
#include "ARegisteredClasses.h"

AAdvisorSystem::AAdvisorSystem()
{
}

AAdvisorSystem::~AAdvisorSystem()
{
}

bool AAdvisorSystem::OnCreate()
{
    return TTask::OnCreate();
}

void AAdvisorSystem::OnDeactivate()
{
    TTask::OnDeactivate();
}

void AAdvisorSystem::OnActivate()
{
    TTask::OnActivate();
}
