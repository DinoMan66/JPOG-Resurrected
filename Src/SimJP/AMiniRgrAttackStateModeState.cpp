// AMiniRgrAttackState: the modes of the ranger's helicopter.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMiniRgrAttackState.h"
#include "PPropertyValue.h"
#include "AUnitManager.h"
#include "ALocale.h"
#include "ADiseaseManager.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "AMusicManager.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AUnitDinosaur.h"
#include "AUnitHelicopterCommon.h"
#include "TGUIScreen.h"
#include "TSystem.h"
#include "AAnimationState.h"
#include "AAnimatableObjectType.h"
#include "AAnimParticleLibrary.h"
#include "AGameController.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AMissionController.h"
#include "AParticleSystem.h"
#include "AUnitBuilding.h"
#include "TAnimation.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TGUIInterface.h"
#include "TMath.h"
#include "TModel.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;
extern const unsigned int g_d0e564[];       // the text IDs of the diseases

void AMiniRgrAttackState::OnActivate()
{
    AMiniGameState::OnActivate();
    m_oModeHud.SetPosition(
        AGUISystem::GetGUISystem()->GetScreen()->GetWidth() - AGUISystem::SCREEN_MARGIN_RIGHT - m_oModeHud.GetWidth(),
        AGUISystem::GetGUISystem()->GetScreen()->GetHeight() - AGUISystem::SCREEN_MARGIN_BOTTOM - m_oModeHud.GetHeight());
    m_oModeHud.f5ae5e0(0.0f);
    m_oStatsHud.f5ae5e0(0.0f);
}

void AMiniRgrAttackState::SetWeapon(AShootingUnitComponent::Weapon weapon)
{
    AMiniGameState::SetWeapon(weapon);
    bool loaded = m_abBulletLoaded[m_eWeapon];
    AUnitHelicopterCommon::ItemType item = GetItemType(m_eMode);
    int count = -1;
    if (item > 0 && item < 7)
    {
        count = static_cast<AUnitHelicopterCommon*>(GetOwner())->GetItemCount(item);
        if (count > 0 && loaded)
        {
            count--;
        }
    }
    m_aiExtraBulletsLeft[m_eWeapon] = count;
    UpdateContextButtons();
}

bool AMiniRgrAttackState::ShootWeapon()
{
    bool shot = AMiniGameState::ShootWeapon();
    AUnitHelicopterCommon::ItemType item = GetItemType(m_eMode);
    if (item > 0 && item < 7)
    {
        if (static_cast<AUnitHelicopterCommon*>(GetOwner())->GetItemCount(item) == 0)
        {
            ShowOutOfItemMsg(item);
        }
    }
    return shot;
}

void AMiniRgrAttackState::SetModeEnable(Mode mode, bool enable)
{
    bool enabled = enable && m_abModeAvailable[mode];
    m_abModeEnabled[mode] = enabled;
    m_oModeHud.f5af390(mode, enabled);
    if (enabled)
    {
        if (IsUtilMode(mode))
        {
            m_eLastUtilMode = mode;
        }
        else if (IsShootMode(mode))
        {
            m_eLastShootMode = mode;
        }
    }
}

void AMiniRgrAttackState::SetState_Shoot()
{
    AMiniGameState::SetState_Shoot();
    m_bUnk5A = true;
    AUnitStaff* vehicle = GetVehicle();
    if (!vehicle || !vehicle->CmdRequestUserControl())
    {
        return;
    }
    static_cast<AUnitHelicopterCommon*>(GetOwner())->SetInCopterView(true);
    SetScopeZoomLevel(0.0f, false, false);
}

void AMiniRgrAttackState::ClearState_Shoot()
{
    AMiniGameState::ClearState_Shoot();
    AUnitHelicopterCommon* copter = static_cast<AUnitHelicopterCommon*>(GetVehicle());
    m_bUnk5A = false;
    m_oModeHud.f5afa30(false);
    if (copter->UserHasControl())
    {
        copter->CmdRemoveUserControl();
    }
    copter->SetInCopterView(false);
    SetScopeZoomLevel(0.0f, false, false);
    copter->UpdateAesthetics(0.1f);
}

