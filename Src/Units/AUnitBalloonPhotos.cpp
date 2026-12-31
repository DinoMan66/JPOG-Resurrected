// AUnitBalloon: the order to take photos starts the game of the balloon. InitialiseStatic calls StaticGetOrders out of line
// (TU-split rule).
#include "UnitsClasses.h"

bool AUnitBalloon::ExecuteOrder_TakePhotos()
{
    AMiniGameState* state = AParkManager::GetMiniGameController()->CreateMiniGame(this, AMiniGameController::MINIGAME_BALLOON, -1, false);
    g_oTheApp.GetRootTask()->GetRootStateController()->ReturnToState(ADefaultState::m_sClass);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(state);
    return true;
}

void __stdcall AUnitBalloon::InitialiseStatic()
{
    StaticGetOrders();
}
