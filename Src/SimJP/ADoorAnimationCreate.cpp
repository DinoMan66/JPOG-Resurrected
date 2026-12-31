// ADoorAnimation: creation from the building's .ini entry.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADoorAnimation.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AUnitFactoryUnitType.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// A building with more than one door numbers them: door1_up, door1_dn, ...
void ADoorAnimation::Create(AUnitBuilding& building, int index, const PProperties* properties)
{
    ABuildingAnimation::Create(building, index, properties);
    int number = 0;
    Toshi::TCString raiseName;
    Toshi::TCString lowerName;
    if (AUnitFactoryUnitType::GetUnitAttribute(number, Toshi::TSystem::GetCStringPool()->Get("Num"), properties) == true)
    {
        raiseName.Format("door%i_up", number);
        lowerName.Format("door%i_dn", number);
    }
    else
    {
        raiseName = "door_up";
        lowerName = "door_dn";
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oRaiseAnimation = pool->Get(raiseName);
    m_oLowerAnimation = pool->Get(lowerName);
    int makeWait = 0;
    if (AUnitFactoryUnitType::GetUnitAttribute(makeWait, Toshi::TSystem::GetCStringPool()->Get("MakeWait"), properties) == true)
    {
        m_bBlocksUsers = makeWait;
    }
    Toshi::TPCString sound;
    if (AUnitFactoryUnitType::GetUnitAttribute(sound, Toshi::TSystem::GetCStringPool()->Get("SoundOpen"), properties) == true)
    {
        m_iRaiseSound = g_oTheApp.GetRootTask()->GetSoundSystem()->FindSampleByEnumName(sound);
    }
    if (AUnitFactoryUnitType::GetUnitAttribute(sound, Toshi::TSystem::GetCStringPool()->Get("SoundClose"), properties) == true)
    {
        m_iLowerSound = g_oTheApp.GetRootTask()->GetSoundSystem()->FindSampleByEnumName(sound);
    }
}
