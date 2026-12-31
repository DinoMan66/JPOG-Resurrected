// AWeatherManager: the start of a tornado.
#include "AWeatherManager.h"
#include "AEnvironmentManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "AMusicManager.h"
#include "ASoundManager.h"
#include "TRandom.h"

extern AEnvironmentManager* g_85005c;
extern AApplication g_oTheApp;
extern int g_8c5724;    // how far from the edge of the terrain a tornado may start

// The tornado starts at a random place near one of the four edges and heads for the centre of the park
void AWeatherManager::InitTornado()
{
    m_fEndWaterHeight = 0.0f;
    m_fEndGrassMod = 1.0f;
    g_85005c->SetGlobalButterflyMag(0.0f, m_fEndOfFade);
    if (m_oTornado.Get() == 0 || m_oTornado.Get()->m_pUnit == 0)
    {
        m_fNextWeatherTime += g_oTheApp.GetRootTask()->GetRandom().GetFloat() * 90.0f;
        ASimJPTerrain* terrain = AParkManager::GetTerrain();
        Toshi::TVector3 position = Toshi::TVector3::VEC_ZERO;
        Toshi::TVector3 centre(terrain->GetHeightField()->GetFieldSizeX() / 2, 0.0f, terrain->GetHeightField()->GetFieldSizeZ() / 2);
        Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
        int border = g_8c5724;
        switch (random.GetInt(4))
        {
        case 0:
            position.x = random.GetInt(terrain->GetHeightField()->GetFieldSizeX());
            position.z = terrain->GetHeightField()->GetFieldSizeZ() - random.GetInt(border) - 1;
            break;
        case 1:
            position.x = random.GetInt(terrain->GetHeightField()->GetFieldSizeX());
            position.z = random.GetInt(border);
            break;
        case 2:
            position.x = random.GetInt(border);
            position.z = random.GetInt(terrain->GetHeightField()->GetFieldSizeZ());
            break;
        case 3:
            position.x = terrain->GetHeightField()->GetFieldSizeX() - random.GetInt(border) - 1;
            position.z = random.GetInt(terrain->GetHeightField()->GetFieldSizeZ());
            break;
        }
        Toshi::TVector3 direction = centre;
        direction.Subtract(position);
        direction.Normalise();
        if (m_oTornado.Get() == 0)
        {
            AUnit* tornado = AUnitManager::GetUnitManager()->CreateUnit("Tornado", position, direction);
            if (tornado != 0)
            {
                m_oTornado = tornado->m_oProxy;
            }
        }
        AParkManager::GetParkManager()->TriggerTornadoPopup();
    }
    AMusicManager::GetInstance()->PlayTrack(static_cast<AMusic::MUSICID>(0x15), 0);
    ASoundManager::GetInstance()->PlaySound(0x21b);
}
