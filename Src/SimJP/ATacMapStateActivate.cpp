// ATacMapState: opening and closing the map.
#include "ATacMapState.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGameDialog.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "PGUIRenderer.h"
#include "TGUIActionEvent.h"
#include "TGUITextureSection.h"
#include "TMath.h"
#include "TSystem.h"
#include "TTextureResource.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ATacMapState::~ATacMapState()
{
}

void ATacMapState::OnRemoval()
{
    if (static_cast<unsigned short>(m_sTexture) != 0xFFFF)
    {
        g_oTheApp.GetRootTask()->GetGUISystem()->GetTextureFactory()->DestroyTexture(m_sTexture);
        m_sTexture = -1;
    }
    delete m_pTextureSection;
    m_pTextureSection = 0;
    delete[] m_pusStaticPixels;
    m_pusStaticPixels = 0;
    if (m_pDynamicTexture)
    {
        m_pDynamicTexture->DestroyResource();
        m_pDynamicTexture = 0;
    }
    m_oWeatherListener.Disconnect();
    m_oPaintBorderListener.Disconnect();
    AModalDialogState::OnRemoval();
}

void ATacMapState::OnActivate()
{
    AModalDialogState::OnActivate();
    UpdateContextButtons();
    FindDamagedStructures();
    m_oPaintRecticleListener.Connect(g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaintRecticle, 0);
    m_unk168 = false;
    m_unk17C = Toshi::TMath::MAXINT;
    m_unk180 = Toshi::TMath::MAXINT;
}

void ATacMapState::OnDeactivate()
{
    AModalDialogState::OnDeactivate();
    if (m_bGotoEnabled)
    {
        ACameraManager::GetCameraManager()->SetCameraType("AWorldCamera");
        ACameraManager::GetCameraManager()->GetActiveCamera()->StopAllInterpolations();
    }
    m_oPaintRecticleListener.Disconnect();
    if (m_pWeatherDialog->GetGUIDialog()->GetParentWidget() && m_pWeatherDialog->GetGUIDialog()->IsVisible())
    {
        AGUISystem::GetGUISystem()->DeactivateDialog(m_pWeatherDialog);
    }
}

bool __stdcall ATacMapState::OnWeatherAction(ATacMapState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    if (state->m_pWeatherDialog->GetGUIDialog()->GetParentWidget() && state->m_pWeatherDialog->GetGUIDialog()->IsVisible())
    {
        AGUISystem::GetGUISystem()->DeactivateDialog(state->m_pWeatherDialog);
    }
    else
    {
        AGUISystem::GetGUISystem()->ActivateDialog(state->m_pWeatherDialog, static_cast<AGUISystem::DialogLocation>(4));
        int x;
        int y;
        state->m_pWeatherButton->TransformWidgetToDevice(state->m_pWeatherButton->GetWidth(), state->m_pWeatherButton->GetHeight() + 2, x, y);
        x -= state->m_pWeatherDialog->GetGUIDialog()->GetWidth();
        state->m_pWeatherDialog->GetGUIDialog()->SetPosition(x, y);
    }
    return true;
}

void ATacMapState::InitStaticTexture()
{
    AddTerrain();
    if (m_unk4F || m_unk52 || m_unk4D)
    {
        AddStructures();
    }
    if (m_bShowMusterTriggers)
    {
        AddMusterTriggers();
    }
}

void ATacMapState::UpdateContextButtons()
{
    g_oTheApp.GetRootTask()->GetGUISystem();
    AGUIGameHUD& hud = m_oHUDState;
    hud.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(m_bGotoEnabled ? 0x88 : 0), static_cast<AGUICommands::eSimJPCommandEnum>(0x63));
}

void ATacMapState::AddDamageFlash(unsigned short* pixels)
{
    if (!m_bDamageFlash)
    {
        return;
    }
    int lastRow = m_iMapWidth - 1;
    for (Toshi::TNodeList<ADamagedArea>::Iterator it = m_oDamagedAreas.Begin(); it != Toshi::TNodeList<ADamagedArea>::Iterator(m_oDamagedAreas.End()); ++it)
    {
        for (int y = it->m_iMinY; y < it->m_iMaxY; y++)
        {
            int row = (lastRow - y) * m_iMapWidth;
            for (int x = it->m_iMinX; x < it->m_iMaxX; x++)
            {
                pixels[row + x] = m_usDamageColour;
            }
        }
    }
}

void ATacMapState::UnLockTexture()
{
    m_pDynamicTexture->Unlock();
}

unsigned short* ATacMapState::LockTexture()
{
    Toshi::TTextureResource::LOCKSTATE lockState;
    m_pDynamicTexture->Lock(lockState);
    return static_cast<unsigned short*>(lockState.m_pBits);
}

void ATacMapState::CopyStaticTextureIntoDynamic(unsigned short* pixels)
{
    Toshi::TSystem::MemCopy(pixels, m_pusStaticPixels, m_iMapWidth * m_iMapHeight * sizeof(unsigned short));
}
