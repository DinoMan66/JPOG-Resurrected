// AParkInfo: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AParkInfo.h"
#include "ADefaultState.h"
#include "AStateClasses.h"
#include "PPropertyValue.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "AParkEventSystem.h"
#include "ALocale.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "AMissionController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AUnitBuilding.h"

extern AApplication g_oTheApp;

bool AParkInfo::DoesJPIBuildingExist()
{
    return GetJPIBuilding() != 0;
}

void AParkInfo::SendInitialMail()
{
    AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
    if (missionController->IsFreePlay())
    {
        if (missionController->IsMissionSiteB(-1))
        {
            Toshi::TLString message = ALocale::FormatTags(0x381E);
            static_cast<ADefaultState*>(g_oTheApp.GetRootTask()->GetRootStateController()->GetState(ADefaultState::m_sClass))->GetHUDState().SetHintMessage(message, 0.0f);
        }
        else
        {
            AParkEventSystem* eventSystem = AParkManager::GetParkEventSystem();
            ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
            int numDinoTypes = dinoList->GetNumDinoTypes();
            PPropertyValue name;
            bool found = false;
            for (int i = 0; i < numDinoTypes; i++)
            {
                const ADinoInfo* dinoInfo = dinoList->GetDinoInfo(i);
                if (!dinoInfo->m_uiSpecial && dinoInfo->m_cAmountDNA >= 50)
                {
                    found = true;
                    name = dinoInfo->GetScreenName();
                }
            }
            if (found)
            {
                eventSystem->AddEvent(0, name, false, 0, 0.0f);
            }
            eventSystem->AddEvent(0x5E, false, 0, 0.0f);
            eventSystem->AddEvent(0x6A, false, 0, 0.0f);
        }
    }
}
