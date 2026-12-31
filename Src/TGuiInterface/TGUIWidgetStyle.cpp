// TGUIWidget: the style of a widget, with the parameter values and component caches that belong to it.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIWidget.h"
#include "TGUIMemory.h"
#include "TGUIArrayMemory.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIComponentCache.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TGUIWidgetInfo.h"
#include "TMath.h"

namespace Toshi {

// Without a style the widget has no parameters and no component caches
void TGUIWidget::SetStyle(TGUIStyle* style)
{
    InvalidateComponentCache(false);
    if (style != 0) {
        if (m_pStyle == 0) {
            m_pStyle = style;
            if (m_pParameters != 0) {
                TGUIDeleteArray(m_pParameters);
            }
            m_ucParameterCount = m_pStyle->GetParameterCount();
            if (m_pStyle->GetParameterCount() == 0) {
                m_pParameters = 0;
            } else {
                m_pParameters = TGUINewArray<PPropertyValue>(m_pStyle->GetParameterCount());
                InitParameters(0, m_pStyle->GetParameterCount());
            }
            if (m_pComponentCaches != 0) {
                TGUIDeleteArray(m_pComponentCaches);
            }
            m_pComponentCaches = TGUINewArray<TGUIComponentCache>(m_pWidgetInfo->GetComponentCount());
            m_pStyle->ApplyFixedWidgetProperties(this);
        } else {
            InvalidateComponentCache(false);
            m_pStyle = style;
            style->ApplyFixedWidgetProperties(this);
        }
    } else {
        m_pStyle = 0;
        if (m_pParameters != 0) {
            TGUIDeleteArray(m_pParameters);
            m_pParameters = 0;
        }
        if (m_pComponentCaches != 0) {
            TGUIDeleteArray(m_pComponentCaches);
            m_pComponentCaches = 0;
        }
    }
}

// The style has other parameters now: the values that still fit are kept
void TGUIWidget::NotifyStyleChanged()
{
    unsigned char count = m_pStyle->GetParameterCount();
    if (count == 0) {
        if (m_pParameters != 0) {
            TGUIDeleteArray(m_pParameters);
        }
    } else if (m_ucParameterCount != count) {
        PPropertyValue* values = TGUINewArray<PPropertyValue>(count);
        int i;
        for (i = 0; i < TMath::Min(m_ucParameterCount, count); i++) {
            if (m_pParameters[i].CanBeType(m_pStyle->GetParameterInfo(i)->m_pType)) {
                values[i] = m_pParameters[i];
            } else {
                InitParameters(i, 1);
            }
        }
        TGUIDeleteArray(m_pParameters);
        m_ucParameterCount = count;
        m_pParameters = values;
        if (i < count) {
            InitParameters(i, count);
        }
    }
}

} // namespace Toshi
