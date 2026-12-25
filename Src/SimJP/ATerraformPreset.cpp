// ATerraformPreset: a ready made terrain shape.
#include "ATerraformPreset.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ATerrainSelection.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "APlayerInfo.h"
#include "TSystem.h"
#include "TLString.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(ATerraformPreset)

ATerraformPreset::~ATerraformPreset()
{
    delete m_unkB4;
    delete m_unkB8;
    delete m_unkBC;
    delete m_unkC0;
}

void ATerraformPreset::Render()
{
}

void ATerraformPreset::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

void ATerraformPreset::OnInsertion()
{
    AGameState::OnInsertion();
    AParkManager::GetTerrainSelection()->Activate(true);
    AParkManager::GetTerrainSelection()->ClearTerraformObstructions();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
}

void ATerraformPreset::OnRemoval()
{
    AScrollingState::OnRemoval();
    ATerrainSelection* selection = AParkManager::GetTerrainSelection();
    selection->Activate(false);
    selection->ClearTerraformObstructions();
    AParkManager::GetPlayerInfo()->ClearMoneyPreview();
}

bool ATerraformPreset::PayForTerraForm()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (m_iCost < 0)
    {
        m_oHUDState.SetHintMessage(locale->Get(0x140C), 0.0f);
        m_fHintTime = 2.0f;
        return false;
    }
    if (m_iCost == 0)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        return false;
    }
    if (m_iCost > AParkManager::GetPlayerInfo()->m_iMoney)
    {
        m_oHUDState.SetHintMessage(locale->Get(0x1407), 0.0f);
        m_fHintTime = 2.0f;
        ASoundManager::GetInstance()->PlaySound(0x21E);
        return false;
    }
    AParkManager::GetPlayerInfo()->HaveCost(m_iCost, static_cast<APlayerInfo::MoneyType>(8));
    return true;
}
