// PGUIToggleButton: the size of its parts, and what a press does.
#define PGUICORE_EXPORTS
#include "PGUIToggleButton.h"
#include "TGUIActionEvent.h"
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

void PGUIToggleButton::Pack()
{
    if (GetStyle() != 0) {
        int leftWidth = 0;
        int rightWidth = 0;
        int height;
        GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), leftWidth, height);
        GetStyle()->GetComponentPreferredSize(3, GetParameterValues(), rightWidth, height);
        SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
        SetComponentBBox(1, leftWidth, 0, GetWidth() - (leftWidth + rightWidth), GetHeight());
        SetComponentBBox(2, 0, 0, leftWidth, GetHeight());
        SetComponentBBox(3, GetWidth() - rightWidth, 0, rightWidth, GetHeight());
    }
    SetValidated(true);
}

void PGUIToggleButton::Layout(short width, short height)
{
    SetLayoutValid(true);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = 0;
    int layoutHeight = 0;
    if (GetStyle() != 0) {
        int componentHeight = 0;
        GetStyle()->GetComponentPreferredSize(0, GetParameterValues(), layoutWidth, layoutHeight);
        int labelWidth = 0;
        int leftWidth = 0;
        int rightWidth = 0;
        if (GetStyle()->GetComponentPreferredSize(1, GetParameterValues(), labelWidth, componentHeight)) {
            layoutHeight = Max(componentHeight, layoutHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), leftWidth, componentHeight)) {
            layoutHeight = Max(componentHeight, layoutHeight);
        }
        if (GetStyle()->GetComponentPreferredSize(2, GetParameterValues(), rightWidth, componentHeight)) {
            layoutHeight = Max(componentHeight, layoutHeight);
        }
        layoutWidth = Max(layoutWidth, leftWidth + labelWidth + rightWidth);
    }
    if (GetSizeModeHoriz() != 0) {
        SetWidth(layoutWidth);
    }
    if (GetSizeModeVert() != 0) {
        SetHeight(layoutHeight);
    }
}

void PGUIToggleButton::DoButtonAction()
{
    SetState(STATE_TOGGLED, !IsState(STATE_TOGGLED));
    Toshi::TGUIActionEvent event;
    event.m_unk0 = 0;
    m_oActionEmitter.Throw(&event);
}
