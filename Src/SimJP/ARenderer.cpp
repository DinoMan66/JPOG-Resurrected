// ARenderer: draws the park.
#include "ARenderer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ARenderer)

float ARenderer::GetLastRenderTime()
{
    return m_fLastRenderTime;
}

float ARenderer::GetCurrentRenderTime()
{
    return m_fCurrentRenderTime;
}

Toshi::TWaterShader* ARenderer::GetWaterShader()
{
    return m_pWaterShader;
}

bool ARenderer::DidScreenCaptureFail()
{
    return m_iScreenCaptureState == 4;
}

bool ARenderer::IsScreenCaptureReady()
{
    return m_iScreenCaptureState == 3;
}

float ARenderer::GetFarClip()
{
    return m_fFarClip;
}

float ARenderer::SetFarClip(float farClip)
{
    float previous = m_fFarClip;
    m_fFarClip = farClip;
    return previous;
}

void ARenderer::RenderSea(Toshi::TTerrainSection* section)
{
}

unsigned char* ARenderer::GetScreenCaptureBuffer()
{
    return m_pScreenCaptureBuffer;
}

void ARenderer::InitialiseWindow()
{
}

bool __stdcall ARenderer::OnOptionLoad(ARenderer* renderer, AOptions* options, AOptionLoadEvent* event)
{
    renderer->DeserialiseOptions(*options);
    renderer->SerialiseOptions(*options);
    return true;
}

bool __stdcall ARenderer::RenderSkyHandler(ARenderer* renderer, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    renderer->RenderSky(viewport, event);
    return true;
}

bool __stdcall ARenderer::RenderHandler(ARenderer* renderer, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    renderer->Render(viewport, event);
    return true;
}

void ARenderer::FreeScreenCaptureBuffer()
{
    if (m_pScreenCaptureBuffer)
    {
        delete m_pScreenCaptureBuffer;
        m_pScreenCaptureBuffer = 0;
    }
    m_iScreenCaptureState = 0;
}

void ARenderer::OnDestroy()
{
    m_oOptionLoadListener.Disconnect();
    m_oRenderListener.Disconnect();
    m_oRenderSkyListener.Disconnect();
    TTask::OnDestroy();
}
