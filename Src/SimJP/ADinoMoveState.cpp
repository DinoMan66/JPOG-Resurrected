// ADinoMoveState: the state of moving a dinosaur.
#include "ASoundManager.h"
#include "ADinoMoveState.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "AParkManager.h"
#include "ATerrainSelection.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AFeatureInfo.h"
#include "AGameController.h"
#include "AParticleSystem.h"
#include "AUnitDinosaur.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoMoveState)

void ADinoMoveState::OffsetPosition(Toshi::TVector3& position, const Toshi::TVector3& offset)
{
}

void ADinoMoveState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

void ADinoMoveState::SetHelicopterSoundPos(Toshi::TVector3 const& position)
{
    ASoundManager::GetInstance()->SetPosition(m_iHelicopterSound, position);
}

void ADinoMoveState::SetHelicopterSoundVol(float volume)
{
    ASoundManager::GetInstance()->SetVolume(m_iHelicopterSound, volume);
}

bool ADinoMoveState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* inputMap)
{
    if (m_unk110 != 2 && m_unk110 != 3)
        return true;
    return AScrollingState::ProcessInput(event, inputMap);
}

void ADinoMoveState::OnActivate()
{
    AScrollingState::OnActivate();
    if (!HasDinosaur())
    {
        RemoveSelf();
        return;
    }
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}

bool ADinoMoveState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 4:
    case 5:
        if (m_unk110 != 3 && m_unk110 != 4)
        {
            RemoveSelf();
        }
        return true;
    case 0x71:
        if (m_bCanPlace)
        {
            if (m_unk110 != 3 && m_unk110 != 4)
            {
                m_unk110 = 4;
                g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
                AParkManager::GetTerrainSelection()->Activate(false);
            }
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        }
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}

ADinoMoveState::~ADinoMoveState()
{
    delete m_pHelicopterModel;
}
