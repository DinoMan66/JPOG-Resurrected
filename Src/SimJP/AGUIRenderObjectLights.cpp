// AGUIRenderObject: the lights of the 3D scene; the first one stays when the scene is cleared.
#define TOSHI_MATRIX_SET_INLINED
#include "AGUIRenderObject.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TLightingNode.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TTransformObject.h"

extern AApplication g_oTheApp;

// The light directions, light colours and ambient colour of the first light
extern Toshi::TMatrix44 g_852920;
extern Toshi::TMatrix44 g_852960;
extern Toshi::TVector4 g_8529a0;

// Deletes the objects and all lights but the first, which gets its first values again
void AGUIRenderObject::Clear()
{
    int i;
    for (i = 0; i < m_oAnimatables.Count(); i++)
    {
        delete m_oAnimatables[i];
    }
    m_oAnimatables.SetCount(0);
    for (i = 1; i < m_apLights.Count(); i++)
    {
        m_apLights[i]->DestroyResource();
    }
    m_apLights.SetCount(1);
    m_apLights[0]->SetLightDirectionMatrix(g_852920);
    m_apLights[0]->SetLightColourMatrix(g_852960);
    m_apLights[0]->SetAmbientColour(g_8529a0);
}

// An ambient light. Returns its index
int AGUIRenderObject::AddLight(const Toshi::TVector3& colour)
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Toshi::TLightingNode* light = static_cast<Toshi::TLightingNode*>(renderer->CreateResource(&Toshi::TLightingNode::m_sClass, 0, m_pTransform));
    Toshi::TMatrix44 lightColour(0.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f);
    light->SetLightDirectionMatrix(g_852920);
    light->SetLightColourMatrix(lightColour);
    light->SetAmbientColour(colour.x, colour.y, colour.z);
    m_apLights.Add(light);
    return m_apLights.Count() - 1;
}

// A directional light. Returns its index
int AGUIRenderObject::AddLight(const Toshi::TVector3& colour, const Toshi::TVector3& direction)
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Toshi::TLightingNode* light = static_cast<Toshi::TLightingNode*>(renderer->CreateResource(&Toshi::TLightingNode::m_sClass, 0, m_pTransform));
    Toshi::TMatrix44 lightColour(colour.x, colour.y, colour.z, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 0.0f, 0.0f);
    Toshi::TMatrix44 lightDirection(direction.x, direction.y, direction.z, 0.0f,
                                    0.0f, 0.0f, 0.0f, 0.0f,
                                    0.0f, 0.0f, 0.0f, 0.0f,
                                    0.0f, 0.0f, 0.0f, 0.0f);
    light->SetLightDirectionMatrix(lightDirection);
    light->SetLightColourMatrix(lightColour);
    m_apLights.Add(light);
    return m_apLights.Count() - 1;
}
