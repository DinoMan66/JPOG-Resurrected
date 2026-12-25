// The default constructors of the two PGUICore base widgets, PGUIPanel and PGUIDialog. The original calls them out of
// line from its derived widgets' constructors (splits, menu bar, owner draw, menu dialog), so they are kept apart from
// PGUIConstructors.cpp, where they would be inlined into those (MATCHING_NOTES "TU-split rule").
#define PGUICORE_EXPORTS
#include "PGUIPanel.h"
#include "PGUIDialog.h"
#include "TGUIWidgetInfo.h"

PGUIPanel::PGUIPanel()
{
    m_pWidgetInfo = ms_widget_info;
}

PGUIDialog::PGUIDialog()
{
    m_bUnkA4 = false;
    m_pWidgetInfo = ms_widget_info;
}
