// AMainTask: the task at the root of the game's task tree.
#include "AMainTask.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMainTask)

void AMainTask::OnChildDied(const Toshi::TClass& type, const Toshi::TTask* child)
{
}

bool AMainTask::OnChildDying(const Toshi::TTask* child)
{
    return true;
}

void AMainTask::OnDestroy()
{
}

bool AMainTask::OnUpdate(float deltaTime)
{
    m_fTime += deltaTime;
    return true;
}

// The original calls TTask::Create here, not TTask::OnCreate: the import slot it calls through is Create's.
bool AMainTask::OnCreate()
{
    return TTask::Create();
}
