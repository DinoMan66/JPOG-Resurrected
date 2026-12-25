// AUnitDialog: the fields of a dialog about one unit.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitDialog.h"
#include "TNewDelete.h"
#include "AResearchItem.h"
#include "AResearchUpgradeUnitEffect.h"
#include "ADialogUpgradeField.h"
#include "ADialogClasses.h"
#include "AParkManager.h"
#include "PGUIDialog.h"

static Toshi::TPCString s_sIdentifier;      // name: string ("Identifier")
AUnitDialog::AUnitDialog(const char* name, AGUISystem::DialogLocation location)
    : AGameDialog(name, location, static_cast<AGUIGameHUD::HUDComponents>(0x4604B)),
      m_pUnitType(0)
{
}

AUnitDialog::AUnitDialog()
{
}

AUnitDialog::~AUnitDialog()
{
}

bool AUnitDialog::Create()
{
    if (!m_pDialog)
    {
        return false;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    if (s_sIdentifier->IsEmpty())
    {
        s_sIdentifier = pool->Get("Identifier");
    }
    if (m_pDialog->FindNamedChild(s_sIdentifier))
    {
        m_oFields.InsertTail(new ADialogLabelField(*s_sIdentifier));
    }
    return AGameDialog::Create();
}

void AUnitDialog::AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit)
{
    m_pAttachedUnit = unit;
    UpdateFields();
}

void AUnitDialog::GenerateAccessorCollection(AAccessorCollection& collection)
{
    if (m_pAttachedUnit != 0 && m_pAttachedUnit->m_pUnit)
    {
        static_cast<AVisibleUnit*>(m_pAttachedUnit->m_pUnit)->FillAccessorCollection(collection);
    }
    AGameDialog::GenerateAccessorCollection(collection);
}

void AUnitDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
    AUnit* unit = GetAttachedUnit();
    if (unit)
    {
        for (Toshi::TNodeList<ADialogField>::Iterator it = m_oFields.Begin(); it != m_oFields.End(); ++it)
        {
            Toshi::TPCString name = it->GetVarName();
            if (name == s_sIdentifier)
            {
                UpdateIdentifierField(it.Get(), unit);
            }
            else
            {
                it->Update(unit);
            }
        }
    }
}

void AUnitDialog::SetUnitType(AUnitFactoryUnitType* unitType)
{
    m_pUnitType = unitType;
    AResearchManager* research = AParkManager::GetResearchManager();
    GenerateUpgradeFields(research->m_oNotAvailableItems);
    GenerateUpgradeFields(research->m_oAvailableItems);
    GenerateUpgradeFields(research->m_oCompletedItems);
}

void AUnitDialog::GenerateUpgradeFields(Toshi::TNodeList<AResearchItem>& items)
{
    for (Toshi::TNodeList<AResearchItem>::Iterator it = items.Begin(); it != items.End(); ++it)
    {
        const Toshi::TNodeList<AResearchEffect>& effects = it->m_oEffects;
        for (Toshi::TNodeList<AResearchEffect>::Iterator effect = effects.Begin(); effect != effects.End(); ++effect)
        {
            AResearchUpgradeUnitEffect* upgrade;
            if (effect.Get() == 0 || effect->IsA(AResearchUpgradeUnitEffect::m_sClass))
            {
                upgrade = static_cast<AResearchUpgradeUnitEffect*>(effect.Get());
            }
            else
            {
                upgrade = 0;
            }
            if (upgrade && upgrade->GetUnitType() == m_pUnitType)
            {
                ADialogUpgradeField* field = new ADialogUpgradeField;
                field->Create(upgrade->GetAccessorName(), upgrade->GetIcon());
                m_oFields.InsertTail(field);
            }
        }
    }
}
