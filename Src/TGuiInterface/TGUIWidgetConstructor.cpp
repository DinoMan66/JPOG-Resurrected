// TGUIWidget: the constructor. A new widget is empty, visible and enabled.
#define TGUIINTERFACE_EXPORTS
#include "TGUIWidget.h"

namespace Toshi {

TGUIWidget::TGUIWidget()
    : m_oInputEmitter(this), m_oPaintEmitter(this), m_pInterface(0), m_pStyle(0), m_ucParameterCount(0), m_pParameters(0), m_pWidgetInfo(0),
      m_pComponentCaches(0), m_pLayoutManager(0), m_pParent(0), m_sX(0), m_sY(0), m_sWidth(0), m_sHeight(0),
      m_eSizeModeHoriz(static_cast<SizeMode>(2)), m_eSizeModeVert(static_cast<SizeMode>(2)), m_ePlaceMode(static_cast<PlaceMode>(1)),
      m_fAnimSync(0.0f), m_bValidated(false), m_bLayoutValid(false), m_uiState(5)
{
}

} // namespace Toshi
