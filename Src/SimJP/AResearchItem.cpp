// AResearchItem: one thing that can be researched.
#include "AResearchItem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TNewDelete.h"
#include "AResearchEffect.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AResearchItem)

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

Toshi::TLString AResearchItem::GetDescription() const
{
    return m_oDescription;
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

void AResearchItem::OnRetract(bool refund)
{
    for (Toshi::TNodeList<AResearchEffect>::Iterator it = m_oEffects.Begin(); it != m_oEffects.End(); ++it)
    {
        it->OnRetract(this, refund);
    }
}

void AResearchItem::OnAvailable(bool sendMail)
{
    for (Toshi::TNodeList<AResearchEffect>::Iterator it = m_oEffects.Begin(); it != m_oEffects.End(); ++it)
    {
        it->OnAvailable(this, !sendMail ? false : (m_bSendMailOnAvailable ? true : false));
    }
}

void AResearchItem::OnApplyToUnit(AUnit* unit)
{
    for (Toshi::TNodeList<AResearchEffect>::Iterator it = m_oEffects.Begin(); it != m_oEffects.End(); ++it)
    {
        it->OnApplyToUnit(this, unit);
    }
}

void AResearchItem::OnReceive(bool sendMail)
{
    for (Toshi::TNodeList<AResearchEffect>::Iterator it = m_oEffects.Begin(); it != m_oEffects.End(); ++it)
    {
        it->OnReceive(this, !sendMail ? false : (m_bSendMailOnReceive ? true : false));
    }
    if (sendMail)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(m_iReceiveSound);
    }
}
