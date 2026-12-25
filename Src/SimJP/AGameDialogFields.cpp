// AGameDialog: the fields of a dialog.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGameDialog.h"
#include "AAccessorCollection.h"
#include "AParkManager.h"
#include "PGUIDialog.h"
#include "PGUISliderBar.h"
#include "PGUIButton.h"
#include "TSystem.h"
#include "PProperties.h"
#include "ALocale.h"
#include "TGUIInterface.h"

AGameDialog::AGameDialog()
    : m_oDialogEmitter(this),
      m_pDialog(0),
      m_iVoice(-1),
      m_eLocation(static_cast<AGUISystem::DialogLocation>(2)),
      m_eHUDComponents(static_cast<AGUIGameHUD::HUDComponents>(0x4604B)),
      m_fLastVoiceTime(0.0f)
{
}

AGameDialog::AGameDialog(const char* name, AGUISystem::DialogLocation location, AGUIGameHUD::HUDComponents components)
    : m_oDialogEmitter(this),
      m_pDialog(0),
      m_iVoice(-1),
      m_eLocation(location),
      m_eHUDComponents(components),
      m_fLastVoiceTime(0.0f)
{
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
    m_pDialog->SetEnabled(true);
}

AGameDialog::~AGameDialog()
{
    m_pDialog->InvalidateComponentCache(true);
}

bool AGameDialog::Create()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    for (Toshi::TNodeList<ADialogField>::Iterator it = m_oFields.Begin(); it != m_oFields.End(); ++it)
    {
        it->Connect(this);
    }
    UpdateVoiceChoice();
    m_iNumFlipPanels = 0;
    for (int i = 0; i < 2; i++)
    {
        Toshi::TCString name;
        name.Format("FlipPanel_%i", i + 1);
        m_apFlipPanels[m_iNumFlipPanels] = m_pDialog->FindNamedChild(pool->Get(name));
        if (m_apFlipPanels[m_iNumFlipPanels])
        {
            m_iNumFlipPanels++;
        }
    }
    PGUIButton* flipButton = static_cast<PGUIButton*>(m_pDialog->FindNamedChild("FlipButton"));
    if (flipButton)
    {
        flipButton->SetParameter(0, Toshi::TLString());
        flipButton->SetParameter(1, static_cast<Toshi::TGUITextureSection*>(0));
        m_oFlipListener.Connect(&flipButton->m_oActionEmitter, this, OnFlipAction, 0);
    }
    for (int panel = 0; panel < m_iNumFlipPanels; panel++)
    {
        m_apFlipPanels[panel]->SetVisible(panel == 0);
    }
    return true;
}

bool AGameDialog::OnDeactivate()
{
    DialogEvent event;
    event.m_iType = 1;
    m_oDialogEmitter.Throw(event);
    return true;
}

bool AGameDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget*)
{
    switch (command)
    {
    case 0xE:
        SwitchSide();
        return true;
    default:
        return false;
    }
}

void AGameDialog::GenerateAccessorCollection(AAccessorCollection& collection)
{
    if (AParkManager::IsCreated() == true)
    {
        AParkManager::GetParkManager()->FillAccessorCollection(collection);
    }
}

void AGameDialog::OnChangeField(ADialogField& field, const PPropertyValue& value)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessSet(field.GetVarName(), value);
    bool enabled = false;
    bool visible = false;
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
    PPropertyValue current;
    collection.AccessGet(field.GetVarName(), current);
    field.Update(current, visible, enabled);
}

void AGameDialog::OnDecrementField(ADialogField& field)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessModify(field.GetVarName(), -1);
    bool enabled = false;
    bool visible = false;
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
    PPropertyValue current;
    collection.AccessGet(field.GetVarName(), current);
    field.Update(current, visible, enabled);
}

void AGameDialog::OnIncrementField(ADialogField& field)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessModify(field.GetVarName(), 1);
    bool enabled = false;
    bool visible = false;
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
    PPropertyValue current;
    collection.AccessGet(field.GetVarName(), current);
    field.Update(current, visible, enabled);
}

