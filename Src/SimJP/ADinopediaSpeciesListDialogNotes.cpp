// ADinopediaSpeciesListDialog: the constructor, the notes of the species and the pictures of the page.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define PGUIITEMDATA_VALUE_CTOR_INLINED
#include "ADinopediaSpeciesListDialog.h"
#include "ADNAManager.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADinopediaSpeciesDialog.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

ADinopediaSpeciesListDialog::ADinopediaSpeciesListDialog()
    : ADinopediaDialog("ADinopediaSpeciesListDialog"), m_oDinoListeners(this, OnDinoSelect)
{
    Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    // The original gets the interface, but does not use it
    Toshi::TManagedPtr<Toshi::TGUIInterface> guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    m_iNumDialogs = 1;
    m_apDialogClasses = new const Toshi::TClass*[1];
    m_bUnk128 = false;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_apDialogClasses[0] = &ADinopediaSpeciesDialog::m_sClass;
    m_apDinoButtons[0] = static_cast<PGUIButton*>(m_pDialog->FindNamedChild("DinoView1"));
    m_apDinoButtons[1] = static_cast<PGUIButton*>(m_pDialog->FindNamedChild("DinoView2"));
    m_apDinoButtons[2] = static_cast<PGUIButton*>(m_pDialog->FindNamedChild("DinoView3"));
    m_apDinoButtons[3] = static_cast<PGUIButton*>(m_pDialog->FindNamedChild("DinoView4"));
    m_apEntries[0] = m_pDialog->FindNamedChild("Dino1");
    m_apEntries[1] = m_pDialog->FindNamedChild("Dino2");
    m_apEntries[2] = m_pDialog->FindNamedChild("Dino3");
    m_apEntries[3] = m_pDialog->FindNamedChild("Dino4");
    m_apDinoWidgets[0] = m_pDialog->FindNamedChild("DinoButton1");
    m_apDinoWidgets[1] = m_pDialog->FindNamedChild("DinoButton2");
    m_apDinoWidgets[2] = m_pDialog->FindNamedChild("DinoButton3");
    m_apDinoWidgets[3] = m_pDialog->FindNamedChild("DinoButton4");
    m_pDinoPanel = m_pDialog->FindNamedChild("DinoPanel");
    m_pScrollLeft = m_pDialog->FindNamedChild("ScrollLeft");
    m_pScrollLeft->SetState(4u, 0u);
    m_pScrollRight = m_pDialog->FindNamedChild("ScrollRight");
    m_pDinoName = m_pDialog->FindNamedChild("DinoName");
    m_pDinoPop = m_pDialog->FindNamedChild("DinoPop");
    m_pDinoDNA = m_pDialog->FindNamedChild("DinoDNA");
    m_pDigs1 = m_pDialog->FindNamedChild("Digs1");
    m_pDigs2 = m_pDialog->FindNamedChild("Digs2");
    m_pListBox = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild("DinoTypeList"));
    m_pListBox->RemoveAllItems();
    m_pListBox->RefreshItemList();
    m_pListBox->AddItem(new ItemListData(locale->Get("Dinopedia_SmallHerbivores"), 0));
    m_pListBox->AddItem(new ItemListData(locale->Get("Dinopedia_LargeHerbivores"), 1));
    m_pListBox->AddItem(new ItemListData(locale->Get("Dinopedia_SmallCarnivores"), 2));
    m_pListBox->AddItem(new ItemListData(locale->Get("Dinopedia_LargeCarnivores"), 3));
    m_pListBox->RefreshItemList();
    s_iCurType = 0;
    s_iCurPos = 0;
    s_iCurNotes = s_aDinoTypes[0][0];
    s_iCurHighlight = 0;
}

