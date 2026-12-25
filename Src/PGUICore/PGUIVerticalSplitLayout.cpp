// PGUIVerticalSplit: two widgets side by side with the splitter (part 1) between them.
#define PGUICORE_EXPORTS
#include "PGUIVerticalSplit.h"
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

void PGUIVerticalSplit::Layout(short width, short height)
{
    SetLayoutValid(true);
    TGUIWidget* left = GetChildren().Count() > 0 ? GetChildren().Head() : 0;
    TGUIWidget* right = GetChildren().Count() > 1 ? GetChildren().Head()->Next() : 0;
    int leftWidth = 0x40;
    int leftHeight = 0x40;
    int rightWidth = 0x40;
    int rightHeight = 0x40;
    if (left != 0) {
        left->Layout(width, height);
        leftWidth = left->GetWidth();
        leftHeight = left->GetHeight();
    }
    if (right != 0) {
        right->Layout(width, height);
        rightWidth = right->GetWidth();
        rightHeight = right->GetHeight();
    }
    int splitterWidth = 0;
    int splitterHeight = 0;
    if (GetStyle() != 0) {
        GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), splitterWidth, splitterHeight);
    }
    int layoutWidth = splitterWidth + leftWidth + rightWidth;
    int layoutHeight = Max(leftHeight, rightHeight);
    if (left != 0) {
        left->SetHeight(layoutHeight);
        left->SetPosition(0, 0);
    }
    if (right != 0) {
        right->SetHeight(layoutHeight);
        right->SetPosition(leftWidth + splitterWidth, 0);
    }
    SetSize(layoutWidth, layoutHeight);
    if (GetStyle() != 0) {
        SetComponentBBox(0, 0, 0, layoutWidth, layoutHeight);
        SetComponentBBox(1, leftWidth, 0, splitterWidth, layoutHeight);
    }
}
