// AGameState: a state of the running game.
#include "AGameState.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameState)

AGameController* AGameState::ms_pGameController;

void AGameState::OnActivate()
{
    ARootState::OnActivate();
}

bool AGameState::ParentAllowed(ARootState& parent)
{
    return !parent.IsA(AFrontEndState::m_sClass);
}

AGameState::AGameState()
{
}

AGameState::~AGameState()
{
}

void AGameState::OnInsertion()
{
    ARootState::OnInsertion();
    AGUISystem::GetGUISystem();
    if (sm_iGCRefCount == 0)
    {
        g_oTheApp.GetRootTask()->LoadGameController();
        sm_iGCRefCount = 1;
    }
    else
    {
        sm_iGCRefCount++;
    }
    if (AGameController::IsInitialisePark())
    {
        GetHUDState().SetStatusMessage(Toshi::TLString());
        GetHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5924B));
    }
}

int AGameState::sm_iGCRefCount;

bool AGameState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (ARootState::ProcessInput(event, map) == true)
    {
        return true;
    }
    if (IsInput(event->GetDoodad(), (AGUICommands::eSimJPCommandEnum)0x27))
    {
        return ProcessMoreInfo(event->GetEventType());
    }
    return false;
}

void AGameState::OnRemoval()
{
    sm_iGCRefCount--;
    if (sm_iGCRefCount == 0)
    {
        g_oApplication.GetRootTask()->UnloadGameController();
    }
    ARootState::OnRemoval();
}
