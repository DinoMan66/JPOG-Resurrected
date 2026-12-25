// AResearchManager: the kinds of requirements and effects.
// The original calls the string assignments and destructors of this file out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AResearchManager.h"
#include "AResearchEffect.h"
#include "AResearchRequirement.h"
#include "PPropertyValue.h"

void AResearchManager::RegisterRequirement(const Toshi::TPCString& name, RequirementCreator create)
{
    m_oRequirementTypes.FindKey(name);
    m_oRequirementTypes.Insert(name, create);
}

AResearchRequirement* AResearchManager::CreateRequirement(const Toshi::TPCString& name, const PPropertyValue* value, AResearchItem* item)
{
    Toshi::TMap<Toshi::TPCString, RequirementCreator, Toshi::TComparator<Toshi::TPCString> >::Iterator it = m_oRequirementTypes.FindKey(name);
    return it.m_index == -1 ? 0 : it->m_oValue(value, item, this);
}

void AResearchManager::RegisterEffect(const Toshi::TPCString& name, EffectCreator create)
{
    m_oEffectTypes.FindKey(name);
    m_oEffectTypes.Insert(name, create);
}

AResearchEffect* AResearchManager::CreateEffect(const Toshi::TPCString& name, const PPropertyValue* value, AResearchItem* item)
{
    Toshi::TMap<Toshi::TPCString, EffectCreator, Toshi::TComparator<Toshi::TPCString> >::Iterator it = m_oEffectTypes.FindKey(name);
    return it.m_index == -1 ? 0 : it->m_oValue(value, item, this);
}
