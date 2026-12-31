// AApplication
#define TOSHI_PSTRING_FREELIST_API __declspec(dllimport)
#include "AApplication.h"
#include "ADummyTask.h"
#include "AGUISystem.h"
#include "ALocale.h"
#include "ARootTask.h"
#include "PProperties.h"
#include "TCString.h"
#include "TGUIWidgetAction.h"
#include "TIndexBlockResource.h"
#include "TKernelInterface.h"
#include "TLString.h"
#include "TMemory.h"
#include "TPString.h"
#include "TScheduler.h"
#include "TSystem.h"
#include "TTextureResourceHAL.h"
#include "TVertexBlockResource.h"

extern AApplication g_oTheApp;

ADummyTask* AApplication::GetRenderRootTask() const
{
    return m_pRenderRootTask;
}

ADummyTask* AApplication::GetUpdate3RootTask() const
{
    return m_pUpdate3RootTask;
}

ADummyTask* AApplication::GetUpdate2RootTask() const
{
    return m_pUpdate2RootTask;
}

ADummyTask* AApplication::GetUpdate1RootTask() const
{
    return m_pUpdate1RootTask;
}

ADummyTask* AApplication::GetInputRootTask() const
{
    return m_pInputRootTask;
}

ARootTask* AApplication::GetRootTask() const
{
    return m_pRootTask;
}

// Sets the pools up for the sizes the game needs, loads the language and the interface modules and makes the tasks that
// all others hang on.
bool AApplication::OnCreate(int argc, char** const argv)
{
    Toshi::TSystem::CreateCStringPoolExplicit("data\\strpool.dat", 1024, 12000);
    PProperties::GetFreeList().SetCapacity(5500);
    PProperties::GetFreeList().SetGrowSize(250);
    PProperties::PProperty::GetFreeList().SetCapacity(40000);
    PProperties::PProperty::GetFreeList().SetGrowSize(2000);
    Toshi::TGUIWidgetAction::GetFreeList().SetCapacity(32);
    Toshi::TLocalisedString::GetFreeList().SetCapacity(5000);
    Toshi::TPooledCString::GetFreeList().SetCapacity(2000);
    Toshi::TPooledWString::GetFreeList().SetCapacity(4000);
    Toshi::TTextureResourceHAL::GetFreeList().SetCapacity(256);
    Toshi::TIndexBlockResource::GetFreeList().SetCapacity(200);
    Toshi::TVertexBlockResource::GetFreeList().SetCapacity(450);
    Toshi::TSystem::GetLocale()->LoadInfo("Data/GUI/Locales/Locales.txt");
    Toshi::TMemory::DebugPrintHALMemInfo(0);
    ALocale::SetMeasurementSystem(static_cast<ALocale::MeasurementSystem>(0));
    g_oTheApp.GetKernel()->LoadInterface("TGUIInterface");
    g_oTheApp.GetKernel()->LoadInterface("PGUICore");
    const_cast<Toshi::TClass*>(Toshi::TClass::Find("TGUIInterface", 0))->InitialiseStatic();
    m_pRenderRootTask = static_cast<ADummyTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ADummyTask::m_sClass, 0));
    m_pRenderRootTask->Create();
    m_pRenderRootTask->Activate(true);
    m_pRenderRootTask->SetName("RenderTask");
    m_pUpdate3RootTask = static_cast<ADummyTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ADummyTask::m_sClass, 0));
    m_pUpdate3RootTask->Create();
    m_pUpdate3RootTask->Activate(true);
    m_pUpdate3RootTask->SetName("Update3");
    m_pUpdate2RootTask = static_cast<ADummyTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ADummyTask::m_sClass, 0));
    m_pUpdate2RootTask->Create();
    m_pUpdate2RootTask->Activate(true);
    m_pUpdate2RootTask->SetName("Update2");
    m_pUpdate1RootTask = static_cast<ADummyTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ADummyTask::m_sClass, 0));
    m_pUpdate1RootTask->Create();
    m_pUpdate1RootTask->Activate(true);
    m_pUpdate1RootTask->SetName("Update1");
    m_pInputRootTask = static_cast<ADummyTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ADummyTask::m_sClass, 0));
    m_pInputRootTask->Create();
    m_pInputRootTask->Activate(true);
    m_pInputRootTask->SetName("InputTask");
    m_pRootTask = static_cast<ARootTask*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ARootTask::m_sClass, m_pUpdate2RootTask));
    if (m_pRootTask)
    {
        if (!m_pRootTask->Create())
        {
            return false;
        }
        m_pRootTask->Activate(true);
    }
    g_oTheApp.GetKernel()->GetScheduler()->Debug_PrintTaskTree();
    return TApplication::OnCreate(argc, argv);
}
