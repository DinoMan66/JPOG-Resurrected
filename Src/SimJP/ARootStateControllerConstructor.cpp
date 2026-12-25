// ARootStateController (SimJP.exe): constructor and destructor, kept apart from the class factories in
// ARootStateController.cpp so that they call the constructor out of line, as the original does.
#include "ARootStateController.h"
#include "AGUISystem.h"
#include "AToolbarHudElement.h"
#include "ARootState.h"

ARootStateController::ARootStateController()
{
    ms_pRootStateController = this;
    m_pBaseAppState = 0;
    m_iTransitionSound = -1;
}

ARootStateController::~ARootStateController()
{
    ms_pRootStateController = 0;
}

void ARootStateController::OnDestroy()
{
    AGUISystem::GetGUISystem()->RemoveHudElement(m_pToolbarHudElement);
    delete m_pToolbarHudElement;
    m_pBaseAppState->RemoveSelf();
    m_pBaseAppState = 0;
}
