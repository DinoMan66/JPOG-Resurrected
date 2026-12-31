// PGUIDiscLayout: the box around the disc.
#define PGUICORE_EXPORTS
#include <math.h>
#include "PGUIDiscLayout.h"
#include "TGUIRectangle.h"
#include "TGUIWidget.h"
#include "TMath.h"

typedef Toshi::TNodeList<Toshi::TGUIWidget>::Iterator ChildIterator;

// The box is relative to the middle of the disc. Slots without a child count when the disc keeps its full size.
void PGUIDiscLayout::CalculateLayoutSizes(Toshi::TGUIWidget* widget, Toshi::TGUIRectangle& box, int& widest, int& highest, int& childCount) const
{
    int left;
    int right;
    int top;
    int bottom;
    widget->GetMargins(left, right, top, bottom);

    int maxWidth = 0;
    int maxHeight = 0;
    int count = 0;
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

    float step;
    if (m_iSlotCount > 0) {
        step = Toshi::TMath::TWO_PI / m_iSlotCount;
    } else {
        step = Toshi::TMath::TWO_PI / count;
    }
    if (m_eFlowDirection == 1) {
        step = -step;
    }

    float minX = Toshi::TMath::MAXFLOAT;
    float maxX = -Toshi::TMath::MAXFLOAT;
    float minY = Toshi::TMath::MAXFLOAT;
    float maxY = -Toshi::TMath::MAXFLOAT;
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
        if (growsHoriz && m_bForceSameWidth) {
            width = maxWidth;
        }
        if (growsVert && m_bForceSameHeight) {
            height = maxHeight;
        }
        float angle = index * step + m_fOffsetAngle;
        float x = cos(angle) * m_fRadiusX;
        float y = sin(angle) * m_fRadiusY;
        minX = Toshi::TMath::Min(minX, x - width * 0.5f);
        maxX = Toshi::TMath::Max(maxX, x + width * 0.5f);
        minY = Toshi::TMath::Min(minY, y - height * 0.5f);
        maxY = Toshi::TMath::Max(maxY, y + height * 0.5f);
        index++;
    }
    for (; index < m_iSlotCount; index++) {
        float angle = index * step + m_fOffsetAngle;
        float x = cos(angle) * m_fRadiusX;
        float y = sin(angle) * m_fRadiusY;
        if (m_bFullWidth) {
            minX = Toshi::TMath::Min(minX, x - maxWidth * 0.5f);
            maxX = Toshi::TMath::Max(maxX, x + maxWidth * 0.5f);
        }
        if (m_bFullHeight) {
            minY = Toshi::TMath::Min(minY, y - maxHeight * 0.5f);
            maxY = Toshi::TMath::Max(maxY, y + maxHeight * 0.5f);
        }
    }

    box = Toshi::TGUIRectangle((int)minX - left, (int)minY - top, (int)(maxX - minX) + left + right, (int)(maxY - minY) + top + bottom);
    widest = maxWidth;
    highest = maxHeight;
    childCount = count;
}
