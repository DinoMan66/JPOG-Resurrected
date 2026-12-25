// AVisibleUnit: moving and animating the unit, and its components.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AActiveUnit.h"
#include "AAccessorCollection.h"
#include "AAnimatableObject.h"
#include "AResearchItem.h"
#include "ASteer.h"
#include "AUnitComponent.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitTraits.h"
#include "TNewDelete.h"

const AUnitComponent* AVisibleUnit::GetComponent(const Toshi::TClass& c) const
{
    int index = GetComponentIndex(c);
    return index != -1 ? m_ppComponents[index] : 0;
}

void AVisibleUnit::GetComponents(const Toshi::TClass& c, Toshi::TNodeList<Toshi::TNodeWrapper<AUnitComponent> >& components)
{
    for (int i = 0; i < m_iNumComponents; i++)
    {
        if (m_ppComponents[i]->GetClass().IsA(c))
        {
            components.InsertTail(new Toshi::TNodeWrapper<AUnitComponent>(m_ppComponents[i]));
        }
    }
}

void AVisibleUnit::SetResearchUpgradeEffect(AResearchItem* item, bool effect)
{
    AAccessorCollection collection;
    FillAccessorCollection(collection);
    collection.AccessSet(item->GetName(), effect);
}

bool AVisibleUnit::Imp_UpdateMovement(float deltaTime)
{
    if (m_pSteer == 0)
    {
        return false;
    }
    bool moved = m_pSteer->Update(deltaTime);
    RefreshCollisionGeom();
    return moved;
}

float AVisibleUnit::LoadBaseWalkSpeedScale()
{
    AUnitFactoryUnitType* typeInfo = m_pTypeInfo;
    float scale = 1.0f;
    float speed;
    if (typeInfo->GetUnitAttribute(speed, AUnitTraits::GetTraitString(11), "Traits") == true)
    {
        if (typeInfo->GetUnitAttribute(scale, AUnitTraits::GetTraitString(12), "Traits") == true && scale > 0.0f)
        {
            return speed / scale;
        }
    }
    return 1.0f;
}

float AVisibleUnit::LoadBaseRunSpeedScale()
{
    AUnitFactoryUnitType* typeInfo = m_pTypeInfo;
    float scale = 1.0f;
    float speed;
    if (typeInfo->GetUnitAttribute(speed, AUnitTraits::GetTraitString(11), "Traits") == true)
    {
        if (typeInfo->GetUnitAttribute(scale, AUnitTraits::GetTraitString(13), "Traits") == true && scale > 0.0f)
        {
            return speed / scale;
        }
    }
    return 1.0f;
}