bool AMiniRgrAttackState::ShowShootAimHud(AUnit* unit)
{
    bool show = (m_uiRetireFlags & 4) && unit->IsExactly(*m_unk9F4);
    show |= (m_uiRetireFlags & 8) && unit->IsExactly(*m_unk9F8);
    show |= unit->IsDinosaur();
    return show;
}

void AMiniRgrAttackState::HideHudElements()
{
    AMiniGameState::HideHudElements();
    m_oCameraUpdateListener.Disconnect();
    m_oModeHud.SetVisible(false);
    SetUtilModeTargetEnable(false);
    m_unk9B4->SetVisible(false);
    m_unk9B4->SetRender(false, true);
    m_oPreRenderListener.Disconnect();
}

void AMiniRgrAttackState::ShowHintMessage(const Toshi::TLString& message, float time)
{
    m_oModeHud.f5afa20();
    AMiniGameState::ShowHintMessage(message, time);
    if (m_unk9F0 && IsHintMessageShowing())
    {
        UpdateHintMessage(0.0f);
        AGUISystem::GetGUISystem()->LockHintMessage();
    }
}

void AMiniRgrAttackState::StartShootMode()
{
    if (!IsAnyShootModeEnabled())
    {
        ShowHintMessage(Toshi::TSystem::GetLocale()->Get(0x1456), -1.0f);
    }
    else
    {
        int first = -1;
        for (int i = NUM_MODES - 1; i >= 0; i--)
        {
            if (m_abModeEnabled[i] && IsShootMode(static_cast<Mode>(i)))
            {
                first = i;
            }
        }
        if (!m_abModeEnabled[m_eLastShootMode])
        {
            SetMode(static_cast<Mode>(first), STATE_USER_DRIVE_VEHICLE, static_cast<CameraPosition>(6));
        }
        else
        {
            SetMode(m_eLastShootMode, STATE_USER_DRIVE_VEHICLE, static_cast<CameraPosition>(6));
        }
    }
}

void AMiniRgrAttackState::StartUtilMode()
{
    if (!IsAnyUtilModeEnabled())
    {
        ShowHintMessage(Toshi::TSystem::GetLocale()->Get(0x1457), -1.0f);
    }
    else
    {
        int first = -1;
        for (int i = NUM_MODES - 1; i >= 0; i--)
        {
            if (m_abModeEnabled[i] && IsUtilMode(static_cast<Mode>(i)))
            {
                first = i;
            }
        }
        if (!m_abModeEnabled[m_eLastUtilMode])
        {
            SetMode(static_cast<Mode>(first), STATE_USER_DRIVE_VEHICLE, static_cast<CameraPosition>(6));
        }
        else
        {
            SetMode(m_eLastUtilMode, STATE_USER_DRIVE_VEHICLE, static_cast<CameraPosition>(6));
        }
    }
}

void AMiniRgrAttackState::UpdateModeHudElement()
{
    bool shooting = IsShootMode(m_eMode);
    for (int i = NUM_MODES - 1; i >= 0; i--)
    {
        bool show = m_abModeEnabled[i] && (shooting ? IsShootMode(static_cast<Mode>(i)) : IsUtilMode(static_cast<Mode>(i)));
        m_oModeHud.f5af390(static_cast<Mode>(i), show);
    }
}

void AMiniRgrAttackState::DropLure(LureType lure)
{
    Toshi::TVector3 position = GetOwner()->GetSteer().GetPosition();
    int artifact = 4;
    if (lure == 0)
    {
        artifact = 1;
    }
    else if (lure == 1)
    {
        artifact = 0;
    }
    SetMode(static_cast<Mode>(1), STATE_NONE, m_eCameraPosition);
    static_cast<AUnitHelicopterCommon*>(GetOwner())->CmdMiniGameDropArtifact(position, artifact);
}

void AMiniRgrAttackState::CheckUpgrades()
{
    ARangerControllerList* rangers = AParkManager::GetParkManager()->GetRangerControllerList();
    if (!m_bScenario)
    {
        SetModeEnable(static_cast<Mode>(4), rangers->m_abHaveUpgrade[ARangerControllerList::UPGRADE_RETIRE]);
    }
}

