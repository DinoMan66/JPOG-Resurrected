// AFrontEndOptionsState: small functions.
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AFrontEndOptionsState::OnInsertion()
{
    AModalDialogState::OnInsertion();
    Toshi::TGUIInterface* guiInterface = g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_option.tml");
}
