// ADinopediaSpeciesDialog::OnActivate: the page about one species.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADinopediaSpeciesDialog.h"
#include "ADinopediaSpeciesListDialog.h"
#include "ALocale.h"
#include "PGUIDialog.h"
#include "TGUIWidget.h"
#include "TSystem.h"

bool ADinopediaSpeciesDialog::OnActivate()
{
    ADinopediaSpeciesListDialog::LoadNotes();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    const ADinopediaSpeciesListDialog::ADinoNotes& notes =
        ADinopediaSpeciesListDialog::s_aDinoNotes[ADinopediaSpeciesListDialog::s_iCurNotes];
    m_pDialog->FindNamedChild("Heading")->SetParameter(0, locale->Get(notes.m_oName));
    Toshi::TGUIWidget* widget = m_pDialog->FindNamedChild("Pop5");
    if (notes.m_cPopularity < 5)
    {
        widget->SetState(4u, 0u);
    }
    else
    {
        widget->SetState(4u, 4u);
    }
    widget = m_pDialog->FindNamedChild("Pop4");
    if (notes.m_cPopularity < 4)
    {
        widget->SetState(4u, 0u);
    }
    else
    {
        widget->SetState(4u, 4u);
    }
    widget = m_pDialog->FindNamedChild("Pop3");
    if (notes.m_cPopularity < 3)
    {
        widget->SetState(4u, 0u);
    }
    else
    {
        widget->SetState(4u, 4u);
    }
    widget = m_pDialog->FindNamedChild("Pop2");
    if (notes.m_cPopularity < 2)
    {
        widget->SetState(4u, 0u);
    }
    else
    {
        widget->SetState(4u, 4u);
    }
    m_pDialog->FindNamedChild("Length")->SetParameter(0, ALocale::FormatDistanceLong(static_cast<float>(notes.m_cLength)));
    m_pDialog->FindNamedChild("Era")->SetParameter(0, notes.m_oEra);
    m_pDialog->FindNamedChild("Diet")->SetParameter(0, notes.m_oDiet);
    m_pDialog->FindNamedChild("Prey")->SetParameter(0, notes.m_oPrey);
    m_pDialog->FindNamedChild("Security")->SetParameter(0, notes.m_oSecurity);
    m_pDialog->FindNamedChild("Facts")->SetParameter(0, notes.m_oFacts);
    m_pIcon = m_pDialog->FindNamedChild("Icon1");
    m_pIcon->SetParameter(0, ADinopediaSpeciesListDialog::s_aDinoTextures[ADinopediaSpeciesListDialog::s_iCurNotes]);
    widget = m_pDialog->FindNamedChild("PreyTitle");
    // Herbivores have friends, carnivores have prey
    if (notes.m_oDiet.Compare(locale->Get("Dinopedia_Carnivore")) != 0)
    {
        widget->SetParameter(0, locale->Get("Dinopedia_Friends"));
    }
    else
    {
        widget->SetParameter(0, locale->Get("Dinopedia_Prey"));
    }
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    return true;
}
