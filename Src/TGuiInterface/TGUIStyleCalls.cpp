// TGUIStyle: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TGUIWidget.h"
#include "PPropertyValue.h"

namespace Toshi {


// Two styles are compatible when they belong to the same widget class and their parameters agree
bool TGUIStyle::IsCompatibleWith(TGUIStyle* style)
{
    if (m_pWidgetInfo != style->m_pWidgetInfo) {
        return false;
    }
    if (m_ucParameterCount == style->m_ucParameterCount) {
        for (int i = 0; i < m_ucParameterCount; i++) {
            const TGUIStyleParameterInfo* mine = GetParameterInfo(i);
            const TGUIStyleParameterInfo* theirs = style->GetParameterInfo(i);
            if (mine->m_oName != theirs->m_oName) {
                return false;
            }
            if (mine->m_pType != PPropertyValue::TYPE_UNDEF && theirs->m_pType != PPropertyValue::TYPE_UNDEF
                && mine->m_pType != theirs->m_pType) {
                return false;
            }
        }
        return true;
    }
    return false;
}

TGUIComponent* TGUIStyle::CreateComponent(const TPCString& name, const TPCString& className, TGUIStateRule rule)
{
    int index = m_pWidgetInfo->GetComponentIndex(name);
    return CreateComponent(index, className, rule);
}

TGUIWidget* TGUIStyle::CreateWidget()
{
    TGUIWidget* widget = static_cast<TGUIWidget*>(m_pWidgetInfo->GetTClass()->CreateObject());
    widget->Create(GetInterface(), this, TPCString());
    return widget;
}

} // namespace Toshi
