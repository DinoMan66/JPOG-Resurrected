// AGUISystem: the game's user interface - menus, dialogs, HUD and hints.
#include "AGUISystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGUISystem)

Toshi::TManagedPtr<Toshi::TGUIInterface> AGUISystem::GetTGUIInterface() const
{
    return m_pInterface;
}

PGUITRFontFactory* AGUISystem::GetFontFactory() const
{
    return m_pFontFactory;
}

PGUITRTextureFactory* AGUISystem::GetTextureFactory() const
{
    return m_pTextureFactory;
}

AGUIInputContext* AGUISystem::GetInputContext() const
{
    return m_pInputContext;
}

PGUITRDisplayContext* AGUISystem::GetDisplayContext() const
{
    return m_pDisplayContext;
}

Toshi::TGUIWidget* AGUISystem::GetContextMenu()
{
    return m_pContextMenu;
}

PGUIMenuTreeItemStyle* AGUISystem::GetListMenuStyle()
{
    return m_pListMenuStyle;
}

PGUIMenuTreeItemStyle* AGUISystem::GetDiscMenuStyleNoIcon()
{
    return m_pDiscMenuStyleNoIcon;
}

PGUIMenuTreeItemStyle* AGUISystem::GetDiscMenuStyle()
{
    return m_pDiscMenuStyle;
}

Toshi::TGUIScreen* AGUISystem::GetScreen() const
{
    return m_pScreen;
}

void AGUISystem::SetDialogMarginBottom(int margin)
{
    DIALOG_MARGIN_BOTTOM = margin;
}

void AGUISystem::SetDialogMarginTop(int margin)
{
    DIALOG_MARGIN_TOP = margin;
}

void AGUISystem::SetDialogMarginRight(int margin)
{
    DIALOG_MARGIN_RIGHT = margin;
}

void AGUISystem::SetDialogMarginLeft(int margin)
{
    DIALOG_MARGIN_LEFT = margin;
}

Toshi::TScene* AGUISystem::GetScene(int index)
{
    return m_apScenes[index];
}

Toshi::TSpriteShader* AGUISystem::GetShader()
{
    return m_pShader;
}

ADialogFieldManager* AGUISystem::GetDialogFieldManager() const
{
    return m_pDialogFieldManager;
}

void AGUISystem::OnDeactivate()
{
}

bool AGUISystem::IsHUDVisible() const
{
    if (m_bHUDVisible && (m_iHUDState == 1 || m_iHUDState == 0))
    {
        return true;
    }
    return false;
}

void AGUISystem::RefreshHints()
{
    m_pMenu->f675610();
}

AGUISystem* __stdcall AGUISystem::GetGUISystem()
{
    return g_oApplication.GetRootTask()->GetGUISystem();
}

AGUIMenuItem* AGUISystem::FindMenu(Menu menu)
{
    return m_pMenu->FindItemByCommand(m_aMenuCommands[menu], false);
}

AGUIMenuItem* AGUISystem::GetMenu(Menu menu)
{
    return m_pMenu->FindItemByCommand(m_aMenuCommands[menu], false);
}

AGUIMenu* AGUISystem::GetMenu()
{
    return m_pMenu;
}

void AGUISystem::LockHintMessage(const Toshi::TLString& message)
{
    m_bHintLocked = true;
    f67e3b0(message);
}

void AGUISystem::UpdateContextButtonLabels()
{
    m_pInputContext->UpdateButtonLabels();
}

Toshi::TGUIWidget* AGUISystem::GetHUDDialog(AGUIGameHUD::HUDComponents component)
{
    switch (component)
    {
    case 8:
        return m_pHUDDialog;
    case 0x80:
        return m_pRadarDialog;
    }
    return 0;
}

Toshi::TManagedPtr<Toshi::TGUIInterface> AGUISystem::GetGUIInterface() const
{
    return m_pInterface;
}

bool __stdcall AGUISystem::OnFocusChange(AGUISystem* system, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    return true;
}
