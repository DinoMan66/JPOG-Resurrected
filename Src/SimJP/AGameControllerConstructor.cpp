// AGameController: construction and destruction.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGameController.h"
#include "AApplication.h"
#include "ACheatActivator.h"
#include "ALocale.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "APlayerInfo.h"
#include "ARegisteredClasses.h"
#include "ATarget.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TSystem.h"
#include "TNewDelete.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;
extern bool g_84af20;
extern bool g_84af21;
extern int g_84af24;                        // the voice
extern AGameController::GAME_EVENT_POPUP g_84af28;
extern int g_84af2c;
extern int g_84af30;
extern int g_84af34;
extern int g_84af38;
extern int g_8c54e8;                        // the money of the loan
extern Toshi::TLString g_84af3c;            // the texts of the popup that waits (QueueGameEventPopup)
extern Toshi::TLString g_84af40;

AGameController::AGameController()
    : m_uiDisabledSystems(0),
      m_bParkVisible(false),
      m_pTargetController(0),
      m_oMovieFinishedEmitter(this),
      m_oFlushDinosaurModelsEmitter(this),
      m_pCheatActivator(0)
{
    g_84af20 = false;
    g_84af21 = true;
    m_pTargetController = static_cast<ATargetController*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(APointerController::m_sClass, this));
    m_pUnitManager = static_cast<AUnitManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AUnitManager::m_sClass, this));
    m_pParkManager = static_cast<AParkManager*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(AParkManager::m_sClass, this));
    m_pTarget = static_cast<ATarget*>(g_oTheApp.GetKernel()->GetScheduler()->CreateTask(ATarget::m_sClass, this));
    m_pCheatActivator = new ACheatActivator;
    m_fWaterHeight = 0.0f;
    for (int i = 0; i < 11; i++)
    {
        m_apSceneGroups[i] = 0;
        m_apShadowingGroups[i] = 0;
    }
    m_pInvalidRoadMat = 0;
}

AGameController::~AGameController()
{
    g_84af3c = Toshi::TLString();
    g_84af40 = Toshi::TLString();
}

// The popup of a mission or of the bank waits until it can be shown: its heading, its text and the voice that reads it
void AGameController::QueueGameEventPopup(GAME_EVENT_POPUP popup, bool unk)
{
    g_84af2c = 0;
    g_84af30 = 0;
    g_84af34 = 0;
    g_84af38 = 0;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (popup == 0)
    {
        g_84af40 = locale->Get(0x108F);
        g_84af3c = locale->Get(0x1093);
        g_84af2c = 3;
        g_84af24 = 0x1E8;
        AParkManager::GetParkManager()->m_bRecievedVisitorWarning = true;
    }
    else if (popup == 1)
    {
        g_84af40 = locale->Get(0x1094);
        g_84af3c = locale->Get(0x1093);
        g_84af2c = 3;
        g_84af24 = 0x1EA;
    }
    else if (popup == 2)
    {
        g_84af3c = locale->Get(0x1093);
        g_84af2c = 3;
        g_84af24 = 0x1E6;
        AParkManager::GetPlayerInfo()->CheatGiveMoney(g_8c54e8);
        // The money has to be paid back in three months
        AParkTime* parkTime = AParkManager::GetParkTime();
        int year = parkTime->m_uiYear;
        int month = parkTime->m_uiMonth + 3;
        if (month >= 12)
        {
            year++;
            month = month % 11 - 1;
        }
        Toshi::TLString monthName = ALocale::GetMonthNameLong(month);
        Toshi::TLString text = locale->Get(0x1090);
        g_84af40 = ALocale::FormatTags(text, PPropertyValue(monthName), PPropertyValue(year));
    }
    g_84af21 = !unk;
    g_84af20 = true;
    g_84af28 = popup;
}
