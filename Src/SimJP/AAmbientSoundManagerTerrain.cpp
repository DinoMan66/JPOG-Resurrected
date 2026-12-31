// AAmbientSoundManager: the sounds of one kind of terrain. Apart from ASoundSetting's functions, which this calls out of line.
#include "AAmbientSoundManager.h"
#include "PProperties.h"
#include "PPropertyName.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TMath.h"
#include "TSystem.h"

// The sounds are the sections Sound.0, Sound.1 and so on, each with a name and a chance in percent
bool AAmbientSoundManager::LoadTerrainSubGroup(ASoundSetting& setting, PProperties* properties)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    const PPropertyValue* value = properties->GetProperty(pool->Get("NumSounds"));
    if (value != 0)
    {
        int soundCount = value->GetInteger();
        setting.SetNumSounds(soundCount);
        if (soundCount == 0)
        {
            return true;
        }
        Toshi::TCString number;
        Toshi::TCString sectionName("Sound");
        for (int i = 0; i < soundCount; i++)
        {
            number.Format("%i", i);
            PPropertyName name(pool->Get(sectionName), pool->Get(number));
            const PPropertyValue* section = properties->GetProperty(name);
            if (section != 0)
            {
                const PProperties* soundProperties = section->GetProperties();
                float chance = 1.0f;
                const PPropertyValue* chanceValue = soundProperties->GetProperty(pool->Get("Chance"));
                if (chanceValue != 0)
                {
                    chance = chanceValue->GetInteger() / 100.0f;
                }
                Toshi::TMath::Clip(chance, 0.0f, 1.0f);
                const PPropertyValue* nameValue = soundProperties->GetProperty(pool->Get("Name"));
                if (nameValue != 0)
                {
                    setting.SetSound(i, nameValue->GetTPCString(), chance);
                }
            }
        }
    }
    return true;
}
