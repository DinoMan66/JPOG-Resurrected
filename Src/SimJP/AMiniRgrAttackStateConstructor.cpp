// AMiniRgrAttackState: the constructor (apart from the camera transitions that it calls: TU-split rule).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniRgrAttackState.h"
#include "AAnimatableObject.h"
#include "ACameraMove.h"
#include "ACameraMoveStatus.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AUnitHelicopterCommon.h"
#include "TNewDelete.h"

AMiniRgrAttackState::AMiniRgrAttackState(AUnit* unit)
    : AMiniGameState(unit), m_unk780(0.0f), m_pBloodSetting(0), m_unk788(false), m_unk78C(static_cast<Mode>(2)), m_eMode(static_cast<Mode>(2)),
      m_eLastShootMode(static_cast<Mode>(3)), m_eLastUtilMode(static_cast<Mode>(7)), m_unk79C(true), m_unk7B3(true), m_unk7B4(false),
      m_eStateAfterMove(static_cast<State>(0)), m_unk8E8(true), m_bHasMusterSetting(false), m_oMusterSetting(Toshi::TVector3::VEC_ZERO),
      m_eCameraPosition(static_cast<CameraPosition>(1)), m_eViewPosition(static_cast<CameraPosition>(1)), m_unk910(1), m_pCameraMove(0),
      m_pStartTransition(0), m_pEndTransition(0), m_unk9B0(false), m_unk9B4(0), m_unk9D0(1.0f), m_unk9D4(0), m_unk9D8(-1.0f),
      m_unk9DC(-1.0f), m_unk9E0(0), m_unk9E4(0), m_uiRetireFlags(3), m_uiSedateFlags(3), m_unk9F0(true)
{
    for (int mode = 0; mode < NUM_MODES; mode++)
    {
        m_abModeEnabled[mode] = true;
        m_abModeAvailable[mode] = true;
    }
    m_pRescueCamera = new ACameraMove::Camera();
    m_pCameraMove = new ACameraMoveStatus();
    m_pStartTransition = new ACameraMove::StaticCameraTransition();
    m_pEndTransition = new ACameraMove::DynamicCameraTransition();
    m_unk9B4 = AAnimatableObject::LoadAnimatableObject(ms_coUtilModeTargetFilename, static_cast<AFadeDist::Type>(3), true);
    m_unk9B4->SetUpdateModel(false);
    m_unk9B4->SetVisible(false);
    for (int from = 0; from < NUM_CAMERA_POSITIONS; from++)
    {
        for (int to = 0; to < NUM_CAMERA_POSITIONS; to++)
        {
            m_apTransitions[from][to] = 0;
        }
    }
    for (int texture = 0; texture < NUM_TEXTURES; texture++)
    {
        m_apTextures[texture] = 0;
    }

    m_apTransitions[1][2] = new ACameraMove::BlendTransition(
        new ACameraMove::ReferenceTransition(m_pStartTransition),
        new ACameraMove::TimeScaleTransition(
            new ACameraMove::AttachmentTransition(
                GetCopter()->GetAnimatableObject(), ms_oBehindToShooterAnim,
                GetCopter()->GetAnimatableObject()->GetLocatorSet()->GetLocator(ms_oLockOnAnimLocator)),
            0.5f),
        0.0f, 0.2f);
    m_apTransitions[2][1] = new ACameraMove::BlendInOutTransition(
        new ACameraMove::ReferenceTransition(m_pStartTransition),
        new ACameraMove::TimeScaleTransition(
            new ACameraMove::ReverseTransition(new ACameraMove::AttachmentTransition(
                GetCopter()->GetAnimatableObject(), ms_oBehindToShooterAnim,
                GetCopter()->GetAnimatableObject()->GetLocatorSet()->GetLocator(ms_oLockOnAnimLocator))),
            0.5f),
        new ACameraMove::ReferenceTransition(m_pEndTransition), 0.2f);
    m_apTransitions[1][0] = new ACameraMove::BlendTransition(new ACameraMove::ReferenceTransition(m_pStartTransition),
                                                                new ACameraMove::ReferenceTransition(m_pEndTransition), 0.0f, 0.3f);
    m_apTransitions[0][1] = new ACameraMove::BlendTransition(new ACameraMove::ReferenceTransition(m_pStartTransition),
                                                                new ACameraMove::ReferenceTransition(m_pEndTransition), 0.0f, 0.3f);
    m_apTransitions[0][3] = new ACameraMove::BlendTransition(new ACameraMove::ReferenceTransition(m_pStartTransition),
                                                                new ACameraMove::ReferenceTransition(m_pEndTransition), 0.0f, 0.0f);
    m_apTransitions[3][0] = new ACameraMove::BlendTransition(new ACameraMove::ReferenceTransition(m_pStartTransition),
                                                                new ACameraMove::ReferenceTransition(m_pEndTransition), 0.0f, 0.0f);
    m_apTransitions[3][1] = new ACameraMove::BlendTransition(new ACameraMove::ReferenceTransition(m_pStartTransition),
                                                                new ACameraMove::ReferenceTransition(m_pEndTransition), 0.0f, 0.0f);
    m_fFollowAngleHorizontal = 0.0f;
    m_fFollowAngleVertical = ms_cfPosBehindVertAngle;
    m_unk50 = 0.0f;
}
