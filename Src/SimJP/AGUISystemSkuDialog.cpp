// AGUISystem: the dialogs that differ between the versions of the game.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGUISystem.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "PGUIDialog.h"

PGUIDialog* AGUISystem::GetSkuDialog(const char* name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString skuName(name);
    skuName += "_WIN";
    Toshi::TPCString optional = pool->GetOptional(skuName);
    Toshi::TGUIWidget* widget = 0;
    if (!optional.IsEmpty())
    {
        widget = m_pInterface->FindTopLevelInstance(optional, 0);
    }
    if (!widget)
    {
        widget = m_pInterface->FindTopLevelInstance(pool->Get(name), 0);
    }
    return static_cast<PGUIDialog*>(widget && widget->IsA(PGUIDialog::m_sClass) ? widget : 0);
}
