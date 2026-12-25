// AFrontEndNewGameState: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "ASimJPTerrainPreview.h"
#include "AFrontEndNewGameState.h"
#include "TNewDelete.h"

bool __stdcall AFrontEndNewGameState::OnFocusChange(AFrontEndNewGameState* self, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* widget)
{
    self->m_bUnk64 = true;
    self->ShowTrees(true);
    return true;
}
