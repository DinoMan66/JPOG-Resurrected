// ATreeAnalyserComponent: the setting from PhtScore.ini.
#include "AComponentClasses.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void ATreeAnalyserComponent::LoadAnalyserSettings()
{
    PPropertyReader reader;
    PProperties settings;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (reader.Load(Toshi::TCString("Data/PhtScore.ini"), settings) == false)
    {
        return;
    }
    const PPropertyValue* section = settings.GetProperty(pool->Get("TreeAnalyserComponent"));
    if (!section)
    {
        reader.Close();
        return;
    }
    const PPropertyValue* count = section->GetProperties()->GetProperty(pool->Get("FullScoreTreeCount"));
    if (count)
    {
        sm_fFullScoreTreeCount = count->GetFloat();
    }
    reader.Close();
}