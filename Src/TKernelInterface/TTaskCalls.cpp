// TTask: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelTask.h"
#include "TKernelSystem.h"

namespace Toshi {

TTask::TTask()
{
    m_uFlags = 0;
    m_sClass.GetVersion();
}

// Runs OnCreate once. A task that fails to create destroys itself.
bool TTask::Create()
{
    if (!IsCreated()) {
        if (!OnCreate()) {
            OnDestroy();
            m_pTree->Remove(*this, false);
            delete this;
            return false;
        }
        m_uFlags |= 1;
        Activate(true);
    }
    return true;
}

// Destroys a task that was never created.
bool TTask::CreateFailed()
{
    if (!IsCreated()) {
        m_pTree->Remove(*this, false);
        delete this;
    }
    return false;
}

TKernelInterface* TTask::GetKernel()
{
    return GetScheduler()->GetKernelInterface();
}

} // namespace Toshi
