// AWeatherManager: the end of the task.
#include "AWeatherManager.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"

void AWeatherManager::OnDestroy()
{
    Toshi::TGrassShader* grassShader = AParkManager::GetTerrain()->GetGrassShader();
    if (grassShader != 0)
    {
        grassShader->m_unk54 = 0;
    }
    if (m_pSky != 0)
    {
        m_pSky->Destroy();
        delete m_pSky;
        m_pSky = 0;
    }
}
