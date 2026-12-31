// AFossilHuntGroundSet: reads a set of hunting grounds from the fossil hunt file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool AFossilHuntGroundSet::Load(const Toshi::TPCString& name, PProperties* properties, AFossilHuntManager* manager)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oGrounds = pool->Get("grounds");
    static Toshi::TPCString s_oStarRating = pool->Get("starrating");
    static Toshi::TPCString s_oMaxChosen = pool->Get("maxchosen");
    static Toshi::TPCString s_oFirstChoice = pool->Get("firstchoice");
    static Toshi::TPCString s_oFirstChoices = pool->Get("firstchoices");
    m_oName = name;
    const PPropertyValue* grounds = properties->GetRequiredProperty(s_oGrounds, PPropertyValue::TYPE_ARRAY);
    if (grounds)
    {
        PPropertyValueArray* names = grounds->GetArray();
        m_oHuntingGrounds.SetCount(names->Count());
        for (int i = 0; i < names->Count(); i++)
        {
            PPropertyValue& groundName = (*names)[i];
            if (groundName.GetType() != PPropertyValue::TYPE_TPCSTRING)
            {
                return false;
            }
            AFossilHuntGround* ground = manager->FindHuntingGround(groundName.GetTPCString());
            if (!ground)
            {
                return false;
            }
            m_oHuntingGrounds[i] = ground;
        }
    }
    const PPropertyValue* maxChosen = properties->GetRequiredProperty(s_oMaxChosen, PPropertyValue::TYPE_INT);
    if (maxChosen)
    {
        m_iMaxUnlocked = maxChosen->GetInteger();
    }
    int index;
    for (index = 0; index < 10; index++)
    {
        const PPropertyValue* starRating = properties->GetRequiredProperty(s_oStarRating, index, PPropertyValue::TYPE_INT);
        if (starRating)
        {
            m_aiStarRatingToUnlock[index] = starRating->GetInteger();
        }
    }
    const PPropertyValue* firstChoice = properties->GetRequiredProperty(s_oFirstChoice, PPropertyValue::TYPE_TPCSTRING);
    if (firstChoice)
    {
        m_apInitialGrounds[0] = manager->FindHuntingGround(firstChoice->GetTPCString());
    }
    for (index = 0; index < 3; index++)
    {
        const PPropertyValue* choice = properties->GetRequiredProperty(s_oFirstChoices, index, PPropertyValue::TYPE_TPCSTRING);
        if (choice)
        {
            m_apInitialGrounds[index] = manager->FindHuntingGround(choice->GetTPCString());
        }
    }
    return true;
}
