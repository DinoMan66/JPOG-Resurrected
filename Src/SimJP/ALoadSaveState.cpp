// ALoadSaveState: the load and save screen.
#include "ALoadSaveState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ALoadSaveState)

void ALoadSaveState::UpdateInfoPanel(const Toshi::TLString& text)
{
}

int ALoadSaveState::RefreshGameList()
{
    return 0;
}

void ALoadSaveState::ClearMode(unsigned int mode)
{
    m_uiMode &= ~mode;
}

void ALoadSaveState::SetMode(unsigned int mode)
{
    m_uiMode |= mode;
}

unsigned int ALoadSaveState::GetMode()
{
    return m_uiMode;
}
