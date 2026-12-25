// ADummyTask (SimJP.exe): a task with only a name. Its constructor is kept apart from the class factories in
// ARegisteredClasses.cpp, which call it out of line.
#include "ADummyTask.h"

void ADummyTask::SetName(char* name)
{
    m_strName = name;
}

bool ADummyTask::OnUpdate(float deltaTime)
{
    return TTask::OnUpdate(deltaTime);
}

ADummyTask::ADummyTask()
{
}
