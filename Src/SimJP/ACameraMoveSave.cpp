// ACameraMove: saving the transitions.
#include "ACameraMove.h"
#include "ASaveData.h"
#include "TCString.h"

// Writes a transition with the name of its class, so that GetTransition can create it again. name: guess
static inline void PutTransition(ASaveData& data, ACameraMove::Transition* transition)
{
    if (!transition)
    {
        data.PutValue("IsNull", true);
    }
    else
    {
        data.PutValue("IsNull", false);
        data.PutValue("ClassName", Toshi::TCString(transition->GetClass().GetName()));
        data.f5127b0(transition);
    }
}

static inline ACameraMove::Transition* GetTransition(ASaveData& data)
{
    ACameraMove::Transition* transition = 0;
    bool isNull;
    data.GetValue("IsNull", isNull);
    if (!isNull)
    {
        Toshi::TCString className;
        data.GetValue("ClassName", className);
        transition = static_cast<ACameraMove::Transition*>(Toshi::TClass::Find(className.GetString(0), &ACameraMove::Transition::m_sClass)->CreateObject());
        data.f512720(transition);
    }
    return transition;
}

bool ACameraMove::ReverseTransition::Serialise(ASaveData& data)
{
    PutTransition(data, m_pChild);
    data.PutValue("Length", m_fLength);
    return true;
}

bool ACameraMove::ReverseTransition::Deserialise(ASaveData& data)
{
    m_pChild = GetTransition(data);
    data.GetValue("Length", m_fLength);
    return true;
}

bool ACameraMove::TimeScaleTransition::Serialise(ASaveData& data)
{
    PutTransition(data, m_pChild);
    data.PutValue("TimeScale", m_fTimeScale);
    return true;
}

bool ACameraMove::TimeScaleTransition::Deserialise(ASaveData& data)
{
    m_pChild = GetTransition(data);
    data.GetValue("TimeScale", m_fTimeScale);
    SetTimeScale(m_fTimeScale);
    return true;
}

bool ACameraMove::HermiteTransition::Serialise(ASaveData& data)
{
    data.PutValue("Refresh", m_bRefresh);
    data.f512c60(m_oKeys);
    return true;
}

bool ACameraMove::HermiteTransition::Deserialise(ASaveData& data)
{
    data.GetValue("Refresh", m_bRefresh);
    if (data.GetClassVersionMinor(m_sClass) < 2)
    {
        m_bRefresh = true;
    }
    data.f512980(m_oKeys);
    return true;
}

bool ACameraMove::BlendTransition::Serialise(ASaveData& data)
{
    PutTransition(data, m_pFrom);
    PutTransition(data, m_pTo);
    data.PutValue("Start", m_fStart);
    data.PutValue("Length", m_fLength);
    return true;
}

bool ACameraMove::BlendTransition::Deserialise(ASaveData& data)
{
    m_pFrom = GetTransition(data);
    m_pTo = GetTransition(data);
    data.GetValue("Start", m_fStart);
    data.GetValue("Length", m_fLength);
    return true;
}

bool ACameraMove::BlendInOutTransition::Serialise(ASaveData& data)
{
    PutTransition(data, m_pFirst);
    PutTransition(data, m_pSecond);
    PutTransition(data, m_pThird);
    data.PutValue("Length", m_fLength);
    return true;
}

bool ACameraMove::BlendInOutTransition::Deserialise(ASaveData& data)
{
    m_pFirst = GetTransition(data);
    m_pSecond = GetTransition(data);
    m_pThird = GetTransition(data);
    // the original writes the length here instead of reading it
    data.PutValue("Length", m_fLength);
    return true;
}
