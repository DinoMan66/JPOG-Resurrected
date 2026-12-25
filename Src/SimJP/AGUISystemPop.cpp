// AGUISystem: taking the top dialog away.
#include "AGUISystem.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"
#include "TGUIWidget.h"

void AGUISystem::PopDialog()
{
    if (!m_oGameDialogs.IsEmpty())
    {
        m_oGameDialogs.Tail()->GetGUIDialog()->SetVisible(true);
    }
}
