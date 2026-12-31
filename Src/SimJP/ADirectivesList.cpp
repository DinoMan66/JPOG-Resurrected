// ADirectivesList
#include <stddef.h>
#include "AActiveUnit.h"
#include "TNewDelete.h"

const ADirectiveNode* ADirectivesList::GetDirective() const
{
    if (!m_oList.IsEmpty())
    {
        return m_oList.Head();
    }
    return NULL;
}

bool ADirectivesList::IsEmpty() const
{
    if (!m_oList.IsEmpty())
    {
        return false;
    }
    return true;
}

void __stdcall ADirectivesList::DeinitialiseStatic()
{
}

void __stdcall ADirectivesList::InitialiseStatic()
{
}

Toshi::TClass& ADirectivesList::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall ADirectivesList::CreateObjectInPlace(void* memory)
{
    return new (memory) ADirectivesList;
}

Toshi::TObject* __stdcall ADirectivesList::CreateObject()
{
    return new ADirectivesList;
}

bool ADirectivesList::DeleteDirective()
{
    if (!m_oList.IsEmpty())
    {
        m_unk14.InsertTail(m_oList.RemoveHead());
        return true;
    }
    return false;
}

bool ADirectivesList::NewDirective(const ADirectiveNode& directive)
{
    ADirectiveNode* node = m_unk14.IsEmpty() ? new ADirectiveNode : m_unk14.RemoveHead();
    node->m_uiType = directive.m_uiType;
    m_oList.InsertTail(node);
    return true;
}

bool ADirectivesList::NewDirective(unsigned int type)
{
    ADirectiveNode* node = m_unk14.IsEmpty() ? new ADirectiveNode : m_unk14.RemoveHead();
    node->m_uiType = type;
    m_oList.InsertHead(node);
    return true;
}

ADirectivesList::ADirectivesList()
{
    m_unk14.InsertTail(new ADirectiveNode);
}
