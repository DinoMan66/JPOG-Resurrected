// TGUIWidget: the copy constructor, the destructor and reading the parameters.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TOSHI_LSTRING_DELETE_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIArrayMemory.h"
#include "TGUIComponentCache.h"
#include "TGUIInterface.h"
#include "TGUILayoutManager.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TGUITextureSection.h"
#include "TGUIWidget.h"
#include "TGUIWidgetAction.h"
#include "TGUIWidgetInfo.h"
#include "TSystem.h"

namespace Toshi {

// The copy has copies of the children and of the layout manager, and belongs to no parent
TGUIWidget::TGUIWidget(const TGUIWidget& other)
    : TGUIDeserialisable(other), m_oInputEmitter(this), m_oPaintEmitter(this), m_pInterface(other.m_pInterface), m_pStyle(0), m_ucParameterCount(other.m_ucParameterCount),
      m_pParameters(0), m_pWidgetInfo(other.m_pWidgetInfo), m_pComponentCaches(0), m_pLayoutManager(0), m_pParent(0), m_oName(other.m_oName),
      m_sX(other.m_sX), m_sY(other.m_sY), m_sWidth(other.m_sWidth), m_sHeight(other.m_sHeight), m_eSizeModeHoriz(other.m_eSizeModeHoriz),
      m_eSizeModeVert(other.m_eSizeModeVert), m_ePlaceMode(other.m_ePlaceMode), m_fAnimSync(other.m_fAnimSync), m_bValidated(false),
      m_bLayoutValid(false), m_uiState(other.m_uiState)
{
    if (other.m_pStyle != 0) {
        SetStyle(other.m_pStyle);
    }
    if (other.m_pLayoutManager != 0) {
        SetLayoutManager(other.m_pLayoutManager->Clone());
    }
    if (other.m_pParameters != 0) {
        for (int i = 0; i < m_ucParameterCount; i++) {
            m_pParameters[i] = other.m_pParameters[i];
        }
    }
    if (other.m_pComponentCaches != 0) {
        for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
            TGUIComponentCache& cache = m_pComponentCaches[i];
            cache.m_oBBox = other.m_pComponentCaches[i].m_oBBox;
            cache.Invalidate();
        }
    }
    for (StateSlaveInfo* slave = other.m_oStateSlaves.Head(); slave != other.m_oStateSlaves.End(); slave = slave->Next()) {
        AddStateSlave(slave->m_pSlave, slave->m_uiMask);
    }
    for (TGUIWidgetAction* action = other.m_oActions.Head(); action != other.m_oActions.End(); action = action->Next()) {
        AddAction(action->GetDoodadID(), action->GetLabel(), 0);
    }
    for (TNodeList<TGUIWidget>::Iterator child = other.m_oChildren.Begin(); child != other.m_oChildren.End(); ++child) {
        AddWidgetPrivate(child->Clone());
    }
}

TGUIWidget::~TGUIWidget()
{
    if (m_pParent != 0) {
        m_pParent->RemoveWidget(this);
    }
    while (!m_oStateSlaves.IsEmpty()) {
        StateSlaveInfo* slave = m_oStateSlaves.Head();
        slave->Remove();
        delete slave;
    }
    while (!m_oActions.IsEmpty()) {
        TGUIWidgetAction* action = m_oActions.Head();
        action->Remove();
        delete action;
    }
    DeleteAllWidgets();
    if (m_pParameters != 0) {
        if (m_pStyle != 0) {
            int count = m_pStyle->GetParameterCount();
            for (int i = 0; i < count; i++) {
                m_pParameters[i].SetUndef();
            }
        }
        TGUIDeleteArray(m_pParameters);
    }
    InvalidateComponentCache(false);
    if (m_pComponentCaches != 0) {
        TGUIDeleteArray(m_pComponentCaches);
    }
    if (m_pLayoutManager != 0) {
        delete m_pLayoutManager;
    }
}

// A texture section is given by its name, and a text may be given as a plain string
bool TGUIWidget::DeserialiseParameters(const PProperties* properties)
{
    if (m_pStyle != 0) {
        m_ucParameterCount = m_pStyle->GetParameterCount();
        TLocale* locale = TSystem::GetLocale();
        for (int i = 0; i < m_pStyle->GetParameterCount(); i++) {
            const TGUIStyleParameterInfo* info = m_pStyle->GetParameterInfo(i);
            const PPropertyValue* value = properties->GetProperty(info->m_oName);
            if (value != 0) {
                if (value->IsType(PPropertyValue::TYPE_TPCSTRING) && info->m_pType == &TGUITextureSection::m_sClass) {
                    const TGUITextureSection* section = GetInterface()->FindTextureSection(value->GetTPCString());
                    if (section == 0) {
                        GetInterface()->Error(TCString("TGUIWidget: Cannot find texture section ") + value->GetTPCString()
                                              + " for style parameter '" + info->m_oName + "' ");
                        return false;
                    }
                    m_pParameters[i] = PPropertyValue(const_cast<TGUITextureSection*>(section));
                } else if (value->IsType(PPropertyValue::TYPE_TPCSTRING) && info->m_pType == PPropertyValue::TYPE_TLSTRING) {
                    m_pParameters[i] = PPropertyValue(locale->GetTemporary(TWString(value->GetTPCString().GetCString().GetString(0))));
                } else if (value->IsType(info->m_pType)) {
                    m_pParameters[i] = *value;
                } else {
                    GetInterface()->Error(TCString("TGUIWidget: Incorrect type of style parameter '") + info->m_oName + "'");
                    return false;
                }
            }
        }
    }
    return true;
}

} // namespace Toshi
