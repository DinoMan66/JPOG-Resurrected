// AMainTask (SimJP.exe): constructor and destructor, kept apart from the class factories in AMainTask.cpp so that they
// call the constructor out of line, as the original does.
#include "AMainTask.h"

AMainTask::AMainTask()
{
    m_fTime = 0.0f;
}

AMainTask::~AMainTask()
{
}
