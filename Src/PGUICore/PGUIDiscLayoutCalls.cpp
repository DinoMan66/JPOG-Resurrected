// PGUIDiscLayout: a function that calls another function of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#include "PGUIDiscLayout.h"
#include "TGUIRectangle.h"
#include "TGUIWidget.h"

// The size the widget needs for its children, nothing without children
void PGUIDiscLayout::DoLayout(Toshi::TGUIWidget* widget, int& width, int& height) const
{
    if (widget->GetChildCount() == 0) {
        width = 0;
        height = 0;
        return;
    }
    Toshi::TGUIRectangle box;
    int maxWidth = 0;
    int maxHeight = 0;
    int count = 0;
    CalculateLayoutSizes(widget, box, maxWidth, maxHeight, count);
    width = box.GetWidth();
    height = box.GetHeight();
}
