// ASecurityCameraComponent: construction, targets and the visitors the camera watches.
#define TVECTOR_IMPLICIT_COPY
#include "ASecurityCameraComponent.h"
#include "ASecurityCameraState.h"
#include "ASecurityManager.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "AUnitBuilding.h"
#include "AVisitorInterface.h"
#include "AAnimatableObject.h"
#include "ASteer.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ASoundManager.h"
#include "TMemory.h"
#include "TNewDelete.h"
#include "ADinoInfo.h"
#include "ASimJPTerrain.h"
#include "AUnitDinosaur.h"

extern AApplication g_oTheApp;

ASecurityCameraComponent::ASecurityCameraComponent()
    : AUnitComponent(true), m_iDinoEnragedState(0), m_iBreakoutDetectedState(1), m_iCameraLookState(1), m_fVisionRangeSquared(625.0f),
      m_fVisionRange(25.0f), m_fDSinceLastRandomLook(0.0f), m_vDesiredFacing(Toshi::TVector2::VEC_POSX), m_oFacing(Toshi::TVector2::VEC_POSX),
      m_fYaw(0.0f), m_fPitch(0.0f), m_fDLastDinoSearch(0.0f), m_fMailTimeElapsed(60.0f), m_fMailTimeElapsed_Breakout(60.0f),
      m_fMinMailTime(60.0f), m_unk74(0.0f), m_fMaxCameraRange(0.0f), m_fFollowTargetRange(16.0f), m_unk8C(0), m_bForceFacingUpdate(false)
{
    m_fVisitorSecurityDelta = g_8c4ca0;
    m_fVisitorSecurityOffset = g_8c4c9c;
}

ASecurityCameraComponent::~ASecurityCameraComponent()
{
    AParkManager::GetSecurityManager()->RemoveCamera(this);
    m_pCameraProxy->m_pUnit->UnitExitPark();
}

void ASecurityCameraComponent::OnPostCreate()
{
    AAnimatableObject* object = static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject();
    CreateCameraObject();
    static_cast<AVisibleUnit*>(m_pCameraProxy->m_pUnit)->GetAnimatableObject()->AttachToUnit(object, m_pLocator, 0);
    LookAtTarget(GetRandomLookAtTarget());
    AParkManager::GetSecurityManager()->AddCamera(this);
}

void ASecurityCameraComponent::PostDeserialiseLink()
{
    AAnimatableObject* object = static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject();
    CreateCameraObject();
    static_cast<AVisibleUnit*>(m_pCameraProxy->m_pUnit)->GetAnimatableObject()->AttachToUnit(object, m_pLocator, 0);
    LookAtTarget(GetRandomLookAtTarget());
    AParkManager::GetSecurityManager()->AddCamera(this);
}

void ASecurityCameraComponent::ViewCameraVision(const PPropertyValue& value)
{
    ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(5), static_cast<ASoundManager::VOICETYPE>(6));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(new ASecurityCameraState(m_pOwner->m_pUnit));
}

Toshi::TVector3 ASecurityCameraComponent::GetRandomLookAtTarget()
{
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    Toshi::TVector3 target;
    if (0.0f != m_fMaxCameraRange)
    {
        float angle = random.GetFloat2() * m_fMaxCameraRange;
        target = m_oLocatorForward;
        target.RotateY(angle);
        target.Multiply(5.0f);
        target.Add(m_pOwner->m_pUnit->GetSteer().GetPosition());
        return target;
    }
    target.x = random.GetFloat2();
    target.y = 0.0f;
    target.z = random.GetFloat2();
    target.Multiply(5.0f);
    target.Add(m_pOwner->m_pUnit->GetSteer().GetPosition());
    return target;
}

void ASecurityCameraComponent::LookAtTarget(const Toshi::TVector3& target)
{
    m_vTarget = target;
    Toshi::TVector3 facing = target - m_pOwner->m_pUnit->GetSteer().GetPosition();
    m_vDesiredFacing3D = facing;
    m_vDesiredFacing.x = facing.x;
    m_vDesiredFacing.y = facing.z;
    m_vDesiredFacing.Normalise();
    m_iCameraLookState = 1;
}

void ASecurityCameraComponent::SetFollowTarget(AUnit* target)
{
    m_oTargetProxy = target->m_oProxy;
    LookAtTarget(target->GetSteer().GetPosition());
    m_iCameraLookState = 0;
}

