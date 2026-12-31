// AHeadOfficeGameEventDialog: the face, the texts and the picture of an event.
// the destructors and the assignment of the strings are calls in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ALocale.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "APlayerInfo.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TLString.h"
#include "TSystem.h"

extern int g_8c54e8;                        // the money of the loan

void AHeadOfficeGameEventDialog::SetEventType(const EventType& type)
{
    m_eEventType = type;
    Toshi::TSystem::GetCStringPool();
    switch (type)
    {
    case 0:
        SetFace("facebuttonLudlow");
        SetDialogText(0x108F);
        SetHeadingText(0x1093);
        SetBackgroundPicture("Data/Matlibs/bkg_boardrm.tml");
        AParkManager::GetParkManager()->m_bRecievedVisitorWarning = true;
        break;
    case 1:
    {
        SetFace("facebuttonLudlow");
        SetHeadingText(0x1093);
        SetBackgroundPicture("Data/Matlibs/bkg_boardrm.tml");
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
        Toshi::TLString text = Toshi::TSystem::GetLocale()->Get(0x1090);
        Toshi::TLString message = ALocale::FormatTags(text, PPropertyValue(monthName), PPropertyValue(year));
        SetDialogText(message);
        break;
    }
    case 2:
        SetFace("facebuttonHammond");
        SetDialogText(0x1091);
        SetHeadingText(0x108C);
        SetBackgroundPicture("Data/Matlibs/bkg_5star.tml");
        break;
    case 3:
        SetFace("facebuttonLudlow");
        SetDialogText(0x1092);
        SetHeadingText(0x108E);
        SetBackgroundPicture("Data/Matlibs/bkg_Loser.tml");
        break;
    case 4:
        SetFace("facebuttonHammond");
        SetDialogText(0x1094);
        SetHeadingText(0x1093);
        SetBackgroundPicture("Data/Matlibs/bkg_boardrm.tml");
        break;
    }
}
