// AFeatureInfo: which features of the park are allowed by the mission and available through research.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFeatureInfo.h"

typedef Toshi::TMap<Toshi::TPCString, unsigned int, Toshi::TComparator<Toshi::TPCString> > FeatureMap;

AFeatureInfo::AFeatureInfo()
    : m_oFeatureChangeEmitter(this), m_oFeatures(10)
{
}

AFeatureInfo::~AFeatureInfo()
{
}

void AFeatureInfo::ClearAll()
{
    FeatureChangeEvent event;
    for (FeatureMap::Iterator it = m_oFeatures.Begin(); it != m_oFeatures.End(); ++it)
    {
        event.m_uiFlags = 0;
        event.m_oName = it->m_oKey;
        m_oFeatureChangeEmitter.Throw(&event);
    }
    m_oFeatures.Clear();
}

void AFeatureInfo::SetFeatureAllowed(const Toshi::TPCString& feature, bool allowed)
{
    unsigned int flags;
    FeatureMap::Iterator it = m_oFeatures.FindKey(feature);
    if (!it.IsValid())
    {
        if (!allowed)
        {
            m_oFeatures.Insert(feature, 1);
        }
        flags = allowed ? 0 : 1;
    }
    else
    {
        if (!allowed)
        {
            it->m_oValue |= 1;
        }
        else
        {
            it->m_oValue &= ~1;
        }
        flags = it->m_oValue;
    }
    FeatureChangeEvent event;
    event.m_uiFlags = flags;
    event.m_oName = feature;
    m_oFeatureChangeEmitter.Throw(&event);
}

void AFeatureInfo::SetFeatureAvailable(const Toshi::TPCString& feature, bool available)
{
    unsigned int flags;
    FeatureMap::Iterator it = m_oFeatures.FindKey(feature);
    if (!it.IsValid())
    {
        if (!available)
        {
            m_oFeatures.Insert(feature, 2);
        }
        else
        {
            m_oFeatures.Insert(feature, 0);
        }
        flags = available ? 0 : 2;
    }
    else
    {
        if (available == true)
        {
            it->m_oValue &= ~2;
        }
        else
        {
            it->m_oValue |= 2;
        }
        flags = it->m_oValue;
    }
    FeatureChangeEvent event;
    event.m_uiFlags = flags;
    event.m_oName = feature;
    m_oFeatureChangeEmitter.Throw(&event);
}

bool AFeatureInfo::IsFeatureAllowed(const Toshi::TPCString& feature)
{
    bool allowed = true;
    FeatureMap::Iterator it = m_oFeatures.FindKey(feature);
    if (it.IsValid() && (it->m_oValue & 1))
    {
        allowed = false;
    }
    return allowed;
}

bool AFeatureInfo::IsFeatureAvailable(const Toshi::TPCString& feature)
{
    bool available = true;
    FeatureMap::Iterator it = m_oFeatures.FindKey(feature);
    if (it.IsValid() && (it->m_oValue & 3))
    {
        available = false;
    }
    return available;
}
