// Toshi::TGUIWidgetInfo (TGuiInterface.dll): the description of one widget class: its name and label,
// the TClass that creates it, the names of the components a style must provide for it, the state
// variables its states are built from, the properties it can load, the input actions it handles and how
// many widgets of the class exist at the moment.
// Size 0x48. The widget infos are kept in a list (TNodeList node at +0x00).
#ifndef TGUIWIDGETINFO_H
#define TGUIWIDGETINFO_H
#include "TGUIAPI.h"
#include "TArray.h"
#include "TSortedArray.h"
#include "TNodeList.h"
#include "TObject.h"
#include "TPString.h"
#include "TGUIStateVarInfo.h"
#include "TGUIPropertySpec.h"
#include "TGUIStateRule.h"

namespace Toshi {

class TGUIPropertySpec;
class TGUIWidget;

class TGUI_API TGUIWidgetInfo : public TNodeList<TGUIWidgetInfo>::TNode
{
public:
    TGUIWidgetInfo();
    ~TGUIWidgetInfo();

    const TClass* GetTClass() const { return m_pClass; }
    const TPCString& GetWidgetName() const { return m_oWidgetName; }
    const TPCString& GetWidgetLabel() const { return m_oWidgetLabel; }
    bool IsConcrete() const { return m_bConcrete; }
    void SetWidgetName(const TPCString& name);
    void SetWidgetLabel(const TPCString& label);
    void AddStateVars(const TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator>& stateVars);
    int GetComponentIndex(const TPCString& name) const;
    void SetConcrete(bool concrete);
    void SetProperties(TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* properties);

    // components a style has to define for this widget class
    TArray<TPCString>& GetComponentNameSet() { return m_oComponentNames; }
    int GetComponentCount() const { return m_oComponentNames.Count(); }
    const TPCString& GetComponentName(int index) const { return m_oComponentNames[index]; }

    // state variables, sorted by name
    TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator>& GetStateVarSet() { return m_oStateVars; }
    int GetStateVarCount() const { return m_oStateVars.Count(); }
    const TGUIStateVarInfo* GetStateVarInfo(int index) const { return &m_oStateVars[index]; }
    const TGUIStateVarInfo* GetStateVarInfo(const TPCString& name) const;
    unsigned int GetStateVarMask(const TPCString& name) const;
    TPCString GetStateExpression(TGUIStateRule rule) const;
    TPCString GetStateExpression(unsigned int mask, unsigned int value) const;

    // input actions, a bit set
    unsigned int GetInputActions() const { return m_uiInputActions; }
    void AddInputAction(unsigned int action) { m_uiInputActions |= action; }

    // number of live widgets of this class
    int GetInstanceCount() const { return m_iInstanceCount; }
    void AddInstance() { m_iInstanceCount++; }
    void DelInstance() { m_iInstanceCount--; }

protected:
    friend class TGUIWidget;
    friend class TGUIStyle;     // TGUIStyle::DeserialiseWidgetProps goes through the properties

    int GetPropertyCount() const { return m_pProperties->Count(); }
    const TGUIPropertySpec* GetPropertyInfo(const TPCString& name) const;
    const TGUIPropertySpec* GetPropertyInfo(int index) const { return (*m_pProperties)[index]; }

private:
    TPCString m_oWidgetName;                        // +0x0C
    TPCString m_oWidgetLabel;                       // +0x10
    const TClass* m_pClass;                         // +0x14
    TArray<TPCString> m_oComponentNames;            // +0x18
    TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator> m_oStateVars;    // +0x28
    TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* m_pProperties;       // +0x38
    unsigned int m_uiInputActions;                  // +0x3C
    bool m_bConcrete;                               // +0x40
    int m_iInstanceCount;                           // +0x44
};

} // namespace Toshi
#endif
