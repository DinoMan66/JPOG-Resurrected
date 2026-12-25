// TScheduler::DeleteTaskAtomic, which calls DeleteTaskRecurse out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelSystem.h"
#include "TKernelTask.h"
#include "TKernelThreads.h"

namespace Toshi {

// Deletes one task and everything below it. The parent task is asked first and told afterwards.
void TScheduler::DeleteTaskAtomic(TTask* task)
{
    if (task == 0) {
        return;
    }
    bool canDelete = true;
    TTask* parent = task->Parent();
    if (IsTask(parent) == true) {
        if (!parent->IsDying()) {
            canDelete = parent->OnChildDying(task);
        }
    }
    if (canDelete == true) {
        if (task->Child() != 0) {
            DeleteTaskRecurse(task->Child());
        }
        TClass& taskClass = task->GetClass();
        task->OnDestroy();
        m_oTree.Remove(*task, false);
        delete task;
        if (IsTask(parent) == true) {
            parent->OnChildDied(taskClass, task);
        }
    }
}

} // namespace Toshi
