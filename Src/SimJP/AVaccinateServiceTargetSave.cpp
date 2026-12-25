// AVaccinateServiceTarget: saving and loading.
#include "AVaccinateServiceTarget.h"
#include "ASaveData.h"

bool AVaccinateServiceTarget::Serialise(ASaveData& data)
{
    AServiceTarget::Serialise(data);
    int numDiseaseTypes = 7;
    data.PutValue("NumDiseaseTypes", numDiseaseTypes);
    data.PutValue("Vaccine", m_abVaccinate, 7);
    return true;
}

bool AVaccinateServiceTarget::Deserialise(ASaveData& data)
{
    AServiceTarget::Deserialise(data);
    int numDiseaseTypes;
    data.GetValue("NumDiseaseTypes", numDiseaseTypes);
    data.GetValue("Vaccine", m_abVaccinate, 7);
    return true;
}