// Reads the notes of every species in the file and gives the number of entries back
int ADinopediaSpeciesListDialog::LoadDinoNotes(const char* fileName)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem();
    Toshi::TManagedPtr<Toshi::TGUIInterface> guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCString textureName;
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(fileName, properties))
    {
        return 0;
    }
    Toshi::TPCString dinoNotes = pool->Get("DinoNotes");
    Toshi::TPCString popularity = pool->Get("popularity");
    Toshi::TPCString length = pool->Get("length");
    Toshi::TPCString era = pool->Get("era");
    Toshi::TPCString diet = pool->Get("diet");
    Toshi::TPCString digs1 = pool->Get("digs1");
    Toshi::TPCString digs2 = pool->Get("digs2");
    Toshi::TPCString rarity = pool->Get("rarity");
    Toshi::TPCString prey = pool->Get("prey");
    Toshi::TPCString security = pool->Get("security");
    Toshi::TPCString facts = pool->Get("facts");
    Toshi::TPCString meaning = pool->Get("meaning");
    int count = properties.GetPropertyCount();
    int index = 0;
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.End(); ++it)
    {
        const PPropertyName& name = it->GetName();
        if (name.GetName() == dinoNotes)
        {
            ADinoNotes& notes = s_aDinoNotes[index];
            PProperties* values = it->GetValue()->GetProperties();
            Toshi::TCString unitName("Unit_");
            Toshi::TCString meaningName("Dinopedia_Meaning");
            Toshi::TCString species(name.GetSubName().GetCString());
            meaningName.Concat(species.GetString(0), -1);
            species.MakeLower();
            unitName.Concat(species.GetString(0), -1);
            textureName = "Dinopedia_";
            textureName.Concat(species, -1);
            s_aDinoTextures[index] = guiInterface->FindTextureSection(pool->Get(textureName));
            notes.m_oName = Toshi::TSystem::GetCStringPool()->Get(unitName.GetString(0));
            notes.m_oMeaning = Toshi::TSystem::GetLocale()->Get(meaningName.GetString(0));
            const PPropertyValue* value = values->GetProperty(popularity);
            if (value)
            {
                notes.m_cPopularity = value->GetInteger();
            }
            value = values->GetProperty(length);
            if (value)
            {
                notes.m_cLength = value->GetInteger();
            }
            value = values->GetProperty(era);
            if (value)
            {
                notes.m_oEra = value->GetTLString();
            }
            value = values->GetProperty(diet);
            if (value)
            {
                notes.m_oDiet = value->GetTLString();
            }
            value = values->GetProperty(digs1);
            if (value)
            {
                notes.m_oDigs1 = value->GetTLString();
            }
            value = values->GetProperty(digs2);
            if (value)
            {
                notes.m_oDigs2 = value->GetTLString();
            }
            value = values->GetProperty(rarity);
            if (value)
            {
                notes.m_oRarity = value->GetTLString();
            }
            value = values->GetProperty(prey);
            if (value)
            {
                notes.m_oPrey = value->GetTLString();
            }
            value = values->GetProperty(security);
            if (value)
            {
                notes.m_oSecurity = value->GetTLString();
            }
            value = values->GetProperty(facts);
            if (value)
            {
                notes.m_oFacts = value->GetTLString();
            }
            index++;
        }
    }
    return count;
}

// Shows the species that is selected and the pictures of the four that fit on the page. In a park the population and the
// DNA are shown as well.
void ADinopediaSpeciesListDialog::UpdateDinos(bool)
{
    int first = s_iCurPos - s_iCurHighlight;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    // The name without "Unit_"
    Toshi::TCString species(s_aDinoNotes[s_aDinoTypes[s_iCurType][s_iCurPos]].m_oName.GetCString());
    species = species.Mid(5, species.Length() - 5);
    m_pDinoPanel->SetParameter(0, s_aDinoTextures[s_aDinoTypes[s_iCurType][s_iCurPos]]);
    m_pDigs1->SetParameter(0, s_aDinoNotes[s_aDinoTypes[s_iCurType][s_iCurPos]].m_oDigs1);
    if (!s_aDinoNotes[s_aDinoTypes[s_iCurType][s_iCurPos]].m_oDigs2.GetLocalisedString().IsEmpty())
    {
        m_pDigs2->SetParameter(0, s_aDinoNotes[s_aDinoTypes[s_iCurType][s_iCurPos]].m_oDigs2);
        m_pDigs2->SetState(4u, 4u);
    }
    else
    {
        m_pDigs2->SetState(4u, 0u);
    }
    m_pDinoName->SetParameter(0, locale->Get(s_aDinoNotes[s_aDinoTypes[s_iCurType][s_iCurPos]].m_oName));
    Toshi::TWString text;
    if (AParkManager::IsCreated() == true)
    {
        ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
        const ADinoInfo* info = dinoList->GetDinoInfo(dinoList->FindDinosaur(pool->Get(species)));
        text.Format(L"%d", info->GetPopulation());
        m_pDinoPop->SetParameter(0, text);
        text.Format(L"%d %%", info->GetDNALevel());
        m_pDinoDNA->SetParameter(0, text);
    }
    for (int i = first; i < first + NUM_ENTRIES; i++)
    {
        if (s_aDinoTypes[s_iCurType][i] != -1)
        {
            m_apDinoButtons[i - first]->SetState(4u, 4u);
            m_apDinoButtons[i - first]->SetParameter(0, s_aDinoTextures[s_aDinoTypes[s_iCurType][i]]);
        }
        else
        {
            m_apDinoButtons[i - first]->SetState(4u, 0u);
        }
    }
}
