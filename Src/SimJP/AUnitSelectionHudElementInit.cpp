// AUnitSelectionHudElement: loading its pictures, and adding a box to draw.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitSelectionHudElement.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootTask.h"
#include "TGUIInterface.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AUnitSelectionHudElement::Init()
{
    AHudElement::Init();
    Toshi::TGUIInterface* gui = g_oTheApp.GetRootTask()->GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_pFont = AGUISystem::GetGUISystem()->GetGUIInterface()->FindFont(Toshi::TSystem::GetCStringPool()->Get("Jungle14"));
    m_apCorners[0] = gui->FindTextureSection(pool->Get("UnitSelBracket_tl"));
    m_apCorners[1] = gui->FindTextureSection(pool->Get("UnitSelBracket_tr"));
    m_apCorners[2] = gui->FindTextureSection(pool->Get("UnitSelBracket_bl"));
    m_apCorners[3] = gui->FindTextureSection(pool->Get("UnitSelBracket_br"));
    return true;
}

AUnitSelectionHudElement::SelectedItem* AUnitSelectionHudElement::AddBoxSelectionUnit(const Toshi::TManagedPtr<AUnitProxy>& unit, const Toshi::TGUIColour& colour,
                                                                                      const Toshi::TCString& text)
{
    SelectedItem item;
    item.m_oUnit = unit;
    item.m_iType = 1;
    item.m_oColour = colour;
    item.m_sText = text;
    m_oSelectedItems.AddEmpty() = item;
    SetVisible(true);
    return &m_oSelectedItems[m_oSelectedItems.Count() - 1];
}
