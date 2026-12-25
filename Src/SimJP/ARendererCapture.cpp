// ARenderer: the capture of the screen, the movies and the loading message.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ARenderer.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ACamera.h"
#include "AGUISystem.h"
#include "AMoviePlayer.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AWeatherManager.h"
#include "TLString.h"
#include "TRenderCapture.h"
#include "TRenderContext.h"
#include "TRenderInterface.h"
#include "TVector.h"

extern AApplication g_oTheApp;

bool ARenderer::OnUpdateKernelPaused()
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->Update(0.0f);
    return TTask::OnUpdateKernelPaused();
}

void ARenderer::SetLoadingMessage(Toshi::TLString message)
{
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentHUDState().SetStatusMessage(message);
    OnUpdate(1.0f / 30.0f);
}

void ARenderer::SetBackgroundColour(unsigned char red, unsigned char green, unsigned char blue)
{
    if (m_pSkyViewport)
    {
        m_pSkyViewport->SetBackgroundColour(red, green, blue, 255);
    }
    if (m_pViewport)
    {
        m_pViewport->SetBackgroundColour(red, green, blue, 255);
    }
}

void ARenderer::ConvertScreenCoordsToWorldCoords(const ACamera* camera, const Toshi::TVector2& screen, Toshi::TVector3& origin, Toshi::TVector3& direction)
{
    const Toshi::TVector3& position = camera->GetPosition();
    const Toshi::TQuaternion& orientation = camera->GetOrientation();
    ConvertScreenCoordsToWorldCoords(position, orientation, screen, origin, direction);
}

bool ARenderer::RequestScreenCapture(unsigned int width, unsigned int height)
{
    m_uiCaptureWidth = width;
    m_uiCaptureHeight = height;
    switch (m_iScreenCaptureState)
    {
    case 0:
        m_iScreenCaptureState = 1;
        return true;
    case 1:
    case 2:
    case 3:
    case 4:
        if (m_pScreenCapture)
        {
            Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
            m_pScreenCapture->Destroy();
            renderer->DestroyCapture(m_pScreenCapture);
        }
        m_iScreenCaptureState = 1;
        m_pScreenCapture = 0;
        return true;
    }
    return false;
}

void ARenderer::UpdateMovie(float deltaTime)
{
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    g_oTheApp.GetRootTask()->GetRootStateController();
    if (movie && movie->IsMoviePlaying() == true)
    {
        g_oTheApp.GetRootTask()->GetRootStateController();
        movie->Update(deltaTime);
    }
}

ARenderer::MoviePlayerState ARenderer::RenderMovie(float deltaTime)
{
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    g_oTheApp.GetRootTask()->GetRootStateController();
    if (movie && movie->IsMoviePlaying())
    {
        g_oTheApp.GetRootTask()->GetRootStateController();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        movie->Render_BackBufferBlit();
        return static_cast<MoviePlayerState>(1);
    }
    return static_cast<MoviePlayerState>(0);
}

void ARenderer::RenderSky(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event)
{
    Toshi::TRenderContext* context = Toshi::TRenderInterface::GetRenderer()->GetCurrentRenderContext();
    bool renderWorld = g_oTheApp.GetRootTask()->IsRenderWorld();
    context->SetModelViewMatrix(context->GetWorldViewMatrix());
    if (renderWorld && AParkManager::GetWeatherManager())
    {
        AParkManager::GetWeatherManager()->RenderSky();
    }
}

void ARenderer::CheckScreenCapture(Toshi::TRenderInterface* renderer)
{
    switch (m_iScreenCaptureState)
    {
    case 1:
        m_pScreenCapture = renderer->CreateCapture();
        m_pScreenCapture->Create(static_cast<Toshi::TRenderCapture::FORMAT>(0), m_uiCaptureWidth, m_uiCaptureHeight);
        m_pScreenCapture->Request();
        m_iScreenCaptureState = 2;
        break;
    case 2:
        if (m_pScreenCapture->Poll())
        {
            m_iScreenCaptureState = 3;
            if (m_pScreenCaptureBuffer)
            {
                delete[] m_pScreenCaptureBuffer;
            }
            unsigned int size = m_uiCaptureWidth * 4 * m_uiCaptureHeight;
            m_pScreenCaptureBuffer = new unsigned char[size];
            Toshi::TSystem::MemCopy(m_pScreenCaptureBuffer, m_pScreenCapture->ObtainBuffer(), size);
            m_pScreenCapture->Destroy();
            renderer->DestroyCapture(m_pScreenCapture);
            m_pScreenCapture = 0;
        }
        break;
    }
}
