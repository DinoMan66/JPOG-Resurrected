// AMenuState: construction and destruction.
#include "AMenuState.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"

AMenuState::AMenuState(AGUISystem::Menu menu)
    : m_bMenuActive(false), m_pCurrentItem(0)
{
    AGUISystem* guiSystem = g_oApplication.GetRootTask()->GetGUISystem();
    m_pMenu = guiSystem->GetMenu();
    m_pMenuItem = guiSystem->FindMenu(menu);
}

AMenuState::AMenuState(AGUIMenu* menu, AGUIMenuItem* item)
    : m_pMenu(menu), m_pMenuItem(item), m_bMenuActive(false), m_pCurrentItem(0)
{
}

AMenuState::AMenuState(const Toshi::TPCString& command)
    : m_bMenuActive(false), m_pCurrentItem(0)
{
    m_pMenu = g_oApplication.GetRootTask()->GetGUISystem()->GetMenu();
    m_pMenuItem = m_pMenu->GetRootItem()->FindChildItem(command, true);
}

AMenuState::~AMenuState()
{
}
