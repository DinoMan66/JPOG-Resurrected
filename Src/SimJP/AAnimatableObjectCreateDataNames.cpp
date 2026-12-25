// AAnimatableObjectCreateData: construction and the names (the constructor calls the setters out of line).
#include "AAnimatableObjectCreateData.h"
#include "TNewDelete.h"

AAnimatableObjectCreateData::AAnimatableObjectCreateData()
    : m_uiFlags(0),
      m_eFadeType(static_cast<AFadeDist::Type>(4))
{
    SetModelSize(1.0f);
    SetWalkAnimSpeed(1.0f);
    SetRunAnimSpeed(1.0f);
    SetCached(true);
}

AAnimatableObjectCreateData::~AAnimatableObjectCreateData()
{
    while (!m_oAnimNames.IsEmpty())
    {
        delete m_oAnimNames.RemoveHead();
    }
}

void AAnimatableObjectCreateData::AddAnimName(const Toshi::TCString& name)
{
    AAnimNameNode* node = new AAnimNameNode;
    node->m_oName = static_cast<const char*>(name);
    m_oAnimNames.InsertTail(node);
}

void AAnimatableObjectCreateData::SetUnitName(const Toshi::TCString& name)
{
    m_oUnitName = static_cast<const char*>(name);
}

void AAnimatableObjectCreateData::SetModelName(const Toshi::TCString& name)
{
    m_oModelName = static_cast<const char*>(name);
}
