// AGUISystem: the dialogs that are kept once they have been made.
#include "AGUISystem.h"
#include "ADialogClasses.h"
#include "AUnitDialog.h"
#include "TNewDelete.h"

AGameDialog* AGUISystem::GetCachedGameDialog(const Toshi::TClass* dialogClass)
{
    AGameDialog* dialog = 0;
    if (!m_oGameDialogCache.Get(dialogClass, dialog))
    {
        dialog = static_cast<AGameDialog*>(dialogClass->CreateObject());
        if (!dialog->Create())
        {
            delete dialog;
            return 0;
        }
        m_oGameDialogCache.Set(dialogClass, dialog);
    }
    return dialog;
}

AGameDialog* AGUISystem::GetCachedUnitDialog(AUnitFactoryUnitType* unitType)
{
    AGameDialog* dialog = 0;
    if (!m_oUnitDialogCache.Get(unitType, dialog))
    {
        dialog = new AUnitDialog(unitType, static_cast<DialogLocation>(3));
        if (!dialog->Create())
        {
            delete dialog;
            return 0;
        }
        m_oUnitDialogCache.Set(unitType, dialog);
    }
    return dialog;
}

AGameDialog* AGUISystem::GetCachedBuildingDialog(AUnitFactoryUnitType* unitType)
{
    AGameDialog* dialog = 0;
    if (!m_oUnitDialogCache.Get(unitType, dialog))
    {
        dialog = new AUnitBuildingDialog(unitType);
        if (!dialog->Create())
        {
            delete dialog;
            return 0;
        }
        m_oUnitDialogCache.Set(unitType, dialog);
    }
    return dialog;
}

void AGUISystem::FlushDialogCaches()
{
    typedef TPointerMap<const Toshi::TClass*, AGameDialog*> GameDialogCache;
    typedef TPointerMap<AUnitFactoryUnitType*, AGameDialog*> UnitDialogCache;

    for (GameDialogCache::Iterator gameDialog = m_oGameDialogCache.Begin(); gameDialog != m_oGameDialogCache.End(); ++gameDialog)
    {
        delete gameDialog->m_oValue;
    }
    m_oGameDialogCache.Clear();
    for (UnitDialogCache::Iterator unitDialog = m_oUnitDialogCache.Begin(); unitDialog != m_oUnitDialogCache.End(); ++unitDialog)
    {
        delete unitDialog->m_oValue;
    }
    m_oUnitDialogCache.Clear();
    m_pMenu->FlushOldDialogs();
}
