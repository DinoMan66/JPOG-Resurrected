// AAwardItem: one award the park can win.
#include "AAwardItem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAwardItem)

const Toshi::TNodeList<AAwardEffect>& AAwardItem::GetEffects() const
{
    return m_oEffects;
}

const Toshi::TNodeList<AAwardRequirement>& AAwardItem::GetRequirements() const
{
    return m_oRequirements;
}

bool AAwardItem::IsRetractable() const
{
    return m_bRetractable;
}

AAwardManager::Category AAwardItem::GetCategory() const
{
    return m_eCategory;
}

int AAwardItem::GetUID() const
{
    return m_iUID;
}

Toshi::TLString AAwardItem::GetDescription() const
{
    return m_oDescription;
}

Toshi::TLString AAwardItem::GetScreenName() const
{
    return m_oScreenName;
}

AAwardManager::AwardStatus AAwardItem::GetStatus() const
{
    return g_85007c->GetItemStatus(this);
}

