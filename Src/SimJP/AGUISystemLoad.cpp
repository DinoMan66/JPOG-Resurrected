// AGUISystem: the files of the interface.
#include "AGUISystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "PGUIRenderer.h"
#include "TGUIInterface.h"
#include "TGUIMemory.h"
#include "TLString.h"
#include "TRenderInterface.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// The Japanese version has its own fonts
void AGUISystem::LoadMain()
{
    if (Toshi::TSystem::GetLocale()->GetCurrentLocaleInfo()->GetName()->Compare("Japanese", -1) == 0)
    {
        Toshi::TManagedPtr<Toshi::TRenderInterface> renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
        m_pInterface->LoadDefinitionFile("data/gui/japanese.gui");
        renderer->GetMaterialLibraryManager()->LoadMaterialLibrary("data/matlibs/gui_japanese.tml");
    }
    m_pTextureFactory->ResolveMaterials();
    m_pInterface->LoadDefinitionFile("data/gui/main.gui");
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(0);
    SetupGUIMenus();
    Toshi::TGUIMemory::ms_bAllocUsePile = false;
}
