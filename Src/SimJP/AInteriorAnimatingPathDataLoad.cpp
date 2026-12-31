// AInteriorAnimatingPathData::LoadAnimationList: reads the animations that a unit can play on the path.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AInteriorAnimatingPathData.h"
#include "AAnimatableObject.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AAnimatableObjectType.h"

void AInteriorAnimatingPathData::LoadAnimationList(AUnitBuilding& building, Toshi::TQList<AAnimationItem>& items, const PPropertyValue* value)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PProperties* properties = value->GetProperties();
    const PProperties* section;
    int index = 0;
    while ((section = AUnitFactoryUnitType::GetSubSection("Anim", index, properties)) != 0)
    {
        index++;
        Toshi::TPCString startAnim;
        Toshi::TPCString endAnims[3];       // for a unit that feels neither good nor bad, for a good and for a bad feeling
        int weight = 1;
        int flags = 0;
        AUnitFactoryUnitType::GetUnitAttribute(startAnim, "StartAnim", section);
        if (AUnitFactoryUnitType::GetUnitAttribute(endAnims[0], "EndAnim", section))
        {
            for (int i = 1; i < 3; i++)
            {
                endAnims[i] = endAnims[0];
            }
        }
        AUnitFactoryUnitType::GetUnitAttribute(endAnims[0], "EndAnimGeneral", section);
        AUnitFactoryUnitType::GetUnitAttribute(endAnims[1], "EndAnimGood", section);
        AUnitFactoryUnitType::GetUnitAttribute(endAnims[2], "EndAnimBad", section);
        AUnitFactoryUnitType::GetUnitAttribute(weight, "Weight", section);
        int play;
        if (AUnitFactoryUnitType::GetUnitAttribute(play, "PlayGeneral", section) && play > 0)
        {
            flags |= 1;
        }
        if (AUnitFactoryUnitType::GetUnitAttribute(play, "PlayGood", section) && play > 0)
        {
            flags |= 2;
        }
        if (AUnitFactoryUnitType::GetUnitAttribute(play, "PlayBad", section) && play > 0)
        {
            flags |= 4;
        }
        int loopForever = 0;
        AUnitFactoryUnitType::GetUnitAttribute(loopForever, "LoopForever", section);
        int dontStopAnimAtEnd = 0;
        AUnitFactoryUnitType::GetUnitAttribute(dontStopAnimAtEnd, "DontStopAnimAtEnd", section);
        AUnitFactoryUnitType::GetUnitAttribute(flags, "Flags", section);

        Toshi::TCString startName(startAnim.GetCString());
        OBJECT_ANIM_STATES state = AAnimatableObjectType::FindState(startName);
        AAnimationItem* item = new AAnimationItem;
        item->m_eAnimState = state;
        item->m_oStartAnim = pool->Get(startName);
        for (int j = 0; j < 3; j++)
        {
            Toshi::TCString endName(endAnims[j].GetCString());
            if (AAnimatableObjectType::FindState(endName) != 0x32)
            {
                item->m_aoEndAnims[j] = pool->Get(endName);
            }
        }
        item->m_ucProbability = weight;
        unsigned char states = flags;
        if (loopForever)
        {
            states |= 0x08;
        }
        if (dontStopAnimAtEnd)
        {
            states |= 0x10;
        }
        item->m_ucStates = states;
        items.InsertTail(item);
    }
}
