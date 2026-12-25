// AGUIRenderObject: drawing and updating the 3D scene of the widget.
#include "AGUIRenderObject.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TGUIRectangle.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TScene.h"
#include "TViewport.h"
#include "TLightingNode.h"

extern AApplication g_oTheApp;

AGUIRenderObject::~AGUIRenderObject()
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Clear();
    m_apLights[0]->DestroyResource();
    if (m_pScene)
    {
        renderer->DestroyResource(m_pScene);
        m_pScene = 0;
    }
}

bool AGUIRenderObject::OnPaint(Toshi::TGUIDisplayContext* context)
{
    Toshi::TGUIRectangle rectangle(GetXPos(), GetYPos(), GetWidth(), GetHeight());
    TransformWidgetToDevice(0, 0, rectangle.m_iX, rectangle.m_iY);
    SetViewRectangle(rectangle);
    SetViewportVisible(true);
    return true;
}

bool AGUIRenderObject::OnUpdate(float deltaTime)
{
    for (int i = 0; i < m_oAnimatables.Count(); i++)
    {
        m_oAnimatables[i]->UpdateAnims(deltaTime, 0);
    }
    return true;
}

void AGUIRenderObject::OnRender(float deltaTime)
{
    if (GetWidth() > 0 && GetHeight() > 0)
    {
        m_pScene->Begin();
        m_pScene->Update(deltaTime);
        m_pScene->Render();
        m_pScene->End();
    }
    SetViewportVisible(false);
}

void AGUIRenderObject::ForceModelUpdate()
{
    for (int i = 0; i < m_oAnimatables.Count(); i++)
    {
        m_oAnimatables[i]->UpdateAllBones();
    }
}
