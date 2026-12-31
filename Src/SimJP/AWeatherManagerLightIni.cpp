// AWeatherManager: the light colours and scales from Light.ini.
#include "AWeatherManager.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TSystem.h"

extern float g_840c80;  // the ambient light of the structures
extern float g_840c84;  // the ambient light of the dinosaurs
extern float g_840c88;

void AWeatherManager::LoadAmbientAndDiffuse()
{
    PPropertyReader reader;
    PProperties properties;
    if (reader.Load("Light.ini", properties) == false)
    {
        return;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PPropertyValue* value = properties.GetProperty(pool->Get("Ambient"));
    PPropertyValueArray* values;
    if (!value || !(values = value->GetArray()))
    {
        return;
    }
    if (values->Count() != 3)
    {
        return;
    }
    Toshi::TVector3 ambient;
    ambient.x = (*values)[0].GetFloat();
    ambient.y = (*values)[1].GetFloat();
    ambient.z = (*values)[2].GetFloat();
    value = properties.GetProperty(pool->Get("Diffuse"));
    if (!value || !(values = value->GetArray()))
    {
        return;
    }
    if (values->Count() != 3)
    {
        return;
    }
    Toshi::TVector3 diffuse;
    diffuse.x = (*values)[0].GetFloat();
    diffuse.y = (*values)[1].GetFloat();
    diffuse.z = (*values)[2].GetFloat();
    value = properties.GetProperty(pool->Get("Scales"));
    if (!value || !(values = value->GetArray()))
    {
        return;
    }
    if (values->Count() != 3)
    {
        return;
    }
    g_840c80 = (*values)[0].GetFloat();
    g_840c84 = (*values)[1].GetFloat();
    g_840c88 = (*values)[2].GetFloat();
    diffuse.Clip(0.0f, 1.0f);
    ambient.Clip(0.0f, 1.0f);
    SetLightColour(ambient, diffuse);
}
