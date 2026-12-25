// ATacMapState: the full screen park map.
#include "ATacMapState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATacMapState)

void ATacMapState::AddCurrentPositionInMap(unsigned short* pixels)
{
}

void ATacMapState::AddEvents(unsigned short* pixels)
{
}

void ATacMapState::InitMaterial()
{
}

void ATacMapState::SetYouAreHereFadeTime(float time)
{
    m_fYouAreHereFadeTime = time;
}

bool __stdcall ATacMapState::BeginSceneCallback(ATacMapState* state, Toshi::TRenderInterface* renderer,
                                                Toshi::TRenderInterface::BeginSceneEvent* event)
{
    return true;
}

void ATacMapState::AddBlack(unsigned int position)
{
    AddWhite(position, true);
}

void ATacMapState::SetGotoEnabled(bool enabled)
{
    m_bGotoEnabled = enabled;
    UpdateContextButtons();
}
