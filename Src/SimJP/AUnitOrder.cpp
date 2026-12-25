// AUnitOrder: an order given to a unit.
// The original calls the string assignments and destructors of this file out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitOrder.h"
#include "AApplication.h"
#include "AFeatureInfo.h"
#include "ARootTask.h"
#include "AUnit.h"

extern AApplication g_oTheApp;

AUnitOrder::AUnitOrder(Type type, const Toshi::TPCString& name, const Toshi::TLString& label, Hack& hack)
    : m_eType(type), m_oName(name), m_oLabel(label), m_oHack(hack)
{
}

AUnitOrder::AUnitOrder(const AUnitOrder& other)
    : m_eType(other.m_eType), m_oName(other.m_oName), m_oLabel(other.m_oLabel), m_oHack(other.m_oHack)
{
}

AUnitOrder& AUnitOrder::operator=(const AUnitOrder& other)
{
    m_eType = other.m_eType;
    m_oName = other.m_oName;
    m_oLabel = other.m_oLabel;
    m_oHack = other.m_oHack;
    return *this;
}

bool AUnitOrder::is_allowed(AUnit* unit) const
{
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    if (m_oHack.m_pfnIsAllowed != 0 && features->IsFeatureAllowed(m_oName))
    {
        return (unit->*m_oHack.m_pfnIsAllowed)();
    }
    return false;
}

bool AUnitOrder::execute(AUnit* unit) const
{
    if (m_oHack.m_pfnExecute != 0)
    {
        return (unit->*m_oHack.m_pfnExecute)();
    }
    return false;
}
