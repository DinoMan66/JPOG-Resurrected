// AAnimationState: one state of a unit's animation set.
#include "AAnimationState.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TRandom.h"

extern AApplication g_oTheApp;

unsigned int AAnimationState::GetStateID() const
{
    return m_uiStateID;
}

bool AAnimationState::HasMultipleEnds() const
{
    if (m_uiFlags & 8)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasEnd() const
{
    if (m_uiFlags & 4)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasLoop() const
{
    if (m_uiFlags & 2)
    {
        return true;
    }
    return false;
}

bool AAnimationState::HasStart() const
{
    if (m_uiFlags & 1)
    {
        return true;
    }
    return false;
}

bool AAnimationState::IsModifier() const
{
    if (m_uiFlags & 0x10)
    {
        return true;
    }
    return false;
}

bool AAnimationState::WillBlend(OBJECT_MOVEMENT_STATES movement, OBJECT_POSTURE_STATES posture, OBJECT_DAMAGE_STATES damage) const
{
    return true;
}

void AAnimationState::SetFlag(AAnimationState::FLAGS flag, bool enable)
{
    if (enable)
    {
        m_uiFlags |= 1 << flag;
    }
    else
    {
        m_uiFlags &= ~(1 << flag);
    }
}

unsigned int AAnimationState::GetFirstAnimationID() const
{
    if (!m_oAnimations.IsEmpty())
        return m_oAnimations.Head()->m_uiAnimationID;
    return 0;
}

unsigned int AAnimationState::GetLastAnimationID() const
{
    if (!m_oAnimations.IsEmpty())
        return m_oAnimations.Tail()->m_uiAnimationID;
    return 0;
}

bool AAnimationState::GetFlag(AAnimationState::FLAGS flag) const
{
    if (m_uiFlags & (1 << flag))
    {
        return true;
    }
    return false;
}

unsigned int AAnimationState::GetRandomBodyAnimation() const
{
    if (!m_unk18)
    {
        return 0;
    }
    int index = g_oTheApp.GetRootTask()->GetRandom().GetInt(m_unk18);
    int count = 0;
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != m_oAnimations.End(); ++it)
    {
        if (!(it->m_uiFlags & 1) && !(it->m_uiFlags & 4))
        {
            if (count == index)
            {
                return it->m_uiAnimationID;
            }
            count++;
        }
    }
    return 0;
}

unsigned int AAnimationState::GetRandomAnimationID(const Toshi::TCString& name) const
{
    if (m_oAnimations.Count() == 0)
    {
        return 0;
    }
    unsigned int animationIDs[10];
    int count = 0;
    int length = name.Length();
    for (Toshi::TNodeList<AAnimationStateEntry>::Iterator it = m_oAnimations.Begin(); it != Toshi::TNodeList<AAnimationStateEntry>::Iterator(m_oAnimations.End()); ++it)
    {
        if (it->m_oName.CompareNoCase(name, length) == 0)
        {
            animationIDs[count] = it->m_uiAnimationID;
            count++;
            if (count >= 10)
            {
                break;
            }
        }
    }
    if (count > 0)
    {
        Toshi::TRandom random;
        return animationIDs[random.GetInt(0, count)];
    }
    return 0;
}
