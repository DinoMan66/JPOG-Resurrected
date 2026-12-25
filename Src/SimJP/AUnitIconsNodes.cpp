// AUnitIcons: adding, finding and removing the icons; RemoveIcon and FindIcon are in AUnitIconsFind.cpp.
#include "AUnitManager.h"
#include "AUnitIcons.h"
#include "ASaveData.h"
#include "AUnit.h"
#include "TNewDelete.h"

extern AUnitIconAnim g_8b7d58[];

bool AUnitIcons::AddIcon(unsigned int uid, bool show)
{
    RemoveIcon(uid);
    AUnitIconNode* node = new AUnitIconNode;
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(uid, node->m_oUnit);
    node->m_uiFlags = show ? 2 : 0;
    node->m_iIconID = 0;
    node->m_uiScreenX = 0;
    node->m_uiScreenY = 0;
    node->m_unk20 = 0.0f;
    sm_oUnitIcons.InsertTail(node);
    return true;
}

bool AUnitIcons::UpdateIcon(AUnit* unit, bool show)
{
    AUnitIconNode* node = FindIcon(unit->GetUID());
    if (node == 0)
    {
        node = new AUnitIconNode;
        sm_oUnitIcons.InsertTail(node);
    }
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(unit->GetUID(), node->m_oUnit);
    node->m_uiFlags = show ? 2 : 0;
    node->m_iIconID = 0;
    node->m_uiScreenX = 0;
    node->m_uiScreenY = 0;
    node->m_unk20 = 0.0f;
    return true;
}

AUnitAnimIconNode& AUnitIcons::AddAnimIcon(unsigned int uid, unsigned int flags)
{
    RemoveIcon(uid);
    AUnitAnimIconNode* node = new AUnitAnimIconNode;
    sm_oUnitIconsAnimating.InsertTail(node);
    node->m_ucFrame = 0;
    node->m_iAnim = 0;
    node->m_unk24 = 1.0f / 30.0f;
    node->m_unk28 = 1.0f / 30.0f;
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(uid, node->m_oUnit);
    node->m_uiFlags = flags | 4;
    node->m_iIconID = 0;
    node->m_uiScreenX = 0;
    node->m_uiScreenY = 0;
    node->m_unk20 = 0.0f;
    return *node;
}

bool AUnitIcons::SetIconAnim(AUnitAnimIconNode& node, EIconAnims anim)
{
    node.m_ucFrame = 0;
    node.m_iAnim = anim;
    node.m_iIconID = g_8b7d58[anim].m_piIconIDs[0];
    return true;
}

// Old save files hold the icons, which are read and not used.
bool AUnitIcons::Deserialise(ASaveData& saveData)
{
    int version = saveData.GetClassVersionMajor(m_sClass);
    if (version < 2)
    {
        unsigned int flags;
        saveData.GetValue("Flags", flags);
        int numItems;
        saveData.GetValue("NumItems", numItems);
        for (int i = 0; i < numItems; i++)
        {
            AUnitIconNode node;
            int iconID;
            AUnitManager::GetUnitManager()->DeserialiseUnitProxy(saveData, node.m_oUnit);
            saveData.GetValue("NodeFlags", node.m_uiFlags);
            saveData.GetValue("NodeScreenX", node.m_uiScreenX);
            saveData.GetValue("NodeScreenY", node.m_uiScreenY);
            saveData.GetValue("NodeIconID", iconID);
        }
    }
    return true;
}

AUnitIcons::~AUnitIcons()
{
    sm_oUnitIcons.DeleteAll();
    sm_oUnitIconsAnimating.DeleteAll();
    DestroyIcons();
}
