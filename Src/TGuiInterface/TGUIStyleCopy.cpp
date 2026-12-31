// TGUIStyle: the copy constructor. The copy gets parameters, fixed properties and components of its own.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PPropertyValue.h"
#include "TGUIPairNode.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TGUIStyleRootComponent.h"
#include "TGUIStyleState.h"
#include "TGUIWidgetInfo.h"

namespace Toshi {

TGUIStyle::TGUIStyle(const TGUIStyle& other)
    : TGUIDeserialisable(other), m_pInterface(other.m_pInterface), m_pRootComponents(0), m_pWidgetInfo(other.m_pWidgetInfo), m_oName(other.m_oName), m_ucParameterCount(0),
      m_pParameterInfos(0), m_sMarginTop(other.m_sMarginTop), m_sMarginBottom(other.m_sMarginBottom), m_sMarginLeft(other.m_sMarginLeft),
      m_sMarginRight(other.m_sMarginRight)
{
    m_ucParameterCount = other.m_ucParameterCount;
    m_pParameterInfos = new TGUIStyleParameterInfo[m_ucParameterCount];
    int i;
    for (i = 0; i < m_ucParameterCount; i++) {
        m_pParameterInfos[i] = other.m_pParameterInfos[i];
    }
    for (TNodeList<TGUIPairNode<TPCString, PPropertyValue> >::Iterator it = other.m_oFixedProperties.Begin(); it != other.m_oFixedProperties.End(); ++it) {
        m_oFixedProperties.InsertTail(new TGUIPairNode<TPCString, PPropertyValue>(it->m_oKey, it->m_oValue));
    }
    m_pRootComponents = new TGUIStyleRootComponent[m_pWidgetInfo->GetComponentCount()];
    for (i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
        m_pRootComponents[i] = other.m_pRootComponents[i];
    }
}

} // namespace Toshi
