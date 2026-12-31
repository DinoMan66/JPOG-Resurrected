// AWeatherManager: destruction. In a file of its own: the original calls the destructors of the weather values and the rain out of line.
#include "AWeatherManager.h"
#include "ASimJPRiverGeneration.h"
#include "ASky.h"
#include "TNewDelete.h"
#include "TVector.h"
#include "TShader.h"
#include "TSysShader.h"

AWeatherManager::~AWeatherManager()
{
    delete m_apLightning[0];
    delete m_apLightning[1];
    delete m_apLightning[2];
    delete m_pRain;
    delete m_pSky;
    if (m_unk2A0)
    {
        m_unk2A0->DestroyResource();
    }
    if (m_unk2A4)
    {
        m_unk2A4->DestroyResource();
    }
    if (m_unk2AC)
    {
        m_unk2AC->DestroyResource();
    }
    if (m_unk2A8)
    {
        m_unk2A8->DestroyResource();
    }
    delete[] m_unk2B0;
    SetBackGroundColour(Toshi::TVector3::VEC_ZERO);
}
