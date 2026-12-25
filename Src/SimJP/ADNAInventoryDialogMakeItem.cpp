// ADNAInventoryDialog: the entries of the list and the start of a sequencing.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADNAItem.h"
#include "ADNAManager.h"
#include "AApplication.h"
#include "ADinoList.h"
#include "AMessagePopupState.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PPropertyValue.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

ADNAInventoryDialog::ItemListData* ADNAInventoryDialog::MakeListItem(ADNAItem* item)
{
    Toshi::TSystem::GetLocale();
    Toshi::TLString name;
    Toshi::TGUITextureSection* icon;
    ADNAManager* dnaManager = AParkManager::GetDNAManager();
    if (item)
    {
        int dinoIndex = item->m_iDinoIndex;
        if (item->m_eType == 0)
        {
            name = dnaManager->GetDinoList()->GetDinoInfo(dinoIndex)->GetScreenName();
        }
        else
        {
            name = ADinoConstants::GetItemTypeName(item->m_eType);
        }
        icon = item->m_pIcon;
    }
    else
    {
        name = Toshi::TLString();
        icon = dnaManager->GetAmberIcon(0);
    }
    ItemListData* listItem = new ItemListData(2, 5, item);
    PPropertyValue* values = listItem->GetParameterValues();
    values[0].SetTLString(name);
    values[1].SetTObject(icon);
    return listItem;
}

bool ADNAInventoryDialog::OnSequenceItem(Toshi::TGUIWidget* widget)
{
    ADNAManager* dnaManager = AParkManager::GetDNAManager();
    ADNAItem* item = FindDNAItem(widget);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (item->m_eType >= 2)
    {
        return true;
    }
    if (dnaManager->IsQueueFull())
    {
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x1009), locale->Get(0x1007), true,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           false, 60.0f);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else
    {
        // the selection goes to a neighbour in the list
        Toshi::TNodeList<ADNAItem>* list = item->GetList();
        ADNAItem* next = item->Next();
        if (next != 0 && next != list->End())
        {
            m_iSelectedUID = next->m_iUID;
        }
        else
        {
            ADNAItem* previous = item->Prev();
            if (previous != 0 && previous != list->End())
            {
                m_iSelectedUID = previous->m_iUID;
            }
        }
        dnaManager->Sequence(item);
        UpdateAll();
        ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(2), static_cast<ASoundManager::VOICETYPE>(6));
    }
    return true;
}