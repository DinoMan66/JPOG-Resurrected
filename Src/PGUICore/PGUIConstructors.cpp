// The default constructors of the PGUICore widgets and the overlay layout. They live in their own file so that
// CreateObject/CreateObjectInPlace call them out of line, as the original does (MATCHING_NOTES "TU-split rule").
// Each widget's constructor points m_pWidgetInfo at its own class's ms_widget_info (the exported statics read by each one).
#define PGUICORE_EXPORTS
#include "PGUILabel.h"
#include "PGUIListItem.h"
#include "PGUIPanel.h"
#include "PGUIPushButton.h"
#include "PGUIToggleButton.h"
#include "PGUIDialog.h"
#include "PGUIMenuDialog.h"
#include "PGUIDiscMenuDialog.h"
#include "PGUIMenuBar.h"
#include "PGUIHorizontalSplit.h"
#include "PGUIVerticalSplit.h"
#include "PGUIOwnerDraw.h"
#include "PGUISliderBar.h"
#include "PGUIOverlayLayout.h"
#include "PGUIMenuTree.h"
#include "TGUIWidgetInfo.h"
#include "TGUILayoutInfo.h"

PGUILabel::PGUILabel()
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIListItem::PGUIListItem()
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIPushButton::PGUIPushButton()
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIToggleButton::PGUIToggleButton()
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIMenuDialog::PGUIMenuDialog()
    : m_pMenuTree(0), m_pRootItem(0), m_pSelectedItem(0), m_pSelectedButton(0), m_pMenuPanel(0), m_unkC4(0), m_unkC8(0), m_unkCC(0),
      m_eDisplayLevel(static_cast<PGUIMenuTreeItemStyle::DisplayLevel>(1)),     // the enum's names are not known yet
      m_oButtonListeners(this, OnButtonAction)
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIDiscMenuDialog::PGUIDiscMenuDialog()
{
    m_unkF4 = 0;
    m_pWidgetInfo = ms_widget_info;
}

PGUIMenuBar::PGUIMenuBar()
    : m_pMenuTree(0), m_pRootItem(0), m_pSelectedItem(0), m_pSelectedButton(0), m_oButtonListeners(this, OnButtonAction)
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIHorizontalSplit::PGUIHorizontalSplit()
{
    m_fStretchTop = 0.0f;
    m_fStretchBottom = 0.0f;
    m_pWidgetInfo = ms_widget_info;
}

PGUIVerticalSplit::PGUIVerticalSplit()
{
    m_fStretchLeft = 0.0f;
    m_fStretchRight = 0.0f;
    m_pWidgetInfo = ms_widget_info;
}

PGUIOwnerDraw::PGUIOwnerDraw()
{
    m_pCallBack = 0;
    m_pWidgetInfo = ms_widget_info;
}

PGUISliderBar::PGUISliderBar()
    : m_oValueChangeEmitter(this)
{
    m_unk98 = 0;
    m_unk9C = 0;
    m_fMinimumValue = 0.0f;
    m_fMaximumValue = 10.0f;
    m_fCurrentValue = 5.0f;
    m_fStepValue = 1.0f;
    m_iOrientation = 0;
    m_pWidgetInfo = ms_widget_info;
}

PGUIOverlayLayout::PGUIOverlayLayout()
{
    m_bForceSameWidth = false;
    m_bForceSameHeight = false;
    m_bFillHorizontal = true;
    m_bFillVertical = true;
    m_eJustifyHoriz = (Alignment)0;
    m_eJustifyVert = (Alignment)0;
    m_pLayoutInfo = ms_layout_info;
}
