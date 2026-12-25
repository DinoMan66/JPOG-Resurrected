// ALoadSaveStateWin: construction.
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "PGUIDialog.h"

ALoadSaveStateWin::ALoadSaveStateWin()
    : m_unkD0(0)
{
}

void ALoadSaveStateWin::OnDeactivate()
{
    m_pDialog->SetVisible(false);
    ALoadSaveState::OnDeactivate();
}
