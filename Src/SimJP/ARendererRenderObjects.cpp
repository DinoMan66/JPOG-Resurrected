// ARenderer: construction and the list of the user interface's models.
#define TOSHI_PRILIST_NOT_INLINED
#include "ARenderer.h"

ARenderer::ARenderer()
    : m_pViewport(0), m_pSkyScene(0), m_pSkyViewport(0), m_fFarClip(160.0f), m_iScreenCaptureState(0), m_pScreenCapture(0), m_pScreenCaptureBuffer(0),
      m_pWaterShader(0), m_oPreRenderEmitter(this)
{
}

ARenderer::~ARenderer()
{
}

void ARenderer::AddRenderObject(AGUIRenderObject* object, int priority)
{
    m_oRenderObjects.Insert(object, priority);
}

void ARenderer::RemoveRenderObject(AGUIRenderObject* object)
{
    object->Remove();
}
