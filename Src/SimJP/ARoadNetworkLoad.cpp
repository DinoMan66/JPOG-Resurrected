// ARoadNetwork: the kinds of things that stand along a road.
#include "ARoadNetwork.h"
#include "ARoadAddonType.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TNewDelete.h"
#include "TSystem.h"

void ARoadNetwork::LoadAddonNames()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString fileName("Data/RoadAdd.ini");
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(fileName, properties))
    {
        return;
    }
    const PPropertyValue* value = properties.GetProperty(pool->Get("Types"));
    const PProperties* types = value->GetProperties();
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = types->Begin(); it != types->GetPropertySet().End(); ++it)
    {
        const PProperties* section = it->GetValue()->GetProperties();
        ARoadAddonType* type = new ARoadAddonType;
        type->Initialise(section);
        m_apAddonTypes.Add(type);
    }
}