bool AMiniRgrAttackState::IsAnyShootModeEnabled()
{
    bool enabled = false;
    for (int i = 0; i < NUM_MODES; i++)
    {
        if (IsShootMode(static_cast<Mode>(i)) && m_abModeEnabled[i])
        {
            enabled = true;
            break;
        }
    }
    return enabled;
}

bool AMiniRgrAttackState::IsAnyUtilModeEnabled()
{
    bool enabled = false;
    for (int i = 0; i < NUM_MODES; i++)
    {
        if (IsUtilMode(static_cast<Mode>(i)) && m_abModeEnabled[i])
        {
            enabled = true;
            break;
        }
    }
    return enabled;
}

void AMiniRgrAttackState::SetUtilModeTargetEnable(bool enable)
{
    if (enable)
    {
        m_unk9B4->SetVisible(true);
        m_unk9B4->SetRender(true, true);
        m_oPreRenderListener.Disconnect();
        m_oPreRenderListener.Connect(&g_oTheApp.GetRootTask()->GetARenderer()->GetPreRenderEmitter(), this, OnPreRenderEventHandler, 0);
    }
    else
    {
        m_unk9B4->SetVisible(false);
        m_unk9B4->SetRender(false, true);
        m_oPreRenderListener.Disconnect();
    }
}

void AMiniRgrAttackState::SetStateWithCameraMove(State state, CameraPosition position)
{
    StartCameraMove(position);
    SetState(STATE_NONE);
    m_eStateAfterMove = state;
}

void AMiniRgrAttackState::HideHintMessage()
{
    AMiniGameState::HideHintMessage();
    if (m_unk9F0)
    {
        AGUISystem::GetGUISystem()->UnlockHintMessage();
    }
}

void AMiniRgrAttackState::ShowHudElements()
{
    AMiniGameState::ShowHudElements();
    m_oStatsHud.f5b0740(!static_cast<AUnitHelicopter*>(GetOwner())->IsInfiniteFuel());
    m_oStatsHud.f5b0980(static_cast<AUnitHelicopter*>(GetOwner())->GetMaxPassengerCount() > 0);
    m_oModeHud.SetVisible(m_unk7B4);
    m_oCameraUpdateListener.Connect(m_pEndTransition->GetUpdateEmitter(), this, OnCameraUpdateHandler, 0);
    SetUtilModeTargetEnable(m_unk9B0);
}

bool AMiniRgrAttackState::CanShootUnit(AUnit* unit) const
{
    bool canShoot = IsValidTarget(unit);
    if (!canShoot)
    {
        // Sedated herbivores can be shot in mode 4
        canShoot |= m_eMode == 4 && (m_uiRetireFlags & 0x10) && unit->IsDinosaur() && !unit->IsUnitDead() &&
                    !static_cast<AUnitDinosaur*>(unit)->IsCarnivore();
    }
    return canShoot;
}

void AMiniRgrAttackState::StartCameraMove(CameraPosition position)
{
    m_eStateAfterMove = static_cast<State>(8);
    if (m_eCameraPosition == CAMERA_POSITION_MOVING)
    {
        return;
    }
    AParkManager::GetParkManager()->Pause(true);
    if (m_eCameraPosition == position)
    {
        m_eCameraPosition = CAMERA_POSITION_MOVING;
        return;
    }
    ACameraMove::Transition* transition = m_apTransitions[m_eCameraPosition][position];
    if (transition)
    {
        m_pStartTransition->GetCamera().SetFrom(*g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera());
        SetCameraPos(position);
        m_eViewPosition = position;
        m_eCameraPosition = CAMERA_POSITION_MOVING;
        UpdateCamera(m_pEndTransition->GetCamera(), position);
        SetCameraType(static_cast<CameraType>(5));
        m_pCameraMove->f50d8d0();
        m_pCameraMove->f511b80(transition, 0.0f);
    }
    else
    {
        m_eViewPosition = position;
        m_eCameraPosition = CAMERA_POSITION_MOVING;
    }
}

