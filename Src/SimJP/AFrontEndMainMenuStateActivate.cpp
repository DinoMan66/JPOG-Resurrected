// AFrontEndMainMenuState: the main menu, its buttons and the movie behind them.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "AMoviePlayer.h"
#include "PGUIDialog.h"
#include "TGUIRolloverEvent.h"
#include "TGUIStyle.h"

extern AApplication g_oTheApp;

AFrontEndMainMenuState::AFrontEndMainMenuState()
    : AFrontEndDialogState("FrontEndMainMenu"), m_fDemoDelay(120.0f), m_fIdleTime(0.0f)
{
    SetAllowExit(false);
    m_pItemSelected = m_pDialog->FindNamedChild("ItemSelected");
    m_pItemSelected->SetParameter(0, Toshi::TLString());
}

AFrontEndMainMenuState::~AFrontEndMainMenuState()
{
}

void AFrontEndMainMenuState::OnRemoval()
{
    m_oNewGameListener.Disconnect();
    m_oExercisesListener.Disconnect();
    m_oMissionsListener.Disconnect();
    m_oLoadGameListener.Disconnect();
    m_oOptionsListener.Disconnect();
    m_oSiteBListener.Disconnect();
    m_oDinopediaListener.Disconnect();
    m_oQuitListener.Disconnect();
    m_bMovieInitialized = true;
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->ShutdownMoviePlayer();
    }
    AFrontEndDialogState::OnRemoval();
}

void AFrontEndMainMenuState::OnDeactivate()
{
    ASoundManager::UnPause(false);
    g_oTheApp.GetRootTask();
    m_oRolloverListener.Disconnect();
    m_oFocusChangeListener.Disconnect();
    AGUISystem::GetGUISystem()->GetScreen()->RemoveWidget(m_pVersionDialog);
    AFrontEndDialogState::OnDeactivate();
}

bool __stdcall AFrontEndMainMenuState::OnRollover(AFrontEndMainMenuState* state, Toshi::TGUIScreen* screen, Toshi::TGUIRolloverEvent* event)
{
    Toshi::TGUIWidget* widget = event->m_pWidget;
    if (widget->IsA(PGUIPushButton::m_sClass) && widget->GetStyle() && widget->GetStyle()->GetParameterCount() == 2
        && widget->GetStyle()->GetParameterInfo(0)->m_pType == PPropertyValue::TYPE_TLSTRING && widget->IsDescendantOf(state->m_pDialog))
    {
        widget->RequestFocus();
    }
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnFocusChange(AFrontEndMainMenuState* state, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    Toshi::TGUIWidget* widget = event->m_pWidget;
    if (widget->IsA(PGUIPushButton::m_sClass) && widget->GetStyle() && widget->GetStyle()->GetParameterCount() == 2
        && widget->GetStyle()->GetParameterInfo(0)->m_pType == PPropertyValue::TYPE_TLSTRING && widget->IsDescendantOf(state->m_pDialog))
    {
        state->m_pItemSelected->SetParameter(0, widget->GetParameter(0));
        state->m_pDialog->Layout(-1, -1);
        state->m_pDialog->Pack();
    }
    else
    {
        state->m_pItemSelected->SetParameter(0, Toshi::TLString());
    }
    return true;
}
