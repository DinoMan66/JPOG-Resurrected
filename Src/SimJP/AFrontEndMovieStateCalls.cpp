// AFrontEndMovieState: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AFrontEndMovieState.h"
#include "TNewDelete.h"
#include "PGUIDialog.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFrontEndMovieState)

void AFrontEndMovieState::Render()
{
}

void AFrontEndMovieState::OnInsertion()
{
    AFrontEndDialogState::OnInsertion();
    m_pDialog->SetPosition(0, 0);
    m_oHUDState.ClearBackgroundPicture();
}