// Every visitor in sight feels safer, and those who wait for help are noticed.
void ASecurityCameraComponent::UpdateVisitorSecurity()
{
    unsigned int count = 0;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(m_pOwner->m_pUnit->GetSteer().GetPosition(), m_fVisionRange, count, false, 500,
                                                                          false, AVisitorInterface::MatchIsLiveVisitor);
    for (unsigned int i = 0; i < count; i++)
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(units[i].m_pUnit);
        if (!visitor->m_cState)
        {
            visitor->ChangeVisitorDrive(static_cast<AVisitorInterface::VisitorDrive>(5), m_fVisitorSecurityOffset,
                                        static_cast<AVisitorData::VisitorThoughts>(12));
        }
        else if (visitor->IsOrderAllowed_Rescue())
        {
            visitor->SetWaitToBeRescued(true, false, true);
        }
    }
}

void ASecurityCameraComponent::CreateCameraObject()
{
    Toshi::TVector3 position = m_pOwner->m_pUnit->GetSteer().GetPosition();
    AUnit* camera = AUnitManager::GetUnitManager()->CreateUnit("camera", position, Toshi::TVector3::VEC_POSY);
    m_pCameraProxy = camera->m_oProxy;
}

// The nearest live dinosaur in view. With a state to look for, only one that is in that state and of the wanted type: 0 is a
// carnivore, 1 a herbivore, 2 any. Without one, the first dinosaur, and the caller learns what is wrong with it.
AUnitDinosaur* ASecurityCameraComponent::ScanForSickOrEnragedDino(DinoState& state, DinoType type, bool matchState, bool lineOfSight)
{
    unsigned int count = 0;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(m_pOwner->m_pUnit->GetSteer().GetPosition(), m_fVisionRange, count, false,
                                                                          500, false, AUnitDinosaur::MatchIsLiveDinosaur);
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (unsigned int i = 0; i < count; i++)
    {
        AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(units[i].m_pUnit);
        Toshi::TVector3 start(m_pOwner->m_pUnit->GetSteer().GetPosition());
        Toshi::TVector3 end(dinosaur->GetSteer().GetPosition());
        if (lineOfSight == true
            && terrain->IsLineObstructed(static_cast<unsigned int>(start.x), static_cast<unsigned int>(start.z), static_cast<unsigned int>(end.x),
                                         static_cast<unsigned int>(end.z), 0, true, false) == true)
        {
            continue;
        }
        int dinoClass = dinosaur->GetDinoInfo()->GetDinoClass();
        if (matchState)
        {
            switch (state)
            {
            case 0:
                if (dinosaur->IsEnraged() == true && !dinosaur->IsComatose())
                {
                    if (type == 2)
                    {
                        state = static_cast<DinoState>(0);
                        return dinosaur;
                    }
                    else if (type == 0 && (dinoClass == 3 || dinoClass == 2))
                    {
                        state = static_cast<DinoState>(0);
                        return dinosaur;
                    }
                    else if (type == 1 && (dinoClass == 1 || dinoClass == 0))
                    {
                        state = static_cast<DinoState>(0);
                        return dinosaur;
                    }
                }
                break;
            case 1:
                if (dinosaur->IsSick() == true)
                {
                    if (type == 2)
                    {
                        state = static_cast<DinoState>(1);
                        return dinosaur;
                    }
                    else if (type == 0 && (dinoClass == 3 || dinoClass == 2))
                    {
                        state = static_cast<DinoState>(1);
                        return dinosaur;
                    }
                    else if (type == 1 && (dinoClass == 1 || dinoClass == 0))
                    {
                        state = static_cast<DinoState>(1);
                        return dinosaur;
                    }
                }
                break;
            case 2:
                if (type == 2)
                {
                    state = static_cast<DinoState>(2);
                    return dinosaur;
                }
                else if (type == 0 && (dinoClass == 3 || dinoClass == 2))
                {
                    state = static_cast<DinoState>(2);
                    return dinosaur;
                }
                else if (type == 1 && (dinoClass == 1 || dinoClass == 0))
                {
                    state = static_cast<DinoState>(2);
                    return dinosaur;
                }
            }
        }
        else
        {
            if (dinosaur->IsEnraged() == true && !dinosaur->IsComatose())
            {
                state = static_cast<DinoState>(0);
                return dinosaur;
            }
            if (dinosaur->IsSick() == true)
            {
                state = static_cast<DinoState>(1);
                return dinosaur;
            }
            state = static_cast<DinoState>(2);
            return dinosaur;
        }
    }
    return 0;
}
