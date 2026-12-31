// Z:\Toshi\Source\TGUI - TGUIWidgetInfo. The original file name is not in the binary's strings.
// The state variable functions and the property lookups are still to do.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpecSimple.h"
#include "TSystem.h"

namespace Toshi {

TGUIWidgetInfo::TGUIWidgetInfo()
    : m_pClass(0), m_oStateVars(10)
{
    m_pProperties = 0;
    m_uiInputActions = 0;
    m_bConcrete = false;
}

TGUIWidgetInfo::~TGUIWidgetInfo()
{
    if (IsLinked() == true) {
        GetList()->Remove(this);
    }
}

// The widget class is looked up by the widget's name
void TGUIWidgetInfo::SetWidgetName(const TPCString& name)
{
    m_oWidgetName = name;
    m_pClass = TClass::Find(m_oWidgetName->GetString(0), 0);
}

// Index of the component name in this widget's component list, or -1
int TGUIWidgetInfo::GetComponentIndex(const TPCString& name) const
{
    for (int i = 0; i < GetComponentCount(); i++) {
        if (GetComponentName(i) == name) {
            return i;
        }
    }
    return -1;
}

const TGUIStateVarInfo* TGUIWidgetInfo::GetStateVarInfo(const TPCString& name) const
{
    for (int i = 0; i < GetStateVarCount(); i++) {
        if (name == m_oStateVars[i].m_oName) {
            return &m_oStateVars[i];
        }
    }
    return 0;
}

unsigned int TGUIWidgetInfo::GetStateVarMask(const TPCString& name) const
{
    for (int i = 0; i < GetStateVarCount(); i++) {
        if (name == m_oStateVars[i].m_oName) {
            return m_oStateVars[i].m_uiStateBits;
        }
    }
    return 0;
}

void TGUIWidgetInfo::SetConcrete(bool concrete)
{
    m_bConcrete = concrete;
}

void TGUIWidgetInfo::SetProperties(TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* properties)
{
    m_pProperties = properties;
}

void TGUIWidgetInfo::SetWidgetLabel(const TPCString& label)
{
    m_oWidgetLabel = label;
}

TPCString TGUIWidgetInfo::GetStateExpression(TGUIStateRule rule) const
{
    return GetStateExpression(rule.m_uiMask, rule.m_uiValue);
}

const TGUIPropertySpec* TGUIWidgetInfo::GetPropertyInfo(const TPCString& name) const
{
    TGUIPropertySpecSimple key(name);
    TArray<TGUIPropertySpec*>::Iterator it = m_pProperties->Find(&key);
    if (it != m_pProperties->End()) {
        return *it;
    }
    return 0;
}

// The state variables that the mask selects, as text
TPCString TGUIWidgetInfo::GetStateExpression(unsigned int mask, unsigned int value) const
{
    if (mask == 0) {
        return TSystem::GetCStringPool()->Get("default");
    }
    TCString expression;
    bool more = false;
    for (int i = 0; i < m_oStateVars.Count(); i++) {
        unsigned int stateBits = m_oStateVars[i].m_uiStateBits;
        if (mask & stateBits) {
            if (more == true) {
                expression += " and ";
            }
            if (!(value & stateBits)) {
                expression += "not ";
            }
            expression += m_oStateVars[i].m_oName->GetString(0);
            more = true;
        }
    }
    return TSystem::GetCStringPool()->Get(expression);
}

void TGUIWidgetInfo::AddStateVars(const TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator>& stateVars)
{
    typedef TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator> StateVarSet;
    for (TArray<TGUIStateVarInfo>::Iterator it(const_cast<StateVarSet&>(stateVars)); it.IsValid(); ++it) {
        m_oStateVars.Add(*it);
    }
}

} // namespace Toshi
