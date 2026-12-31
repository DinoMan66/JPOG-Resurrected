// AWallManager: draws one part of a fence.
#define TOSHI_MATRIX_SET_INLINED
#include "AWallManager.h"
#include "ABlockPath.h"
#include "AWallUnitNode.h"
#include "TGFXFileInstanceObject.h"
#include "TScene.h"
#include "TTransformObject.h"
#include "TVector.h"

void AWallManager::RenderModel(AWallUnitNode* node)
{
    Toshi::TGFXFileInstanceObject* model = m_apWallModels[node->m_eType];
    Toshi::TTransformObject* transform = model->GetTransformObject();
    static Toshi::TMatrix44 s_oModelToWorld(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    s_oModelToWorld.m_f11 = -ABlockPath::m_avDir[node->m_eDir].y;
    s_oModelToWorld.m_f13 = ABlockPath::m_avDir[node->m_eDir].x;
    s_oModelToWorld.m_f21 = -ABlockPath::m_avDir[node->m_eDir].x;
    s_oModelToWorld.m_f23 = -ABlockPath::m_avDir[node->m_eDir].y;
    s_oModelToWorld.m_f41 = node->m_oPosition.x;
    s_oModelToWorld.m_f42 = node->m_oPosition.y;
    s_oModelToWorld.m_f43 = node->m_oPosition.z;
    transform->SetMatrix(s_oModelToWorld);
    transform->Render(*g_850464);
}
