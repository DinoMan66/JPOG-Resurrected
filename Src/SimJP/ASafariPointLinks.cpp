// ASafariPoint: the animations of the gate it is linked to.
#include "ASafariPoint.h"
#include "AActiveUnit.h"
#include "ASaveData.h"

ASafariPoint::ASafariPoint()
    : m_ucFlags(1)
{
    m_unk1C = 0;
    m_ucFlags |= 0x10;
}

ASafariPoint::ASafariPoint(Toshi::TVector2& position)
    : m_ucFlags(1)
{
    m_unk1C = 0;
    m_ucFlags |= 0x10;
    SetPos(position);
}

ASafariPoint::~ASafariPoint()
{
    RemoveFromTerrain();
}

void ASafariPoint::AddAnimationLink(AUnit* unit, Toshi::TCString name, float loop)
{
    ASafariAnimationLink* link = new ASafariAnimationLink;
    link->m_oUnit = unit->m_oProxy;
    link->m_sName = name;
    link->m_fLoop = loop;
    m_oAnimationLinks.InsertTail(link);
    m_ucFlags &= ~1;
    m_ucFlags |= 4;
}

void ASafariPoint::PlayLinkedAnimations()
{
    if (m_oAnimationLinks.IsEmpty())
    {
        return;
    }
    if ((m_ucFlags & 0x40) == 0x40)
    {
        RelinkGateAnimation();
        m_ucFlags &= ~0x40;
    }
    for (Toshi::TNodeList<ASafariAnimationLink>::Iterator it = m_oAnimationLinks.Begin(); it != Toshi::TNodeList<ASafariAnimationLink>::Iterator(m_oAnimationLinks.End()); ++it)
    {
        AUnit* unit = it->m_oUnit->m_pUnit;
        if (unit)
        {
            static_cast<AActiveUnit*>(unit)->GetAnimatableObject()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(0x1F), Toshi::TCString(it->m_sName.GetString(0)),
                                                         AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, it->m_fLoop,
                                                         AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY,
                                                         AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                                                         AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        }
    }
}

void ASafariPoint::SetDecalVisible(bool visible)
{
    if (visible || IsFlag(0x80) != true || m_unk1C == 0)
    {
        if (visible == true && !IsFlag(0x80))
        {
            m_ucFlags &= ~0x10;
            m_ucFlags |= 0x80;
        }
    }
}

bool ASafariPoint::Serialise(ASaveData& data)
{
    data.PutValue("Flags", m_ucFlags);
    data.PutValue("Pos", m_oPosition);
    data.PutValue("AnimCount", m_oAnimationLinks.Count());
    for (Toshi::TNodeList<ASafariAnimationLink>::Iterator it = m_oAnimationLinks.Begin(); it != Toshi::TNodeList<ASafariAnimationLink>::Iterator(m_oAnimationLinks.End()); ++it)
    {
        data.f61fa70(it.Get());
    }
    return true;
}

bool ASafariPoint::Deserialise(ASaveData& data)
{
    int count = 0;
    data.GetValue("Flags", m_ucFlags);
    data.GetValue("Pos", m_oPosition);
    data.GetValue("AnimCount", count);
    if (count >= 0)
    {
        m_ucFlags |= 0x40;
    }
    for (int i = 0; i < count; i++)
    {
        ASafariAnimationLink* link = new ASafariAnimationLink;
        data.f61f9c0(link);
        m_oAnimationLinks.InsertTail(link);
    }
    return true;
}
