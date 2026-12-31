// PGUIDialog accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIDialog::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIDialog::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIDialog::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIDialog::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

// Bit 14 of the doodad starts a pointer drag: remember where the pointer was
bool PGUIDialog::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x4000)
    {
        m_bUnkA4 = true;
        Toshi::TGUIScreen* screen = GetScreen();
        m_iPressPointerX = screen->GetPointerPositionX();
        m_iPressPointerY = screen->GetPointerPositionY();
        return true;
    }
    return Toshi::TGUIWindow::OnButtonPress(event, doodad);
}

bool PGUIDialog::OnPointerMove(int x, int y)
{
    return Toshi::TGUIWidget::OnPointerMove(x, y);
}

bool PGUIDialog::AllowsChildren() const
{
    return true;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIDialog::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIDialog::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void PGUIDialog::Pack()
{
    PackChildren();

    if (GetStyle() != 0)
    {

        SetComponentBBox(0, 0, 0, m_sWidth, m_sHeight);
        SetComponentBBox(1, 0, 0, m_sWidth, m_sHeight);
    }

    SetValidated(true);
}

bool PGUIDialog::Serialise(PProperties* properties)
{
    if (!TGUIWindow::Serialise(properties)) {
        return false;
    }
    return true;
}

PGUIDialog::PGUIDialog(const PGUIDialog& other)
    : TGUIWindow(other)
{
    m_bUnkA4 = false;
}

PGUIDialog::~PGUIDialog()
{
}

PGUIDialog* PGUIDialog::Clone() const
{
    return new PGUIDialog(*this);
}

Toshi::TClass PGUIDialog::m_sClass("PGUIDialog", &Toshi::TGUIWindow::m_sClass, PGUIDialog::CreateObject, PGUIDialog::CreateObjectInPlace,
                                   PGUIDialog::InitialiseStatic, PGUIDialog::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIDialog;
}

Toshi::TObject* __stdcall PGUIDialog::CreateObject()
{
    return new PGUIDialog;
}

Toshi::TClass& PGUIDialog::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIDialog::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWindow::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("border"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIDialog"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Dialog"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWindow::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIDialog::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

// The string pool is fetched and not used
bool PGUIDialog::Deserialise(const PProperties* properties)
{
    Toshi::TSystem::GetCStringPool();
    if (!TGUIWindow::Deserialise(properties)) {
        return false;
    }
    return true;
}
