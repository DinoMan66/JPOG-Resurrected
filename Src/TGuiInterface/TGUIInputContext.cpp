// Z:\Toshi\Source\TGUI - TGUIInputContext. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TGUIInputContext.h"
#include "TNewDelete.h"

namespace Toshi {

TGUIInputContext::TGUIInputContext() : m_oInputMap(10)
{
}

TGUIInputContext::~TGUIInputContext()
{
}

void TGUIInputContext::SetScreen(TGUIScreen* screen)
{
    m_pScreen = screen;
}

TClass TGUIInputContext::m_sClass("TGUIInputContext", &TObject::m_sClass, TGUIInputContext::CreateObject, TGUIInputContext::CreateObjectInPlace,
                                  TGUIInputContext::InitialiseStatic, TGUIInputContext::DeinitialiseStatic, 0x10000);

void __stdcall TGUIInputContext::DeinitialiseStatic()
{
}

void __stdcall TGUIInputContext::InitialiseStatic()
{
}

TObject* __stdcall TGUIInputContext::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIInputContext::CreateObject()
{
    return 0;
}

TClass& TGUIInputContext::GetClass() const
{
    return m_sClass;
}

// Does nothing here; the game's own input context reacts to the actions
void TGUIInputContext::FireWidgetAction(TGUIWidget* widget, TGUIWidgetAction* action)
{
}

} // namespace Toshi
