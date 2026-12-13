// ADinoMoveState: the state of moving a dinosaur.
#include "ASoundManager.h"
#include "ADinoMoveState.h"
#include "TNewDelete.h"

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
    g_852d04->SetPosition(m_iHelicopterSound, position);
}

void ADinoMoveState::SetHelicopterSoundVol(float volume)
{
    g_852d04->SetVolume(m_iHelicopterSound, volume);
}

bool ADinoMoveState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* inputMap)
{
    if (m_unk110 != 2 && m_unk110 != 3)
        return true;
    return AScrollingState::ProcessInput(event, inputMap);
}
