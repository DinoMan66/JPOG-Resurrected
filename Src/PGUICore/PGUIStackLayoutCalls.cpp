// PGUIStackLayout: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#include "PGUIStackLayout.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUILayoutInfo.h"
#include "TGUIPropertySpec.h"
#include "TGUIWidget.h"
#include "TMath.h"

PGUIStackLayout::~PGUIStackLayout()
{
}

void PGUIStackLayout::CalculateLayoutSizes(Toshi::TGUIWidget* widget, bool sameSize, int& maxWidth, int& maxHeight, int& totalWidth, int& totalHeight,
                                           int& stretchWidth, int& stretchHeight, int& stretchCount, int& count, int& invalidCount) const
{
    maxWidth = 0;
    maxHeight = 0;
    totalWidth = 0;
    totalHeight = 0;
    stretchWidth = 0;
    stretchHeight = 0;
    stretchCount = 0;
    count = 0;
    invalidCount = 0;
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator child(widget->GetChildren().Begin());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator childEnd(widget->GetChildren().End());
    for (; child != childEnd; ++child) {
        if (child->GetPlaceMode() != Toshi::TGUIWidget::PLACE_MODE_0) {
            count++;
            int childWidth = child->GetWidth();
            int childHeight = child->GetHeight();
            bool stretchHoriz = child->GetSizeModeHoriz() == 2;
            bool stretchVert = child->GetSizeModeVert() == 2;
            if (!child->IsLayoutValid()) {
                invalidCount++;
            }
            maxWidth = Toshi::TMath::Max(childWidth, maxWidth);
            maxHeight = Toshi::TMath::Max(childHeight, maxHeight);
            if (!sameSize) {
                if (m_eFlowDirection == 0) {
                    if (stretchHoriz) {
                        stretchWidth += childWidth;
                        stretchCount++;
                    } else {
                        totalWidth += childWidth;
                    }
                } else {
                    if (stretchVert) {
                        stretchHeight += childHeight;
                        stretchCount++;
                    } else {
                        totalHeight += childHeight;
                    }
                }
            }
        }
    }
    if (sameSize) {
        if (m_eFlowDirection == 0) {
            totalWidth = count * maxWidth;
        } else {
            totalHeight = count * maxHeight;
        }
    }
}
