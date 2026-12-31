// PGUIStackLayout: puts the children one after the other.
#define PGUICORE_EXPORTS
#include "PGUIStackLayout.h"
#include "TGUIWidget.h"

typedef Toshi::TNodeList<Toshi::TGUIWidget>::Iterator ChildIterator;

// Children without a size yet share what is left along the flow; the first pass lays them out and the second one measures
// again. Without such children the rest goes to those that grow.
void PGUIStackLayout::DoPack(Toshi::TGUIWidget* widget) const
{
    if (widget->GetChildCount() == 0) {
        return;
    }
    int left;
    int right;
    int top;
    int bottom;
    widget->GetMargins(left, right, top, bottom);
    int widgetWidth = widget->GetWidth();
    int widgetHeight = widget->GetHeight();
    int maxWidth = 0;
    int maxHeight = 0;
    int totalWidth = 0;
    int totalHeight = 0;
    int stretchWidth = 0;
    int stretchHeight = 0;
    int stretchCount = 0;
    int count = 0;
    int invalidCount = 0;
    int childCount = widget->GetChildCount();
    bool sameSize = (GetForceSameWidth() && m_eFlowDirection == 0) || (GetForceSameHeight() && m_eFlowDirection == 1);
    int extraWidth = 0;
    int extraHeight = 0;
    int interiorWidth;
    int interiorHeight;
    int freeWidth;
    int freeHeight;
    for (int pass = 1; pass <= 2; pass++) {
        CalculateLayoutSizes(widget, sameSize, maxWidth, maxHeight, totalWidth, totalHeight, stretchWidth, stretchHeight, stretchCount, count, invalidCount);
        widget->GetInteriorSize(interiorWidth, interiorHeight);
        if (interiorWidth < 0) {
            interiorWidth = 0;
        }
        if (interiorHeight < 0) {
            interiorHeight = 0;
        }
        if (m_eFlowDirection == 0) {
            interiorWidth -= (childCount - 1) * GetPadX();
        } else {
            interiorHeight -= (childCount - 1) * GetPadY();
        }
        int share = 0;
        freeWidth = interiorWidth - totalWidth - stretchWidth;
        freeHeight = interiorHeight - totalHeight - stretchHeight;
        if (m_eFlowDirection == 0) {
            if (interiorWidth >= totalWidth) {
                if (invalidCount > 0 && freeWidth > 0) {
                    share = freeWidth / invalidCount;
                    freeWidth = 0;
                } else if (GetFillHorizontal() == true && freeWidth != 0 && stretchCount > 0) {
                    extraWidth = freeWidth / stretchCount;
                    freeWidth = 0;
                }
            }
            if (GetForceSameWidth()) {
                maxWidth = interiorWidth / count;
            }
        } else {
            if (interiorHeight >= totalHeight) {
                if (invalidCount > 0 && freeHeight > 0) {
                    share = freeHeight / invalidCount;
                    freeHeight = 0;
                } else if (GetFillVertical() == true && freeHeight != 0 && stretchCount > 0) {
                    extraHeight = freeHeight / stretchCount;
                    freeHeight = 0;
                }
            }
            if (GetForceSameHeight()) {
                maxHeight = interiorWidth / count;      // the original divides the width here too
            }
        }
        if (invalidCount == 0) {
            break;
        }

        for (ChildIterator invalid(widget->GetChildren().Begin()); invalid != widget->GetChildren().End(); ++invalid) {
            if (invalid->GetPlaceMode() != Toshi::TGUIWidget::PLACE_MODE_0 && !invalid->IsLayoutValid()) {
                if (m_eFlowDirection == 0 && invalid->GetSizeModeHoriz() != Toshi::TGUIWidget::SIZE_MODE_0) {
                    invalid->Layout(share, interiorHeight);
                }
                if (m_eFlowDirection == 1 && invalid->GetSizeModeVert() != Toshi::TGUIWidget::SIZE_MODE_0) {
                    invalid->Layout(interiorWidth, share);
                }
            }
        }
        int layoutWidth;
        int layoutHeight;
        DoLayout(widget, layoutWidth, layoutHeight);
        if (widget->GetSizeModeHoriz() != Toshi::TGUIWidget::SIZE_MODE_0) {
            widget->SetWidth(layoutWidth);
        }
        if (widget->GetSizeModeVert() != Toshi::TGUIWidget::SIZE_MODE_0) {
            widget->SetHeight(layoutHeight);
        }
    }

    int x = 0;
    int y = 0;
    if (m_eFlowDirection == 0) {
        if (m_eJustifyHoriz == 0) {
            x = left;
        } else if (m_eJustifyHoriz == 2) {
            x = freeWidth > 0 ? left + freeWidth : left;
        } else {
            x = freeWidth > 0 ? left + freeWidth / 2 : left;
        }
    } else {
        if (m_eJustifyVert == 0) {
            y = top;
        } else if (m_eJustifyVert == 2) {
            y = freeHeight > 0 ? top + freeHeight : top;
        } else {
            y = freeHeight > 0 ? top + freeHeight / 2 : top;
        }
    }

    for (ChildIterator child(widget->GetChildren().Begin()); child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            child->Pack();
            continue;
        }
        int width = child->GetWidth();
        int height = child->GetHeight();
        bool growsHoriz = child->GetSizeModeHoriz() == Toshi::TGUIWidget::SIZE_MODE_2;
        bool growsVert = child->GetSizeModeVert() == Toshi::TGUIWidget::SIZE_MODE_2;
        if (m_eFlowDirection == 0) {
            if (growsHoriz) {
                if (GetForceSameWidth()) {
                    width = maxWidth;
                } else {
                    width += extraWidth;
                }
            }
            if (growsVert) {
                if (GetForceSameHeight()) {
                    height = maxHeight;
                } else {
                    height = interiorHeight;
                }
            }
            if (m_eJustifyVert == 0) {
                y = top;
            } else if (m_eJustifyVert == 2) {
                y = widgetHeight - bottom - height;
            } else {
                y = top + (interiorHeight - height) / 2;
            }
        } else {
            if (growsVert) {
                if (GetForceSameHeight()) {
                    height = maxHeight;
                } else {
                    height += extraHeight;
                }
            }
            if (growsHoriz) {
                if (GetForceSameWidth()) {
                    width = maxWidth;
                } else {
                    width = interiorWidth;
                }
            }
            if (m_eJustifyHoriz == 0) {
                x = left;
            } else if (m_eJustifyHoriz == 2) {
                x = widgetWidth - right - width;
            } else {
                x = left + (interiorWidth - width) / 2;
            }
        }
        if (child->GetSizeModeHoriz() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetWidth(width);
        }
        if (child->GetSizeModeVert() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetHeight(height);
        }
        child->SetPosition(x, y);
        child->Pack();
        if (m_eFlowDirection == 0) {
            x += GetPadX() + width;
        } else {
            y += GetPadY() + height;
        }
    }
}
