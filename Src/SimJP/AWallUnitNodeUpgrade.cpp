// AWallUnitNode: another size of wall. The third letter in the name of a wall's unit is the size, 1 to 3.
#include "AWallUnitNode.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AUnitTraits.h"
#include "TCString.h"
#include "TSystem.h"

void AWallUnitNode::SetType(WALLTYPE wallType)
{
    m_eType = wallType;
    if (m_pUnit && m_eType < 12)
    {
        Toshi::TCString name(m_pUnit->GetTypeInfo()->GetName());
        if (m_eType < 4)
        {
            name[2] = '1';
        }
        else if (m_eType < 8)
        {
            name[2] = '2';
        }
        else
        {
            name[2] = '3';
        }
        Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get(name);
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(typeName);
        m_pUnit->GetTypeInfo()->DecrUnitCount();
        type->IncrUnitCount();
        m_pUnit->SetTypeInfo(type);
        float health;
        m_pUnit->GetTypeInfo()->GetUnitAttribute(health, AUnitTraits::GetTraitString(0), "Traits");
        SetHealth(health);
    }
    AWallManager::GetWallManager()->SetRenderBufDirty(static_cast<unsigned int>(m_oPosition.x), static_cast<unsigned int>(m_oPosition.z));
    AWallManager::GetWallManager()->PrecacheModel(m_eType);
}

// To the largest size at once, or to the next one
void AWallUnitNode::UpgradeAsNonAddon(bool upgrade)
{
    if (upgrade)
    {
        if (m_eType < 4)
        {
            m_eType = static_cast<WALLTYPE>(m_eType + 8);
        }
        else
        {
            m_eType = static_cast<WALLTYPE>(m_eType + 4);
        }
    }
    else
    {
        m_eType = static_cast<WALLTYPE>(m_eType + 4);
    }
    if (m_pUnit)
    {
        Toshi::TCString name(m_pUnit->GetTypeInfo()->GetName());
        if (upgrade)
        {
            name[2] = '3';
        }
        else
        {
            name[2]++;
        }
        Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get(name);
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(typeName);
        m_pUnit->GetTypeInfo()->DecrUnitCount();
        type->IncrUnitCount();
        m_pUnit->SetTypeInfo(type);
        float health;
        m_pUnit->GetTypeInfo()->GetUnitAttribute(health, AUnitTraits::GetTraitString(0), "Traits");
        SetHealth(health);
    }
    AWallManager::GetWallManager()->SetRenderBufDirty(static_cast<unsigned int>(m_oPosition.x), static_cast<unsigned int>(m_oPosition.z));
    AWallManager::GetWallManager()->PrecacheModel(m_eType);
}

// The types of an add-on follow each other by one, those of a wall by four
void AWallUnitNode::UpgradeAsAddon(bool upgrade)
{
    if (m_eType >= 12)
    {
        if (upgrade)
        {
            if (m_eType == 12)
            {
                m_eType = static_cast<WALLTYPE>(14);
            }
            else if (m_eType == 15)
            {
                m_eType = static_cast<WALLTYPE>(17);
            }
            else
            {
                m_eType = static_cast<WALLTYPE>(m_eType + 1);
            }
        }
        else
        {
            m_eType = static_cast<WALLTYPE>(m_eType + 1);
        }
    }
    else if (upgrade)
    {
        if (m_eType < 4)
        {
            m_eType = static_cast<WALLTYPE>(m_eType + 8);
        }
        else
        {
            m_eType = static_cast<WALLTYPE>(m_eType + 4);
        }
    }
    else
    {
        m_eType = static_cast<WALLTYPE>(m_eType + 4);
    }
    if (m_pUnit)
    {
        Toshi::TCString name(m_pUnit->GetTypeInfo()->GetName());
        if (upgrade)
        {
            name[2] = '3';
        }
        else
        {
            name[2]++;
        }
        Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get(name);
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(typeName);
        m_pUnit->GetTypeInfo()->DecrUnitCount();
        type->IncrUnitCount();
        m_pUnit->SetTypeInfo(type);
    }
    AWallManager::GetWallManager()->SetRenderBufDirty(static_cast<unsigned int>(m_oPosition.x), static_cast<unsigned int>(m_oPosition.z));
    AWallManager::GetWallManager()->PrecacheModel(m_eType);
}
