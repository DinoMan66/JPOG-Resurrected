// Z:\Toshi\Source\TKernel\TScheduler.cpp - task destruction entry points and class registration of TScheduler.
#define TOSHI_API __declspec(dllexport)
#include "TKernelSystem.h"
#include "TKernelTask.h"
#include "TKernelThreads.h"

namespace Toshi {

TClass TScheduler::m_sClass("TScheduler", &TObject::m_sClass, TScheduler::CreateObject, TScheduler::CreateObjectInPlace,
                            TScheduler::InitialiseStatic, TScheduler::DeinitialiseStatic, 0x10000);

TScheduler::TScheduler(TKernelInterface* kernelInterface)
    : m_pKernelInterface(kernelInterface),
      m_fTimeDelta(0.0f),
      m_fTotalTime(0.0f),
      m_fDebugSlowTime(1.0f),
      m_iFrameCount(0)
{
}

TScheduler::~TScheduler()
{
}

void TScheduler::Update()
{
    float delta = m_pKernelInterface->GetSystemTimer()->GetDelta();
    m_fTotalTime += delta;
    m_iFrameCount++;
    // the step is clamped to [0, m_fDebugSlowTime] so a stalled frame does not make the game jump
    if (delta < 0.0f) {
        m_fTimeDelta = 0.0f;
    } else if (delta > m_fDebugSlowTime) {
        m_fTimeDelta = m_fDebugSlowTime;
    } else {
        m_fTimeDelta = delta;
    }
    DestroyDyingTasks(m_oTree.m_oRoot.m_pChild);
    UpdateActiveTasks(m_oTree.m_oRoot.m_pChild);
}

void TScheduler::DestroyTask(TTask& task)
{
    if (!(task.m_uFlags & 4)) {
        task.m_uFlags |= 4;
        DestroyTaskRecurse(task.m_pChild);
    }
}

void TScheduler::DeleteTask(TTask* task)
{
    DeleteTaskRecurse(task->m_pChild);
    DeleteTaskAtomic(task);
}

TNodeTree<TTask>* TScheduler::GetTree()
{
    return &m_oTree;
}

void TScheduler::Debug_PrintTaskTree() const
{
}

void TScheduler::SetDebugSlowTime(bool slow)
{
    m_fDebugSlowTime = slow ? 0.01f : 1.0f;
}

void TScheduler::UpdateKernelPaused()
{
    UpdateActiveTasksKernelPaused(m_oTree.m_oRoot.m_pChild);
}

void __stdcall TScheduler::DeinitialiseStatic()
{
}

void __stdcall TScheduler::InitialiseStatic()
{
}

TObject* __stdcall TScheduler::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TScheduler::CreateObject()
{
    return 0;
}

TClass& TScheduler::GetClass() const
{
    return m_sClass;
}

} // namespace Toshi
