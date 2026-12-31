// AFossilHuntGround: a list of dinosaurs from the fossil hunt file.
#include "AFossilHuntGround.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

// The value is an array of names; the list gets their indices
bool AFossilHuntGround::LoadDinoList(const Toshi::TPCString& name, Toshi::TArray<int>& dinosaurs, PProperties* properties)
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    const PPropertyValue* value = properties->GetRequiredProperty(name, PPropertyValue::TYPE_ARRAY);
    if (value)
    {
        PPropertyValueArray* names = value->GetArray();
        dinosaurs.SetCount(names->Count());
        for (int i = 0; i < names->Count(); i++)
        {
            PPropertyValue& dinosaurName = (*names)[i];
            if (dinosaurName.GetType() != PPropertyValue::TYPE_TPCSTRING)
            {
                return false;
            }
            int dinosaur = dinoList->FindDinosaur(dinosaurName.GetTPCString());
            if (dinosaur == -1)
            {
                return false;
            }
            dinosaurs[i] = dinosaur;
        }
        return true;
    }
    return false;
}