void AGameDialog::OnCommandField(ADialogField& field)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessModify(field.GetVarName(), 0);
    bool enabled = false;
    bool visible = false;
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
    PPropertyValue current;
    collection.AccessGet(field.GetVarName(), current);
    field.Update(current, visible, enabled);
}

void AGameDialog::OnToggleField(ADialogField& field)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessModify(field.GetVarName(), 0);
    bool enabled = false;
    bool visible = false;
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
    PPropertyValue current;
    collection.AccessGet(field.GetVarName(), current);
    field.Update(current, visible, enabled);
}

void AGameDialog::CanModifyField(ADialogField& field, bool& visible, bool& enabled)
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    collection.AccessCanModify(field.GetVarName(), visible, enabled);
}

void AGameDialog::UpdateFields()
{
    AAccessorCollection collection;
    GenerateAccessorCollection(collection);
    for (Toshi::TNodeList<ADialogField>::Iterator it = m_oFields.Begin(); it != m_oFields.End(); ++it)
    {
        Toshi::TPCString name = it->GetVarName();
        PPropertyValue value;
        if (collection.AccessGet(name, value) == true)
        {
            bool enabled = false;
            bool visible = false;
            collection.AccessCanModify(name, visible, enabled);
            it->Update(value, visible, enabled);
        }
    }
}

bool AGameDialog::DeserialiseFields(const PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sField = pool->Get("Field");
    static Toshi::TPCString s_sType = pool->Get("type");
    Toshi::TQList<PProperties::PProperty>::Iterator it = properties->Begin();
    const PProperties::PProperty* property;
    while ((property = properties->FindProperty(s_sField, it)) != 0)
    {
        Toshi::TPCString name = property->GetName().GetSubName();
        const PProperties* fieldProperties = property->GetValue()->GetProperties();
        m_pDialog->FindNamedChild(name);
        const PPropertyValue* type = fieldProperties->GetRequiredProperty(s_sType, PPropertyValue::TYPE_TPCSTRING);
        if (!type)
        {
            return false;
        }
        const Toshi::TClass* fieldClass = Toshi::TClass::Find(type->GetTPCString()->GetString(0), 0);
        ADialogField* field = static_cast<ADialogField*>(fieldClass->CreateObject());
        field->Deserialise(name->GetString(0), fieldProperties);
        m_oFields.InsertTail(field);
    }
    return true;
}

void AGameDialog::SetIntField(Toshi::TGUIWidget* widget, int value, int parameter)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    widget->SetParameter(parameter, locale->GetTemporary(Toshi::TWString().Format(L"%d", value)));
}

void AGameDialog::SetMoneyField(Toshi::TGUIWidget* widget, int value, int parameter)
{
    Toshi::TSystem::GetLocale();
    widget->SetParameter(parameter, ALocale::FormatMoney(value));
}

void AGameDialog::SetFloatField(Toshi::TGUIWidget* widget, float value, int parameter)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    widget->SetParameter(parameter, locale->GetTemporary(Toshi::TWString().Format(L"%0.1f", value)));
}

void AGameDialog::SetStringField(Toshi::TGUIWidget* widget, const Toshi::TWString& value, int parameter)
{
    widget->SetParameter(parameter, Toshi::TSystem::GetLocale()->GetTemporary(value));
}

void AGameDialog::SetSliderField(Toshi::TGUIWidget* widget, float value)
{
    if (widget && !widget->IsA(PGUISliderBar::m_sClass))
    {
        widget = 0;
    }
    static_cast<PGUISliderBar*>(widget)->SetCurrentValue(value);
}

void AGameDialog::SwitchSide()
{
    if (m_iNumFlipPanels > 1)
    {
        int shown;
        for (shown = 0; shown < m_iNumFlipPanels; shown++)
        {
            if (m_apFlipPanels[shown]->IsVisible())
            {
                break;
            }
        }
        if (shown >= m_iNumFlipPanels)
        {
            return;
        }
        int next = (shown + 1) % m_iNumFlipPanels;
        for (int i = 0; i < 2; i++)
        {
            m_apFlipPanels[i]->SetVisible(next == i ? true : false);
        }
        m_pDialog->RequestFocus();
    }
}
