// AResearchItem: one thing that can be researched.
#include "AResearchItem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AResearchItem)

void AResearchItem::SetPaidFor(bool paidFor)
{
    m_bPaidFor = paidFor;
}

const Toshi::TNodeList<AResearchEffect>& AResearchItem::GetEffects() const
{
    return m_oEffects;
}

const Toshi::TNodeList<AResearchRequirement>& AResearchItem::GetRequirements() const
{
    return m_oRequirements;
}

AResearchManager::Category AResearchItem::GetCategory() const
{
    return m_eCategory;
}

bool AResearchItem::IsSendMailOnRecieve() const
{
    return m_bSendMailOnReceive;
}

bool AResearchItem::IsSendMailOnAvail() const
{
    return m_bSendMailOnAvailable;
}

bool AResearchItem::IsRetractable() const
{
    return m_bRetractable;
}

bool AResearchItem::IsPaidFor() const
{
    return m_bPaidFor;
}

float AResearchItem::GetProgress() const
{
    return m_fProgress;
}

Toshi::TGUITextureSection* AResearchItem::GetIcon() const
{
    return m_pIcon;
}

int AResearchItem::GetPriceCost() const
{
    return m_iPriceCost;
}

int AResearchItem::GetTimeCost() const
{
    return m_iTimeCost;
}

Toshi::TLString AResearchItem::GetDescription() const
{
    return m_oDescription;
}

Toshi::TLString AResearchItem::GetScreenName() const
{
    return m_oScreenName;
}

int AResearchItem::GetUID() const
{
    return m_iUID;
}


void AResearchItem::SetProgress(float progress)
{
    m_fProgress = progress;
}

AResearchManager::ResearchStatus AResearchItem::GetStatus() const
{
    return g_850080->GetItemStatus(this);
}

bool AResearchItem::operator==(const AResearchItem& other) const
{
    return m_oName == other.m_oName;
}
