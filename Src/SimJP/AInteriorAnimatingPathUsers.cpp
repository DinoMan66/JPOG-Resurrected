// AInteriorAnimatingPath: starting and stopping the animations of its users.
#include "AInteriorAnimatingPath.h"
#include "AApplication.h"
#include "ASteer.h"
#include "AUnitBuilding.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

AInteriorAnimatingPath::AInteriorAnimatingPath()
    : m_eState(static_cast<UserState>(0))
{
}

AInteriorAnimatingPath::~AInteriorAnimatingPath()
{
    AAnimationItemRef* reference;
    while ((reference = m_oAnimationRefs.RemoveTail()) != 0)
    {
        delete reference;
    }
}

void AInteriorAnimatingPath::Create(AUnitBuilding& building, AInteriorPathData* data)
{
    AInteriorSpecialPath::Create(building, data);
    Toshi::TVector3 direction;
    building.GetSteer().GetFacingDir(direction);
    int facing = AUnitBuilding::ConvertVectorToFacing(direction) - 1;
    if (facing < 0)
    {
        facing = 3;
    }
    m_cFacing = facing;
}

bool AInteriorAnimatingPath::IsPathExitUnlocked(AUnit& unit, AInteriorPath::AUserData& user)
{
    if (AInteriorSpecialPath::IsPathExitUnlocked(unit, user) == true)
    {
        if (m_eState == 2)
        {
            m_eState = static_cast<UserState>(3);
        }
        return m_eState == 0 || m_eState == 5 ? true : false;
    }
    return false;
}

void AInteriorAnimatingPath::UnitEnteredPath(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPath::UnitEnteredPath(unit, user);
    AInteriorAnimatingPathData* data = static_cast<AInteriorAnimatingPathData*>(m_pData);
    SetUserState(user, static_cast<UserState>(0));
    if (m_pData->m_pAnimation == 0)
    {
        CheckForPlayingAnimation(unit, user, data->m_oEnterAnimations, data->m_unk84);
    }
}

void AInteriorAnimatingPath::UnitExitedPath(AUnit& unit, AInteriorPath::AUserData& user)
{
    AInteriorSpecialPath::UnitExitedPath(unit, user);
    if (m_pData->m_pAnimation)
    {
        return;
    }
    AAnimationItemRef* reference = FindAnimationItemRef(unit);
    if (!reference || (reference->m_pItem->m_ucStates & 0x10))
    {
        return;
    }
    StopAnimPlaying(unit, reference);
    static_cast<AActiveUnit&>(unit).GetAnimatableObject()->SetAutoMovementBlending(true);
}

void AInteriorAnimatingPath::GetUserPosition(AUnitBuilding& building, AUnit& unit, AInteriorPath::AUserData& user, Toshi::TVector3& position,
                                             Toshi::TVector3& direction)
{
    AInteriorAnimatingPathData* data = static_cast<AInteriorAnimatingPathData*>(m_pData);
    user.m_fSpecialTime += g_oTheApp.GetKernel()->GetScheduler()->GetCurrentTimeDelta();
    while (UpdateUserState(unit, user))
    {
    }
    signed char state = user.m_cSpecialState;
    bool atHead = IsUserAtQueueHead(unit);
    switch (state)
    {
    case 0:
        GetPathPosition(building, user.m_fTime, position, direction, &unit, 0);
        break;
    case 1:
        SetTurnTranslate(true, atHead, building, user.m_fTime, user.m_fSpecialTime, position, direction);
        break;
    case 2:
        if (user.m_fSpecialTime >= data->m_fStartTime && (data->m_ucFlags & 2) == 0)
        {
            data->m_ucFlags |= 2;
            AUnitComponent* component = GetComponent();
            if (component)
            {
                component->UnitPathAnimationStart(unit, data->m_iPathCode);
            }
        }
        break;
    case 3:
        if (user.m_fSpecialTime >= data->m_fEndTime && (data->m_ucFlags & 2) == 0)
        {
            data->m_ucFlags |= 2;
            AUnitComponent* component = GetComponent();
            if (component)
            {
                component->UnitPathAnimationEnd(unit, data->m_iPathCode);
            }
        }
        break;
    case 4:
        SetTurnTranslate(false, atHead, building, user.m_fTime, user.m_fSpecialTime, position, direction);
        break;
    }
}

bool AInteriorAnimatingPath::CheckIfAnimPlaying(AUnit& unit)
{
    AAnimationItemRef* reference = FindAnimationItemRef(unit);
    if (reference)
    {
        AAnimatableObject* object = static_cast<AActiveUnit&>(unit).GetAnimatableObject();
        bool playing = object->IsAnimStatePlaying(reference->m_pItem->m_eAnimState, false);
        if (!playing)
        {
            reference->Remove();
            delete reference;
            object->SetAutoMovementBlending(true);
        }
        return playing;
    }
    return false;
}