bool AMiniRgrAttackState::OnCopterMiniGameEvent(AUnitHelicopterCommon* copter, AUnitHelicopterCommon::MiniGameEvent* event)
{
    switch (event->m_eState)
    {
    case 1:
    case 2:
        if (static_cast<AUnitStaff*>(GetOwner())->IsUserControlAllowed())
        {
            if (m_eMode == 1)
            {
                SetMode(m_unk78C, STATE_USER_DRIVE_VEHICLE, static_cast<CameraPosition>(6));
            }
        }
        else
        {
            SetMode(static_cast<Mode>(1), STATE_NONE, static_cast<CameraPosition>(1));
            m_unk7B4 = false;
        }
        break;
    case 4:
        SetMode(static_cast<Mode>(1), STATE_NONE, static_cast<CameraPosition>(1));
        m_unk7B4 = false;
        break;
    }
    return true;
}

void AMiniRgrAttackState::UpdateItemCount()
{
    Mode mode = m_eMode;
    if (mode == 1)
    {
        mode = m_unk78C;
    }
    AUnitHelicopterCommon::ItemType type = GetItemType(mode);
    int count = type == 0 ? 0 : static_cast<AUnitHelicopterCommon*>(GetOwner())->GetItemCount(type);
    if (type != 0 && count != -1)
    {
        Toshi::TGUITextureSection* icon = m_apTextures[m_aeItemCountIcon[type]];
        m_oStatsHud.f5b0a10(true);
        m_oStatsHud.f5b0a50(icon, count, static_cast<AUnitHelicopterCommon*>(GetOwner())->GetDefaultItemCount(type));
    }
    else
    {
        m_oStatsHud.f5b0a10(false);
    }
}

void AMiniRgrAttackState::ShowOutOfItemMsg(AUnitHelicopterCommon::ItemType item)
{
    int message = m_aeOutOfItemMsg[item];
    ShowHintMessage(Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString().Format(L"%s %s", Toshi::TSystem::GetLocale()->Get(message).GetLocalisedString().GetString(0), Toshi::TSystem::GetLocale()->Get(0x1461).GetLocalisedString().GetString(0))), -1.0f);
}

// The settings for the type of the dinosaur, if there are any
void AMiniRgrAttackState::UpdateMusterTarget(AUnit* unit)
{
    if (unit && unit->IsDinosaur())
    {
        Toshi::TPCString typeName = static_cast<AUnitDinosaur*>(unit)->GetDinoInfo()->GetTypeName();
        if (m_oMusterSettings.Get(typeName, m_oMusterSetting))
        {
            m_bHasMusterSetting = true;
        }
        else
        {
            m_bHasMusterSetting = false;
        }
    }
}

// Names the disease of the dinosaur in the sights, and says when no vaccine for it has been found yet.
void AMiniRgrAttackState::UpdateVaccinateMessage()
{
    AUnit* unit = GetShootAimUnit();
    if (unit != 0 && unit->IsDinosaur() && !unit->IsUnitDead())
    {
        Toshi::TLString message;
        unsigned int disease = static_cast<AUnitDinosaur*>(unit)->GetDisease();
        if (disease != 0)
        {
            bool vaccineFound = AUnitManager::GetUnitManager()->GetDiseaseManager()->IsVaccineFound(static_cast<DISEASE_TYPES>(disease));
            PPropertyValue diseaseName(Toshi::TSystem::GetLocale()->Get(g_d0e564[disease]));
            message = ALocale::FormatTags(0x1432, diseaseName,
                                          vaccineFound ? PPropertyValue(Toshi::TLString()) : PPropertyValue(Toshi::TSystem::GetLocale()->Get(0x1435)));
        }
        else
        {
            message = Toshi::TSystem::GetLocale()->Get(0x1437);
        }
        ShowHintMessage(message, 0.5f);
    }
}

AMiniRgrAttackState::~AMiniRgrAttackState()
{
    delete m_pRescueCamera;
    delete m_pStartTransition;
    delete m_pEndTransition;
    for (int i = 0; i < NUM_CAMERA_POSITIONS; i++)
    {
        for (int j = 0; j < NUM_CAMERA_POSITIONS; j++)
        {
            delete m_apTransitions[i][j];
        }
    }
    delete m_pCameraMove;
    delete m_unk9B4;
}

