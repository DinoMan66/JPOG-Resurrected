// PGUIHorizontalSplit: two widgets above each other with the splitter (part 1) between them.
#define PGUICORE_EXPORTS
#include "PGUIHorizontalSplit.h"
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

void PGUIHorizontalSplit::Layout(short width, short height)
{
    SetLayoutValid(true);
    TGUIWidget* top = GetChildren().Count() > 0 ? GetChildren().Head() : 0;
    TGUIWidget* bottom = GetChildren().Count() > 1 ? GetChildren().Head()->Next() : 0;
    int topWidth = 0;
    int bottomWidth = 0;
    int topHeight = 0;
    int bottomHeight = 0;
    if (top != 0) {
        top->Layout(width, -1);
        if (!top->IsLayoutValid()) {
            SetLayoutValid(false);
        } else {
            topWidth = top->GetWidth();
            topHeight = top->GetHeight();
        }
    }
    if (bottom != 0) {
        bottom->Layout(width, -1);
        if (!bottom->IsLayoutValid()) {
            SetLayoutValid(false);
        } else {
            bottomWidth = bottom->GetWidth();
            bottomHeight = bottom->GetHeight();
        }
    }
    if (!IsLayoutValid()) {
        if (GetSizeModeHoriz() != 0) {
            SetWidth(0);
        }
        if (GetSizeModeVert() != 0) {
            SetHeight(0);
        }
        return;
    }
    int splitterWidth = 0;
    int splitterHeight = 0;
    if (GetStyle() != 0) {
        GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), splitterWidth, splitterHeight);
    }
    int layoutWidth = Max(topWidth, bottomWidth);
    int layoutHeight = splitterHeight + topHeight + bottomHeight;
    if (top != 0) {
        top->SetWidth(layoutWidth);
        top->SetPosition(0, 0);
    }
    if (bottom != 0) {
        bottom->SetWidth(layoutWidth);
        bottom->SetPosition(0, topHeight + splitterHeight);
    }
    SetSize(layoutWidth, layoutHeight);
    if (GetStyle() != 0) {
        SetComponentBBox(0, 0, 0, layoutWidth, layoutHeight);
        SetComponentBBox(1, 0, topHeight, layoutWidth, splitterHeight);
    }
}
