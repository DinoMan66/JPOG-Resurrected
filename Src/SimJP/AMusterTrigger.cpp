// AMusterTrigger: a trigger that wants dinosaurs of certain kinds in its area.
#include "AMusterTrigger.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ASaveData.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AMusterTrigger::AMusterTrigger()
{
}

AMusterTrigger::~AMusterTrigger()
{
    m_oDinoTypes.DeleteAll();
}

void AMusterTrigger::AddRequiredDinoType(const Toshi::TCString& type, const int& count)
{
    AMusterDinoType* dinoType = new AMusterDinoType;
    dinoType->m_sType = type;
    dinoType->m_iCount = count;
    m_oDinoTypes.InsertTail(dinoType);
}

bool AMusterTrigger::Deserialise(ASaveData& data)
{
    AAreaTrigger::Deserialise(data);
    data.f6ac380(m_oDinoTypes);
    return true;
}

bool AMusterTrigger::Serialise(ASaveData& data)
{
    AAreaTrigger::Serialise(data);
    data.f6ac670(m_oDinoTypes);
    return true;
}

int AMusterTrigger::GetDinoCount(const Toshi::TPCString& typeName)
{
    Toshi::TNodeList<AUnitProxyNode>& dinosaurs = g_oTheApp.GetRootTask()->GetUnitManager()->GetTypeLookupList(static_cast<AUnitManager::UnitSortingListType>(0));
    Toshi::TVector2 position = Toshi::TVector2::VEC_ZERO;
    int count = 0;
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = dinosaurs.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(dinosaurs.End()); ++it)
    {
        AUnit* unit = it->GetUnit();
        if (unit && !unit->IsUnitDead())
        {
            position.SetXZFromVector3(unit->m_pSteer->GetPosition());
            if (typeName == unit->GetTypeInfo()->m_oTypeName)
            {
                if (m_oAreaTrigger.IsInsideBox(position, 0.0f, Toshi::TVector2::VEC_ZERO))
                {
                    count++;
                }
            }
        }
    }
    return count;
}