// Sets the cameras, the list of the modes and the music up and starts in the first mode that is allowed
void AMiniRgrAttackState::OnInsertion()
{
    AMiniGameState::OnInsertion();
    AAnimatableObject* object = GetCopter()->GetAnimatableObject();
    Toshi::TSkeleton* skeleton = object->GetModelInstance()->GetSequence()->GetGFXFile()->GetModel()->GetSkeleton();
    int sequence = object->GetObjectType()->GetState(static_cast<OBJECT_ANIM_STATES>(ms_oAboveToRescueVisitorAnim.m_iState))
                       ->GetAnimationID(ms_oAboveToRescueVisitorAnim.m_oName.GetString(0)) - 1;
    int bone = object->GetLocatorSet()->GetLocator(ms_oRescueAnimLocator)->GetID();
    Toshi::TMatrix44 transform;
    skeleton->GetBoneTransform(bone, sequence, 0.0f, transform);
    transform.RotateY(Toshi::TMath::HALF_PI);
    m_pRescueCamera->SetFrom(transform);
    SetProxRange(120.0f);
    m_oCopterListener.Disconnect();
    m_oCopterListener.Connect(GetCopter()->GetMiniGameEmitter(), this, OnCopterMiniGameEventHandler, 0);
    m_pBloodSetting =
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Blood_Impact");
    SetCurrTargetDrawDist(120.0f);
    SetOtherTargetDrawDist(120.0f);
    m_unk9F4 = Toshi::TClass::Find("AUnitAvoidBeacon", &AUnitBuilding::m_sClass);
    m_unk9F8 = Toshi::TClass::Find("AUnitHatcheryPowerBox", &AVisibleUnit::m_sClass);
    m_bShowStats = true;
    m_bShowRadar = true;
    m_bUnk5A = false;
    m_unk7B4 = true;
    m_oModeHud.Init();
    AGUISystem::GetGUISystem()->AddHudElement(&m_oModeHud);
    m_oStatsHud.f5b0e00(0.3f);
    EnableWeaponSelection(static_cast<AShootingUnitComponent::Weapon>(5), true);
    EnableWeaponSelection(static_cast<AShootingUnitComponent::Weapon>(1), true);
    m_unk7B3 = 0;
    Toshi::TGUIInterface* guiInterface = g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    for (int i = 0; i < NUM_TEXTURES; i++)
    {
        m_apTextures[i] = guiInterface->FindTextureSection(pool->Get(m_aoTextureName[i]));
    }
    for (int j = 0; j < NUM_MODES; j++)
    {
        Mode mode = sm_ceModeOrder[j];
        if (mode != NUM_MODES)
        {
            Toshi::TGUITextureSection* icon = guiInterface->FindTextureSection(pool->Get(m_scaModeTextureName[mode]));
            m_oModeHud.f5af2d0(mode, Toshi::TSystem::GetLocale()->Get(m_scaModeName[mode]), icon, true, sm_ceModeCommand[mode]);
        }
    }
    m_unk9E0 = m_oRadarHud.f5b5ab0();
    m_unk9E4 = m_oRadarHud.f5b5ab0();
    SetScopeCameraAttachPoint(GetOwner(), m_scoScopeLocatorName, true);
    CheckUpgrades();
    // The next mode that is allowed, starting with the current one
    int mode = m_eMode;
    do
    {
        if (m_abModeEnabled[mode])
        {
            m_eMode = static_cast<Mode>(mode);
            break;
        }
        mode++;
        if (mode >= NUM_MODES)
        {
            mode = 0;
        }
    } while (mode != m_eMode);
    m_unk78C = m_eMode;
    SetMode(m_eMode, STATE_USER_DRIVE_VEHICLE, NUM_CAMERA_POSITIONS);
    UpdateModeHudElement();
    m_oModeHud.f5afa60(m_eMode);
    if (!AMissionController::GetInstance()->IsMissionRunning() || !AMissionController::GetInstance()->IsMissionAction(-1))
    {
        if (g_oTheApp.GetRootTask()->GetRandom().GetInt(2) == 0)
        {
            AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(13), 0x80);
        }
        else
        {
            AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(14), 0x80);
        }
    }
}
