// AUnitDialog: the dialog of a kind of unit. In a file of its own: the original calls the other members out of line.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "AUnitFactoryUnitType.h"
#include "PGUIDialog.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The unit's file names the dialog; without a name it is the type's name and "Dialog"
AUnitDialog::AUnitDialog(AUnitFactoryUnitType* type, AGUISystem::DialogLocation location)
    : m_pUnitType(0)
{
    Toshi::TPCString dialogName;
    if (!type->GetUnitAttribute(dialogName, "GUIDialog", "Unit"))
    {
        Toshi::TCString name(type->GetTClass()->GetName());
        name += "Dialog";
        dialogName = Toshi::TSystem::GetCStringPool()->Get(name);
    }
    if (!dialogName.IsEmpty())
    {
        Toshi::TGUIWidget* dialog = AGUISystem::GetGUISystem()->GetSkuDialog(dialogName.GetCString().GetString(0));
        if (dialog)
        {
            if (!dialog->IsA(PGUIDialog::m_sClass))
            {
                dialog = 0;
            }
            m_pDialog = static_cast<PGUIDialog*>(dialog);
        }
    }
    if (m_pDialog)
    {
        m_eLocation = location;
        const PProperties* section = type->GetSubSection("Dialog");
        if (section)
        {
            DeserialiseFields(section);
        }
        SetUnitType(type);
    }
}
