// ADoorAnimation: saving and loading.
#include "ADoorAnimation.h"
#include "ASaveData.h"
#include "ASoundManager.h"
#include "AUnitBuilding.h"
#include "ASteer.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

bool ADoorAnimation::Serialise(ASaveData& data)
{
    int state = m_uiState;
    data.PutValue("State", state);
    int requests = m_ucRequests;
    data.PutValue("Requests", requests);
    return true;
}

bool ADoorAnimation::Deserialise(ASaveData& data)
{
    int value = 0;
    data.GetValue("State", value);
    m_uiState = value;
    data.GetValue("Requests", value);
    m_ucRequests = value;
    if (m_ucRequests > 0)
        PlayAnimationInstant(m_oRaiseAnimation);
    else
        PlayAnimationInstant(m_oLowerAnimation);
    return true;
}

void ADoorAnimation::RaiseDoor()
{
    m_uiState = 2;
    PlayAnimation(m_oRaiseAnimation, false, true);
    if (m_iRaiseSound != -1)
    {
        ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
        soundManager->PlaySound3D(m_iRaiseSound, GetOwnerBuilding().GetSteer().GetPosition());
    }
}

void ADoorAnimation::LowerDoor()
{
    m_uiState = 3;
    PlayAnimation(m_oLowerAnimation, false, true);
    if (m_iLowerSound != -1)
    {
        ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
        Toshi::TVector3 position = GetOwnerBuilding().GetSteer().GetPosition();
        soundManager->PlaySound3D(m_iLowerSound, position);
    }
}
