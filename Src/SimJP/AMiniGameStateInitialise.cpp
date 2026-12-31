// AMiniGameState::Initialise: the targets, the bullets and the pictures of the cursors and the scope.
// This file calls the destructor of the pooled strings out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMiniGameState.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TPString.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

void AMiniGameState::Initialise()
{
    m_aProxUnits.SetCount(70);
    m_aProxUnits.SetCount(0);
    m_aTargetPool.SetCount(70);
    for (int i = 0; i < m_aTargetPool.Count(); i++)
    {
        m_oFreeTargets.InsertTail(&m_aTargetPool[i]);
    }
    m_iTargetFrame = 0;
    for (int weapon = 0; weapon < 6; weapon++)
    {
        m_aiBulletsPerMag[weapon] = 0;
        m_aiExtraBulletsLeft[weapon] = -1;
        m_aiBulletsLeftInMag[weapon] = 0;
        m_abBulletLoaded[weapon] = false;
    }
    m_aiBulletsPerMag[1] = 0;
    m_aiBulletsPerMag[2] = 7;
    Toshi::TGUIInterface* gui = g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int cursor = 0; cursor < 13; cursor++)
    {
        m_apAimCursors[cursor] = gui->FindTextureSection(pool->Get(sm_cazAimCursorTextureNames[cursor]));
    }
    for (int scope = 0; scope < 8; scope++)
    {
        m_apZoomScopes[scope] = gui->FindTextureSection(pool->Get(sm_cazZoomScopeTextureNames[scope]));
    }
    for (int arrow = 0; arrow < 4; arrow++)
    {
        m_apArrows[arrow] = gui->FindTextureSection(pool->Get(sm_cazArrowTextureNames[arrow]));
    }
    for (int overlay = 0; overlay < 12; overlay++)
    {
        m_apScopeOverlays[overlay] = gui->FindTextureSection(pool->Get(sm_caScopeOverlayTextureNames[overlay]));
    }
    m_pHighlightRectical = gui->FindTextureSection(pool->Get(sm_coHighlightRecticalTextureName));
    m_pBlankTexture = gui->FindTextureSection(pool->Get(sm_coBlankTexture));
    SetState(STATE_NONE);
    m_unk740 = 255.0f;
    m_unk73C = 8.0f;
    m_unk744 = 0.0f;
    m_unk739 = 255;
    m_unk73A = 0;
    m_unk73B = 0;
}
