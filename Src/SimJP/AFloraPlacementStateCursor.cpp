// AFloraPlacementState: the cursor and the costs of the trees.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFloraPlacementState.h"
#include "ATarget.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ASimJPTerrain.h"
#include "ASoundManager.h"

extern AApplication g_oTheApp;

AFloraPlacementState::AFloraPlacementState(bool paleo)
    : m_oPosition(0.0f, 0.0f)
{
    sm_bPaleo = paleo;
    m_iBrushSize = 3;
    m_strUnkD8 = Toshi::TSystem::GetLocale()->Get(0x2865);
    m_strUnkDC = Toshi::TSystem::GetLocale()->Get(0x2865);
}

AFloraPlacementState::~AFloraPlacementState()
{
}

bool AFloraPlacementState::OnUpdate(float deltaTime)
{
    AScrollingState::OnUpdate(deltaTime);
    Toshi::TVector3 target = g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain();
    m_oPosition.SetXZFromVector3(target);
    UpdateCursor();
    return true;
}

void AFloraPlacementState::OnActivate()
{
    AScrollingState::OnActivate();
    UpdateContextButtons();
    for (int x = 0; x < 3; x++)
    {
        for (int z = 0; z < 3; z++)
        {
            m_aiUnk8C[x][z] = -1;
            m_aiUnkB0[x][z] = -1;
            m_apDecals[x][z] = 0;
        }
    }
}

void AFloraPlacementState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (int x = 0; x < 3; x++)
    {
        for (int z = 0; z < 3; z++)
        {
            if (m_apDecals[x][z])
            {
                terrain->DestroyDecal(m_apDecals[x][z]);
                m_apDecals[x][z] = 0;
            }
        }
    }
    AParkManager::GetPlayerInfo()->ClearMoneyPreview();
}

void __stdcall AFloraPlacementState::PlayTreePlacementSound(const Toshi::TVector3& position)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    int channel = soundManager->PlaySound3D(0x2DC, position, 1, 1.0f);
    soundManager->SetPitch(channel, random.GetFloat2() * 0.15f + 1.0f);
    soundManager->SetPaused(channel, false);
}

void __stdcall AFloraPlacementState::PlayTreeRemovalSound(const Toshi::TVector3& position)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    int channel = soundManager->PlaySound3D(0x2DC, position, 1, 1.0f);
    soundManager->SetPitch(channel, random.GetFloat2() * 0.15f + 1.0f);
    soundManager->SetPaused(channel, false);
}

bool AFloraPlacementState::PayForTree(int cost)
{
    if (cost > AParkManager::GetPlayerInfo()->GetPlayerMoney())
    {
        g_oTheApp.GetRootTask()->GetGUISystem();
        m_oHUDState.SetHintMessage(Toshi::TSystem::GetLocale()->Get(0x1407), 0.0f);
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        ASoundManager::GetInstance()->PlaySound(0x21E);
        return false;
    }
    AParkManager::GetPlayerInfo()->HaveCost(cost, static_cast<APlayerInfo::MoneyType>(8));
    return true;
}
