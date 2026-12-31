// ADissolveState: the state that fades the screen between two others.
#include "ADissolveState.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "TGUIScreen.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(ADissolveState)

bool ADissolveState::ParentAllowed(ARootState& parent)
{
    return true;
}


void ADissolveState::ProcessControllerLoss(Toshi::TInputDevice* device)
{
    m_bControllerLost = true;
}

bool ADissolveState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    return true;
}

void ADissolveState::OnRemoval()
{
    ADissolveEvent event;
    event.m_iType = 2;
    m_oDissolveEventEmitter.Throw(event);
    m_oFeatureLock.f53a960();
    ARootState::OnRemoval();
}

bool __stdcall ADissolveState::OnGUIPaintHandler(ADissolveState* state, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event)
{
    return state->OnGUIPaint(screen, event);
}

void ADissolveState::OnInsertion()
{
    m_oPaintListener.Connect(g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaintHandler, 0);
    ADissolveEvent event;
    event.m_iType = 0;
    m_oDissolveEventEmitter.Throw(event);
    ARootState::OnInsertion();
    m_oFeatureLock.f53aae0();
}

ADissolveState::ADissolveState(ARootState* nextState, float fadeOutTime, float holdTime, float fadeInTime)
    : m_pNextState(nextState),
      m_fFadeOutTime(fadeOutTime),
      m_fHoldTime(holdTime),
      m_fFadeInTime(fadeInTime),
      m_fUnk58(0.0f),
      m_unk5C(false),
      m_bControllerLost(false),
      m_oDissolveEventEmitter(this)
{
}
