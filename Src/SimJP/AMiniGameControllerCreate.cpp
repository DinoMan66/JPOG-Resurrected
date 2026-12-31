// AMiniGameController: starts a mini game.
#include "AMission.h"
#include "AMiniRgrAttackState.h"
#include "AMiniSafariState.h"
#include "ARegisteredClasses.h"
#include "AStateClasses.h"
#include "TNewDelete.h"

// The parameters of the list (or of the default list) are given to the new state
AMiniGameState* AMiniGameController::CreateMiniGame(AUnit* unit, EnumeratedMiniGameType type, const int& list, const bool& fadeIn)
{
    AMiniGameState* state = 0;
    switch (type)
    {
    case MINIGAME_RANGER_ATTACK:
        state = new AMiniRgrAttackState(unit);
        break;
    case MINIGAME_SAFARI:
    {
        AMiniSafariState* safariState = new AMiniSafariState(unit);
        safariState->CheatEnableShootMode((m_uiCheats & 1) != 0);
        state = safariState;
        break;
    }
    case MINIGAME_BALLOON:
        state = new AMiniBalloonState(unit);
        break;
    }
    if (state && fadeIn)
    {
        state->EnableFadeIn();
    }
    MiniGameControllerEvent event;
    event.m_iType = 0;
    event.m_pState = state;
    m_oEventEmitter.Throw(event);
    m_oMiniGameListener.Disconnect();
    m_oMiniGameListener.Connect(&state->GetMiniGameEvent(), this, OnMiniGameEvent, 0);
    int listID = list;
    if ((listID != -1 || m_iDefaultParamList != -1) && !m_oParamLists.IsEmpty())
    {
        if (listID == -1)
        {
            listID = m_iDefaultParamList;
        }
        MiniGameParamListNode* node = FindNodeByID(listID);
        Toshi::TArray<AParams>::Iterator params(node->m_aoParams);
        Toshi::TArray<AParams>::Iterator results(node->m_aoResults);
        for (int i = 0; i < node->m_iParamArrayLength; i++)
        {
            // the original does not move on to the next result
            state->SetMiniGameParam((*params).GetParam(0).GetString(), *params, *results);
            ++params;
        }
    }
    return state;
}
