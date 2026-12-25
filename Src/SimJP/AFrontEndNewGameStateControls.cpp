// AFrontEndNewGameState: construction, showing the state and the controls of the map.
#include "AFrontEndNewGameState.h"
#include "AApplication.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "ASimJPTerrainPreview.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "PGUIItemChangeEvent.h"
#include "PPropertyValue.h"
#include "TGUIScreen.h"
#include "TGUIValueChangeEvent.h"

extern AApplication g_oTheApp;

AFrontEndNewGameState::AFrontEndNewGameState(bool siteB)
    : AFrontEndDialogState("FrontEndNewGame"), m_unk50(0x3F0), m_unk54(0x3F0), m_bInitialized(false)
{
    m_bSiteB = siteB;
}

AFrontEndNewGameState::~AFrontEndNewGameState()
{
    if (m_pTerrainPreview)
    {
        delete m_pTerrainPreview;
    }
}

void AFrontEndNewGameState::OnRemoval()
{
    m_oGenerateListener.Disconnect();
    m_oStartListener.Disconnect();
    m_oTerrainListener.Disconnect();
    m_oTreeListener.Disconnect();
    m_oRiverListener.Disconnect();
    m_oMountainListener.Disconnect();
    SetDefaultGenerationValuesFromCurrent();
    AFrontEndDialogState::OnRemoval();
}

void AFrontEndNewGameState::OnActivate()
{
    m_pTerrainPreview->RenderSky(true);
    AFrontEndDialogState::OnActivate();
    m_oFocusListener.Connect(m_pDialog->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    g_oTheApp.GetRootTask()->GetARenderer()->SetBackgroundColour(0, 60, 80);
    if (!m_bSiteB)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0x1E9, 2, 1.0f);
    }
}

void AFrontEndNewGameState::OnDeactivate()
{
    m_oFocusListener.Disconnect();
    ASoundManager::GetInstance()->StopVoice();
    g_oTheApp.GetRootTask()->GetARenderer()->SetBackgroundColour(0, 0, 0);
    AFrontEndDialogState::OnDeactivate();
}

bool __stdcall AFrontEndNewGameState::OnRiverParamChange(AFrontEndNewGameState* state, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    int rivers = event->m_oValue.GetInteger();
    if (rivers != state->m_iRiverValue)
    {
        state->m_iRiverValue = rivers;
        if (rivers != -1)
        {
            state->m_ucRiverCount = rivers;
            state->m_ucRiverSize = rivers - 1;
            state->m_pTerrainPreview->SetRivers(rivers, rivers - 1);
        }
        state->GenerateTerrain();
    }
    return true;
}

bool __stdcall AFrontEndNewGameState::OnMountainParamChange(AFrontEndNewGameState* state, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    int mountains = event->m_oValue.GetInteger();
    if (mountains != state->m_iMountainValue)
    {
        state->m_iMountainValue = mountains;
        if (mountains != -1)
        {
            state->m_ucMountains = mountains;
            state->m_pTerrainPreview->SetMountains(mountains);
        }
        state->GenerateTerrain();
    }
    return true;
}

bool __stdcall AFrontEndNewGameState::OnTreeParamChange(AFrontEndNewGameState* state, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    state->RecalcTreesFromSliderVal(event->m_oValue.GetFloat());
    return true;
}

bool __stdcall AFrontEndNewGameState::OnDifficultyParamChange(AFrontEndNewGameState* state, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    if (static_cast<ListItem*>(event->m_pItem)->m_iValue == 0)
    {
        g_oTheApp.GetRootTask()->SetCheatMode(true);
    }
    else
    {
        g_oTheApp.GetRootTask()->SetCheatMode(false);
    }
    return true;
}

bool __stdcall AFrontEndNewGameState::OnTerrainParamChange(AFrontEndNewGameState* state, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event)
{
    int shape = event->m_oValue.GetInteger();
    if (shape != state->m_unk130)
    {
        state->m_unk130 = shape;
        switch (shape)
        {
        case 0:
            state->m_fIslandShape = 0.5f;
            state->m_pTerrainPreview->SetIslandShape(0.5f);
            break;
        case 1:
            state->m_fIslandShape = 1.0f;
            state->m_pTerrainPreview->SetIslandShape(1.0f);
            break;
        case 2:
            state->m_fIslandShape = 1.5f;
            state->m_pTerrainPreview->SetIslandShape(1.5f);
            break;
        case 3:
            state->m_fIslandShape = 2.5f;
            state->m_pTerrainPreview->SetIslandShape(2.5f);
            break;
        case 4:
            state->m_fIslandShape = 6.0f;
            state->m_pTerrainPreview->SetIslandShape(6.0f);
            break;
        }
        state->GenerateTerrain();
    }
    return true;
}
