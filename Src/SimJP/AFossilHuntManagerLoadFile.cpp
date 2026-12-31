// AFossilHuntManager::Load: the hunting grounds, ground sets and settings from the fossil hunt file.
#include "AFossilHuntManager.h"
#include "AApplication.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "ARootTask.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

bool AFossilHuntManager::Load(const char* fileName)
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load(fileName, properties) == false)
    {
        return false;
    }
    m_oHuntGrounds.DeleteAll();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString huntingGroundName = pool->Get("HuntingGround");
    Toshi::TPCString huntingGroundSetName = pool->Get("HuntingGroundSet");
    Toshi::TPCString dataName = pool->Get("Data");
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.GetPropertySet().End(); ++it)
    {
        if (it->GetName().GetName() == dataName)
        {
            // The settings for this SKU, or the ones for every SKU
            Toshi::TPCString sku = g_oTheApp.GetRootTask()->GetSkuString();
            const PPropertyValue* data = it->GetValue()->GetProperties()->GetProperty(sku);
            if (!data)
            {
                static Toshi::TPCString s_oAll = Toshi::TSystem::GetCStringPool()->Get("all");
                data = it->GetValue()->GetProperties()->GetProperty(s_oAll);
            }
            LoadData(data->GetProperties());
        }
        else if (it->GetName().GetName() == huntingGroundName)
        {
            AFossilHuntGround* ground = new AFossilHuntGround;
            const PPropertyValue* value = it->GetValue();
            if (value->GetType() == PPropertyValue::TYPE_PROPS)
            {
                ground->Load(it->GetName().GetSubName(), const_cast<PProperties*>(value->GetProperties()), this);
                m_oHuntGrounds.InsertTail(ground);
            }
        }
        else if (it->GetName().GetName() == huntingGroundSetName)
        {
            AFossilHuntGroundSet* groundSet = new AFossilHuntGroundSet;
            const PPropertyValue* value = it->GetValue();
            if (value->GetType() == PPropertyValue::TYPE_PROPS)
            {
                groundSet->Load(it->GetName().GetSubName(), const_cast<PProperties*>(value->GetProperties()), this);
                m_oGroundSets.InsertTail(groundSet);
            }
        }
    }
    AssignDinosaurs();
    return true;
}
