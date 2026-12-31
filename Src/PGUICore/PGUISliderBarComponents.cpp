// PGUISliderBar: the places of its components. The buttons at both ends are 4 and 5, the track is 1, its parts before and
// after the knob are 2 and 3, and the knob is 6.
#define PGUICORE_EXPORTS
#include "PGUISliderBar.h"
#include "TGUIComponentCache.h"
#include "TGUIStyle.h"
#include "TMath.h"

// Moves the knob and the ends of the track beside it to the current value
void PGUISliderBar::UpdateKnob()
{
    if (GetStyle() == 0) {
        return;
    }
    SetState(STATE_CAN_DECREMENT, m_fCurrentValue > m_fMinimumValue);
    SetState(STATE_CAN_INCREMENT, m_fCurrentValue < m_fMaximumValue);

    int width = GetWidth();
    int height = GetHeight();
    int buttonWidth = 0;
    int buttonHeight = 0;
    int start = 0;
    int end = m_iOrientation == 0 ? width : height;
    int knobWidth = 0;
    int knobHeight = 0;
    GetStyle()->GetComponentPreferredSize(6, GetParameterValues(), knobWidth, knobHeight);

    switch (m_iOrientation) {
    case 0: {
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), buttonWidth, buttonHeight)) {
            start = buttonWidth;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), buttonWidth, buttonHeight)) {
            end = width - buttonWidth;
        }
        int position = (int)((end - start - knobWidth) / (m_fMaximumValue - m_fMinimumValue) * (m_fCurrentValue - m_fMinimumValue)) + (knobWidth / 2 + start);
        GetComponentCaches()[2].ModifyBBox().m_iWidth = position - start;
        GetComponentCaches()[3].ModifyBBox().m_iWidth = end - position;
        GetComponentCaches()[3].ModifyBBox().m_iX = position;
        GetComponentCaches()[6].ModifyBBox().m_iX = position - knobWidth / 2;
        break;
    }
    case 1: {
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), buttonWidth, buttonHeight)) {
            start = buttonHeight;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), buttonWidth, buttonHeight)) {
            end = height - buttonHeight;
        }
        int position = end - knobHeight / 2 - (int)((end - start - knobHeight) / (m_fMaximumValue - m_fMinimumValue) * (m_fCurrentValue - m_fMinimumValue));
        GetComponentCaches()[3].ModifyBBox().m_iHeight = position - start;
        GetComponentCaches()[2].ModifyBBox().m_iHeight = end - position;
        GetComponentCaches()[2].ModifyBBox().m_iY = position;
        GetComponentCaches()[6].ModifyBBox().m_iY = position - knobHeight / 2;
        break;
    }
    }
}

void PGUISliderBar::PackComponents()
{
    if (GetStyle() == 0) {
        return;
    }
    int width = GetWidth();
    int height = GetHeight();
    int buttonWidth = 0;
    int buttonHeight = 0;
    int start = 0;
    int end = m_iOrientation == 0 ? width : height;
    int knobWidth = 0;
    int knobHeight = 0;
    GetStyle()->GetComponentPreferredSize(6, GetParameterValues(), knobWidth, knobHeight);

    switch (m_iOrientation) {
    case 0: {
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), buttonWidth, buttonHeight)) {
            SetComponentBBox(4, 0, 0, buttonWidth, height);
            start = buttonWidth;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), buttonWidth, buttonHeight)) {
            SetComponentBBox(5, width - buttonWidth, 0, buttonWidth, height);
            end = width - buttonWidth;
        }
        int position = (int)((end - start - knobWidth) / (m_fMaximumValue - m_fMinimumValue) * (m_fCurrentValue - m_fMinimumValue)) + (knobWidth / 2 + start);
        SetComponentBBox(1, start, 0, end - start, height);
        SetComponentBBox(0, 0, 0, width, height);
        SetComponentBBox(6, position - knobWidth / 2, (height - knobHeight) / 2, knobWidth, knobHeight);
        SetComponentBBox(2, start, 0, position - start, height);
        SetComponentBBox(3, position, 0, end - position, height);
        SetComponentBBox(11, 0, 0, width, height);
        break;
    }
    case 1: {
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), buttonWidth, buttonHeight)) {
            SetComponentBBox(4, (width - buttonWidth) / 2, height - buttonHeight, width, buttonHeight);
            end = height - buttonHeight;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), buttonWidth, buttonHeight)) {
            SetComponentBBox(5, (width - buttonWidth) / 2, 0, width, buttonHeight);
            start = buttonHeight;
        }
        int position = end - knobHeight / 2 - (int)((end - start - knobHeight) / (m_fMaximumValue - m_fMinimumValue) * (m_fCurrentValue - m_fMinimumValue));
        SetComponentBBox(1, 0, start, width, end - start);
        SetComponentBBox(0, 0, 0, width, height);
        SetComponentBBox(6, (width - knobWidth) / 2, position - knobHeight / 2, knobWidth, knobHeight);
        SetComponentBBox(2, 0, position, width, end - position);
        SetComponentBBox(3, 0, start, width, position - start);
        SetComponentBBox(11, 0, 0, width, height);
        break;
    }
    }
}

// The size that the components need: the buttons and the track one after the other, everything else around them. The track
// has to leave room for the knob to move.
void PGUISliderBar::LayoutComponents(int& width, int& height)
{
    if (GetStyle() == 0) {
        width = 0;
        height = 0;
        return;
    }
    int totalWidth = 0;
    int totalHeight = 0;
    int componentWidth = 0;
    int componentHeight = 0;
    if (m_iOrientation == 0) {
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth += Toshi::TMath::Max(0, componentWidth);
        }
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth += componentWidth;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth += componentWidth;
        }
        if (GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
        }
        if (GetStyle()->GetComponentPreferredSize(11, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
        }
        if (GetStyle()->GetComponentPreferredSize(6, GetParameterValues(), componentWidth, componentHeight)) {
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth * 3);
        }
    } else {
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight += Toshi::TMath::Max(0, componentHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(4, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight += componentHeight;
        }
        if (GetStyle()->GetComponentPreferredSize(5, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight += componentHeight;
        }
        if (GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(11, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(6, GetParameterValues(), componentWidth, componentHeight)) {
            totalWidth = Toshi::TMath::Max(totalWidth, componentWidth);
            totalHeight = Toshi::TMath::Max(totalHeight, componentHeight * 3);
        }
    }
    width = totalWidth;
    height = totalHeight;
}
