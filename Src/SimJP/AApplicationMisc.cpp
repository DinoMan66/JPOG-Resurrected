// AApplication: ends the task trees.
#include "AApplication.h"
#include "ARootTask.h"
#include "ARegisteredClasses.h"

bool AApplication::OnDestroy()
{
    m_pRootTask->DestroyTask();
    m_pInputRootTask->DestroyTask();
    m_pRenderRootTask->DestroyTask();
    return true;
}
