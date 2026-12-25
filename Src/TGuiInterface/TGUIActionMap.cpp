// TGUIActionMap: the doodad-to-action table of a GUI interface. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIActionMap.h"
#include "TSystem.h"

namespace Toshi {

TGUIActionMap::TGUIActionMap()
    : m_oMappings(10)
{
}

// The number of the action's bit, taken from the exponent of the value as a float. name: guess (inlined in Create)
static inline int GetActionIndex(int action)
{
    float value = static_cast<float>(action);
    return (reinterpret_cast<int&>(value) >> 23) - 127;
}

// The labels of the actions in the current language
void TGUIActionMap::Create()
{
    TLocale* locale = TSystem::GetLocale();
    m_aLabels[GetActionIndex(0x1)] = locale->Get("TGUIActionMap_Select");
    m_aLabels[GetActionIndex(0x2)] = locale->Get("TGUIActionMap_Back");
    m_aLabels[GetActionIndex(0x4)] = locale->Get("TGUIActionMap_Forward");
    m_aLabels[GetActionIndex(0x20)] = locale->Get("TGUIActionMap_Previous");
    m_aLabels[GetActionIndex(0x40)] = locale->Get("TGUIActionMap_Next");
    m_aLabels[GetActionIndex(0x80)] = locale->Get("TGUIActionMap_SetOn");
    m_aLabels[GetActionIndex(0x100)] = locale->Get("TGUIActionMap_SetOff");
    m_aLabels[GetActionIndex(0x200)] = locale->Get("TGUIActionMap_NavigateNorth");
    m_aLabels[GetActionIndex(0x400)] = locale->Get("TGUIActionMap_NavigateEast");
    m_aLabels[GetActionIndex(0x800)] = locale->Get("TGUIActionMap_NavigateSouth");
    m_aLabels[GetActionIndex(0x1000)] = locale->Get("TGUIActionMap_NavigateWest");
    m_aLabels[GetActionIndex(0x2000)] = locale->Get("TGUIActionMap_Pointer");
    m_aLabels[GetActionIndex(0x4000)] = TLString();
    m_aLabels[GetActionIndex(0x8000)] = TLString();
    m_aLabels[GetActionIndex(0x10000)] = locale->Get("TGUIActionMap_Toggle");
    m_aLabels[GetActionIndex(0x8000000)] = locale->Get("TGUIActionMap_Context1");
    m_aLabels[GetActionIndex(0x10000000)] = locale->Get("TGUIActionMap_Context2");
    m_aLabels[GetActionIndex(0x20000000)] = locale->Get("TGUIActionMap_Context3");
    m_aLabels[GetActionIndex(0x40000000)] = locale->Get("TGUIActionMap_Context4");
}

void TGUIActionMap::AddActionMapping(int doodad, unsigned int action)
{
    TMap<int, unsigned int, TComparator<int> >::Iterator it = m_oMappings.FindKey(doodad);
    if (it != m_oMappings.End()) {
        (*it).m_oValue |= action;
    } else {
        m_oMappings.Insert(doodad, action);
    }
}

// The action bits mapped to the doodad, or none
unsigned int TGUIActionMap::TranslateDoodadToAction(int doodad)
{
    TMap<int, unsigned int, TComparator<int> >::Iterator it = m_oMappings.FindKey(doodad);
    if (it != m_oMappings.End()) {
        return (*it).m_oValue;
    }
    return 0;
}

TLString TGUIActionMap::GetActionLabel(unsigned int action)
{
    if (action > 0) {
        return m_aLabels[GetActionIndex(action)];
    }
    return TLString();
}

TGUIActionMap::~TGUIActionMap()
{
}

void __stdcall TGUIActionMap::DeinitialiseStatic()
{
}

void __stdcall TGUIActionMap::InitialiseStatic()
{
}

TObject* __stdcall TGUIActionMap::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIActionMap;
}

TObject* __stdcall TGUIActionMap::CreateObject()
{
    return new TGUIActionMap;
}

TClass& TGUIActionMap::GetClass() const
{
    return m_sClass;
}

TClass TGUIActionMap::m_sClass("TGUIActionMap", &TObject::m_sClass, TGUIActionMap::CreateObject,
                               TGUIActionMap::CreateObjectInPlace, TGUIActionMap::InitialiseStatic,
                               TGUIActionMap::DeinitialiseStatic, 0x10000);

} // namespace Toshi
