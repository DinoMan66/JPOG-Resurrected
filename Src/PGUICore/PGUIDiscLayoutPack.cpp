// PGUIDiscLayout: the places of the children on the disc.
#define PGUICORE_EXPORTS
#include <math.h>
#include "PGUIDiscLayout.h"
#include "TGUIRectangle.h"
#include "TGUIWidget.h"
#include "TMath.h"

typedef Toshi::TNodeList<Toshi::TGUIWidget>::Iterator ChildIterator;

// Puts each child with its middle on the ellipse, one step of the angle after the other
void PGUIDiscLayout::DoPack(Toshi::TGUIWidget* widget) const
{
    if (widget->GetChildCount() == 0) {
        return;
    }
    int left;
    int right;
    int top;
    int bottom;
    widget->GetMargins(left, right, top, bottom);
    int interiorWidth;
    int interiorHeight;
    widget->GetInteriorSize(interiorWidth, interiorHeight);

    int maxWidth = 0;
    int maxHeight = 0;
    int count = 0;
    Toshi::TGUIRectangle box;
    CalculateLayoutSizes(widget, box, maxWidth, maxHeight, count);

    // The original measures the children a second time here, and goes on counting where the call above stopped
    ChildIterator child(widget->GetChildren().Begin());
    for (; child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() != Toshi::TGUIWidget::PLACE_MODE_0) {
            maxWidth = Toshi::TMath::Max(child->GetWidth(), maxWidth);
            maxHeight = Toshi::TMath::Max(child->GetHeight(), maxHeight);
            count++;
            if (m_iSlotCount > 0 && count > m_iSlotCount) {
                break;
            }
        }
    }

    float centreX = (float)-box.GetX();
    float centreY = (float)-box.GetY();
    float step;
    if (m_iSlotCount > 0) {
        step = Toshi::TMath::TWO_PI / m_iSlotCount;
    } else {
        step = Toshi::TMath::TWO_PI / count;
    }
    if (m_eFlowDirection == 1) {
        step = -step;
    }

    int index = 0;
    for (child = widget->GetChildren().Begin(); child != widget->GetChildren().End(); ++child) {
        if (child->GetPlaceMode() == Toshi::TGUIWidget::PLACE_MODE_0) {
            child->Pack();
            continue;
        }
        int width = child->GetWidth();
        int height = child->GetHeight();
        bool growsHoriz = child->GetSizeModeHoriz() == Toshi::TGUIWidget::SIZE_MODE_2;
        bool growsVert = child->GetSizeModeVert() == Toshi::TGUIWidget::SIZE_MODE_2;
        if (growsHoriz) {
            if (m_bForceSameWidth) {
                width = maxWidth;
            } else if (width > interiorWidth) {
                width = interiorWidth;
            }
        }
        if (growsVert) {
            if (m_bForceSameHeight) {
                height = maxHeight;
            } else if (height > interiorHeight) {
                height = interiorHeight;
            }
        }
        float angle = index * step + m_fOffsetAngle;
        float x = centreX + cos(angle) * m_fRadiusX - width * 0.5f;
        float y = centreY + sin(angle) * m_fRadiusY - height * 0.5f;
        if (child->GetSizeModeHoriz() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetWidth(width);
        }
        if (child->GetSizeModeVert() == Toshi::TGUIWidget::SIZE_MODE_2) {
            child->SetHeight(height);
        }
        child->SetPosition((int)x, (int)y);
        child->Pack();
        index++;
    }
}
