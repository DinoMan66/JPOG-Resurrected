// TScheduler: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TKernelSystem.h"
#include "TKernelTask.h"
#include "TKernelThreads.h"

namespace Toshi {

void TScheduler::DestroyAllTasks()
{
    if (m_oTree.m_oRoot.m_pChild) {
        DestroyTask(*m_oTree.m_oRoot.m_pChild);
        DestroyDyingTasks(m_oTree.m_oRoot.m_pChild);
    }
}

// Makes a task of the given class: first as the first task of the tree, then, if a parent is given, below the parent.
TTask* TScheduler::CreateTask(const TClass& taskClass, TTask* parent)
{
    TTask* task = static_cast<TTask*>(taskClass.CreateObject());
    task->m_pScheduler = this;
    m_oTree.InsertAtRoot(task);
    m_oTree.m_oRoot.m_pChild = task;
    if (parent != 0) {
        m_oTree.Remove(*task, false);
        m_oTree.Insert(parent, task);
    }
    return task;
}

// Deletes the dying tasks among task, its siblings and everything below them, last sibling first.
void TScheduler::DestroyDyingTasks(TTask* task)
{
    if (task == 0) {
        return;
    }
    TTask* current = task->Prev();
    while (current != 0) {
        TTask* previous = current->Prev();
        if (current == task) {
            previous = 0;
        }
        if ((current->m_uFlags & 4) != 0) {
            DeleteTask(current);
        } else if (current->Child() != 0) {
            DestroyDyingTasks(current->Child());
        }
        current = previous;
    }
}

// Updates task, its siblings and everything below them; a task whose OnUpdate returns false keeps its children still.
void TScheduler::UpdateActiveTasks(TTask* task)
{
    TTask* current = task;
    while (current != 0) {
        TTask* next = current->Next();
        if (next == task) {
            next = 0;
        }
        bool updateChildren;
        if (current->IsCreated() == true && current->IsActive() == true) {
            updateChildren = current->OnUpdate(m_fTimeDelta);
            if (m_pKernelInterface->IsPaused() == true) {
                return;
            }
        } else {
            updateChildren = true;
        }
        if (current->Child() != 0 && updateChildren == true) {
            UpdateActiveTasks(current->Child());
        }
        current = next;
    }
}

void TScheduler::UpdateActiveTasksKernelPaused(TTask* task)
{
    TTask* current = task;
    while (current != 0) {
        TTask* next = current->Next();
        if (next == task) {
            next = 0;
        }
        bool updateChildren;
        if (current->IsCreated() == true && current->IsActive() == true) {
            updateChildren = current->OnUpdateKernelPaused();
        } else {
            updateChildren = true;
        }
        if (current->Child() != 0 && updateChildren == true) {
            UpdateActiveTasksKernelPaused(current->Child());
        }
        current = next;
    }
}

// Marks task, its siblings and everything below them as dying.
void TScheduler::DestroyTaskRecurse(TTask* task)
{
    TTask* current = task;
    while (current != 0) {
        current->m_uFlags |= 4;
        if (current->Child() != 0) {
            DestroyTaskRecurse(current->Child());
        }
        current = m_oTree.NextSibling(current, task);
    }
}

// Deletes task and its siblings, last sibling first.
void TScheduler::DeleteTaskRecurse(TTask* task)
{
    if (task == 0) {
        return;
    }
    TTask* current = task->Prev();
    while (current != 0) {
        TTask* previous = current->Prev();
        if (previous == current) {
            previous = 0;
        }
        DeleteTaskAtomic(current);
        current = previous;
    }
}

// Walks the task, its siblings and everything below them.  Nothing is printed in this build
void TScheduler::Debug_PrintTaskTree_Rescurse(const TTask* task, int depth) const
{
    const TTask* current = task;
    while (current != 0) {
        const TTask* next = current->Next();
        if (next == task) {
            next = 0;
        }
        if (current->Child() != 0) {
            Debug_PrintTaskTree_Rescurse(current->Child(), depth + 1);
        }
        current = next;
    }
}

} // namespace Toshi
