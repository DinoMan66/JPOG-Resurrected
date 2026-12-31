// AUnitDinosaur: what the weather does to the drives of the dinosaurs.
#include "AUnitDinosaur.h"

extern float g_8c5230;
extern float g_8c5234;
extern float g_8c5238;
extern float g_8c523c;
extern float g_8c5240;

float AUnitDinosaur::sm_fDriveModifers[2][3][13];
AUnitDinosaur::EDINOWEATHERBIAS AUnitDinosaur::sm_eWeatherBias;

void __stdcall AUnitDinosaur::SetWeatherBias(AWeatherManager::WEATHERTYPE weather)
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 13; k++)
            {
                sm_fDriveModifers[i][j][k] = 1.0f;
            }
        }
    }
    switch (weather)
    {
    case AWeatherManager::WEATHER_HEATWAVE:
        sm_fDriveModifers[0][2][1] = g_8c5230;
        sm_fDriveModifers[0][2][5] = g_8c5234;
        sm_fDriveModifers[1][2][1] = g_8c5230;
        sm_fDriveModifers[1][2][5] = g_8c5234;
        sm_eWeatherBias = WEATHERBIAS_DRY;
        return;
    case AWeatherManager::WEATHER_LIGHTRAIN:
    case AWeatherManager::WEATHER_HEAVYRAIN:
        sm_fDriveModifers[0][1][5] = g_8c5238;
        sm_fDriveModifers[0][1][6] = g_8c523c;
        sm_fDriveModifers[1][1][7] = g_8c5240;
        sm_eWeatherBias = WEATHERBIAS_WET;
        return;
    }
    sm_eWeatherBias = WEATHERBIAS_NONE;
}
