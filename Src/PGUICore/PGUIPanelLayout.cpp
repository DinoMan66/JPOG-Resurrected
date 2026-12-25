// PGUIPanel: its size, at least that of its background.
#define PGUICORE_EXPORTS
#include "PGUIPanel.h"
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

void PGUIPanel::Layout(short width, short height)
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
        if (GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), componentWidth, componentHeight)) {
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
