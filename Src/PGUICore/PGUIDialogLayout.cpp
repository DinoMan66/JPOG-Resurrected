// PGUIDialog: the size of the dialog, and the release of the button that moves it.
#define PGUICORE_EXPORTS
#include "PGUIDialog.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

void PGUIDialog::Layout(short width, short height)
{
    SetLayoutValid(true);
    LayoutChildren(width, height);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = GetWidth();
    int layoutHeight = GetHeight();
    if (GetStyle() != 0) {
        int componentWidth = 0;
        int componentHeight = 0;
        bool fits;
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), componentWidth, componentHeight, width, height, fits)) {
            layoutWidth = Max(layoutWidth, componentWidth);
            layoutHeight = Max(layoutHeight, componentHeight);
        }
    }
    if (GetSizeModeHoriz() != 0) {
        SetWidth(layoutWidth);
    }
    if (GetSizeModeVert() != 0) {
        SetHeight(layoutHeight);
    }
}

bool PGUIDialog::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if ((doodad & 0x4000) && m_bUnkA4) {
        m_bUnkA4 = false;
        GetScreen();
        return true;
    }
    return TGUIWidget::OnButtonPress(event, doodad);
}
