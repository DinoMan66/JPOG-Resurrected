// ABuildPreviewPopup::Initialise: the labels and the widget that draws the model of the building.
// This file calls the destructors of the strings out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ABuildPreviewPopup.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AGUIRenderClasses.h"
#include "AGUISystem.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TLightingNode.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TPString.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

void ABuildPreviewPopup::Initialise()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AGUISystem::GetGUISystem()->GetGUIInterface();
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();

    // The preview is lit like the park
    m_pPreviewRenderer = new AGUIRenderModel(true, true);
    g_oTheApp.GetRootTask()->GetARenderer()->AddRenderObject(m_pPreviewRenderer, 0);
    Toshi::TLightingNode* scene = gameController->GetSceneGraphGroup(0);
    m_pPreviewRenderer->GetLight(0)->SetAmbientColour(scene->GetAmbientColour());
    m_pPreviewRenderer->GetLight(0)->SetLightDirectionMatrix(scene->GetLightDirectionMatrix());
    m_pPreviewRenderer->GetLight(0)->SetLightColourMatrix(scene->GetLightColourMatrix());

    m_pPreview = m_pDialog->FindNamedChild(pool->Get("Preview"));
    m_pHelpLabel = m_pDialog->FindNamedChild(pool->Get("Help"));
    m_pCostLabel = m_pDialog->FindNamedChild(pool->Get("Cost"));
    m_pCountLabel = m_pDialog->FindNamedChild(pool->Get("Count"));
    m_pCostLabel->SetParameter(0, locale->GetVolatile(L""));
    m_pCountLabel->SetParameter(0, locale->GetVolatile(L""));
    m_pPreview->AddWidget(m_pPreviewRenderer, false);
    m_pDialog->SetEnabled(false);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
}
