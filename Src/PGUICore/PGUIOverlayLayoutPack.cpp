// PGUIOverlayLayout::DoPack: puts all children of a widget on top of each other.
#define PGUICORE_EXPORTS
#include "PGUIOverlayLayout.h"
#include "TGUIWidget.h"
#include "TMath.h"

void PGUIOverlayLayout::DoPack(Toshi::TGUIWidget* widget) const
{
    if (widget->GetChildCount() == 0) {
        return;
    }
    int marginLeft;
    int marginRight;
    int marginTop;
    int marginBottom;
    widget->GetMargins(marginLeft, marginRight, marginTop, marginBottom);
    int widgetWidth = widget->GetWidth();
    int widgetHeight = widget->GetHeight();
    int interiorWidth;
    int interiorHeight;
    widget->GetInteriorSize(interiorWidth, interiorHeight);
    int maxWidth = 0;
    int maxHeight = 0;
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator child(widget->GetChildren().Begin());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator childEnd(widget->GetChildren().End());
    for (; child != childEnd; ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            child->Pack();
        } else {
            int childWidth = child->GetWidth();
            int childHeight = child->GetHeight();
            maxWidth = Toshi::TMath::Max(childWidth, maxWidth);
            maxHeight = Toshi::TMath::Max(childHeight, maxHeight);
        }
    }

    for (child = widget->GetChildren().Begin(); child != childEnd; ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            child->Pack();
        } else {
            int width = child->GetWidth();
            int height = child->GetHeight();
            bool stretchHoriz = child->GetSizeModeHoriz() == 2;
            bool stretchVert = child->GetSizeModeVert() == 2;
            if (stretchVert) {
                if (m_bForceSameHeight) {
                    height = maxHeight;
                } else if (m_bFillVertical) {
                    height = interiorHeight;
                } else if (height > interiorHeight) {
                    height = interiorHeight;
                }
            }
            int y;
            if (m_eJustifyVert == 0) {
                y = marginTop;
            } else if (m_eJustifyVert == 2) {
                y = widgetHeight - marginBottom - height;
            } else {
                y = (interiorHeight - height) / 2 + marginTop;
            }
            if (stretchHoriz) {
                if (m_bForceSameWidth) {
                    width = maxWidth;
                } else if (m_bFillHorizontal) {
                    width = interiorWidth;
                } else if (width > interiorWidth) {
                    width = interiorWidth;
                }
            }
            int x;
            if (m_eJustifyHoriz == 0) {
                x = marginLeft;
            } else if (m_eJustifyHoriz == 2) {
                x = widgetWidth - marginRight - width;
            } else {
                x = (interiorWidth - width) / 2 + marginLeft;
            }
            if (child->GetSizeModeHoriz() == 2) {
                child->SetWidth(width);
            }
            if (child->GetSizeModeVert() == 2) {
                child->SetHeight(height);
            }
            child->SetPosition(x, y);
            child->Pack();
        }
    }
}
