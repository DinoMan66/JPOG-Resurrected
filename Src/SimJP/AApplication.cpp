// AApplication
#include "AGUISystem.h"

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
