// ATacMapState: opening and closing the map.
// SimJP.exe calls the PGUIRenderer functions through the import table
#define PGUIRENDERER_API __declspec(dllimport)
#include "ATacMapState.h"
#include "TTextureFactory.h"
#include "ASafariNetworkManager.h"
#include "ADialogClasses.h"
#include "ATacMapDialog.h"
#include "TManagedPtr.h"
#include "TTerrainInterface.h"
#include "TGUIInterface.h"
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

// The colours of the kinds of block on the map; names: guess, from the members they fill.
extern Toshi::TVector3 g_8c583c;
extern Toshi::TVector3 g_8c5848;
extern Toshi::TVector3 g_8c5854;
extern Toshi::TVector3 g_8c5860;
extern Toshi::TVector3 g_8c586c;
extern Toshi::TVector3 g_8c5878;
extern Toshi::TVector3 g_8c5884;
extern Toshi::TVector3 g_8c5890;
extern Toshi::TVector3 g_8c589c;
extern Toshi::TVector3 g_8c58a8;
extern Toshi::TVector3 g_8c58b4;

ATacMapState::ATacMapState()
    : AModalDialogState(&ATacMapDialog::m_sClass),
      m_pWeatherDialog(0),
      m_unk128(true),
      m_unk15C(0.2f),
      m_unk168(false),
      m_fYouAreHereFadeTime(2.5f),
      m_bGotoEnabled(true),
      m_pTextureSection(0),
      m_sTexture(-1),
      m_unk1D4(false),
      m_vUnk1E0(Toshi::TVector3::VEC_ZERO)
{
    m_unk4C = m_unk4D = m_unk4E = m_unk4F = m_unk50 = m_unk51 = m_unk52 = true;
    m_unk53 = true;
    m_bShowMusterTriggers = true;
    m_unk55 = true;
    m_unk194 = 0;
    m_unk198 = 0;
    m_unk1A0 = 0;
    m_unk188 = 0;
    m_unk160 = 0.0f;
    m_unk164 = 0.0f;
    m_bDamageFlash = false;
    m_unk1B8 = 0.5f;
    m_unk1BC = 0.5f;

    // One map pixel for every 4 by 4 terrain units.
    m_uiPixelShift = 2;
    m_uiPixelsX = AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX() >> 2;
    m_uiPixelsZ = AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeZ() >> 2;

    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    {
        Toshi::TManagedPtr<Toshi::TGUIInterface> gui = AGUISystem::GetGUISystem()->GetGUIInterface();
        m_pFont = gui->FindFont(pool->Get("Jungle14"));
    }

    // The texture is the next power of two in each direction.
    unsigned char shift = 0;
    int width = 0;
    while (width < static_cast<int>(m_uiPixelsX))
    {
        width = 1 << shift;
        shift++;
    }
    m_iMapWidth = width;
    shift = 0;
    int height = 0;
    while (height < static_cast<int>(m_uiPixelsZ))
    {
        height = 1 << shift;
        shift++;
    }
    m_iMapHeight = height;
    m_unk158 = 0x10;

    m_usBuildingColour = Get16BitColour(g_8c583c, 1.0f);
    m_usUnk12C = Get16BitColour(g_8c5848, 1.0f);
    m_usUnk12E = Get16BitColour(g_8c5854, 1.0f);
    m_usUnk130 = Get16BitColour(g_8c5860, 1.0f);
    m_usFenceColour = Get16BitColour(g_8c586c, 1.0f);
    m_usUnk136 = Get16BitColour(g_8c5878, 1.0f);
    m_usUnk13A = Get16BitColour(g_8c5884, 1.0f);
    m_usRoadColour = Get16BitColour(g_8c5890, 1.0f);
    m_usUnk138 = Get16BitColour(g_8c58a8, 1.0f);
    m_usUnk13C = Get16BitColour(g_8c58b4, 1.0f);
    m_usUnk140 = Get16BitColour(g_8c589c, 1.0f);
    m_usSafariPointColour = Get16BitColour(Toshi::TVector3(0.73f, 0.513f, 0.35f), 1.0f);
    m_usDamageColour = 0xFC00;
    m_unkA0 = 120.0f;
    m_pusStaticPixels = 0;
    m_pDynamicTexture = 0;
    m_oBeginSceneListener.Connect(g_oTheApp.GetRootTask()->GetRenderInterface()->GetBeginSceneEmitter(), this, BeginSceneCallback, 0);
}

ATacMapState::~ATacMapState()
{
}

// Connects the map to the screen and the weather button, makes the map texture the first time, and draws the park into it.
void ATacMapState::OnInsertion()
{
    AModalDialogState::OnInsertion();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oPaintBorderListener.Connect(g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaintBorder, 0);
    m_pTacMap = m_pDialog->GetGUIDialog()->FindNamedChild("TacMap");
    if (m_pusStaticPixels == 0)
    {
        Toshi::TTextureFactory* factory =
            static_cast<Toshi::TTextureFactory*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(18)));
        m_pusStaticPixels = new unsigned short[m_iMapWidth * m_iMapHeight];
        m_pDynamicTexture = factory->CreateEx(m_pusStaticPixels, m_iMapWidth * m_iMapHeight * sizeof(unsigned short), m_iMapWidth, m_iMapHeight, 0,
                                              static_cast<Toshi::TTEXTURERESOURCEFORMAT>(3), 2);
    }
    m_pWeatherButton = m_pDialog->GetGUIDialog()->FindNamedChild("WeatherForecast");
    m_pWeatherDialog = AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWeatherForecastPopup::m_sClass);
    m_oWeatherListener.Connect(&static_cast<PGUIButton*>(m_pWeatherButton)->m_oActionEmitter, this, OnWeatherAction, 0);

    m_sTexture = guiSystem->GetTextureFactory()->GetTextureID(m_pDynamicTexture);
    m_pTextureSection = new Toshi::TGUITextureSection(m_sTexture, pool->Get("ATacMapState_TacMap"), 0, 0, m_iMapWidth, m_iMapHeight, 0, false, false, false);
    m_pTacMap->SetParameter(0, m_pTextureSection);
    m_pDialog->GetGUIDialog()->Layout(-1, -1);
    m_pDialog->GetGUIDialog()->Pack();

    Toshi::TGUIInterface* gui = guiSystem->GetGUIInterface();
    m_unk194 = gui->FindTextureSection(pool->Get("IslandMapCursor"));
    m_unk19C = gui->FindTextureSection(pool->Get("IslandMapCursorDir"));
    m_unk198 = gui->FindTextureSection(pool->Get("WeatherTornado"));
    m_unk1A0 = gui->FindTextureSection(pool->Get("radar_circle_small"));

    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(8));
    InitCameraInfo();
    InitStaticTexture();
    CopyStaticTextureIntoDynamic(LockTexture());
    UnLockTexture();
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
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
    int pixelCount = m_iMapWidth * m_iMapHeight;
    Toshi::TSystem::MemCopy(pixels, m_pusStaticPixels, pixelCount * sizeof(unsigned short));
}
