// ACamera: the size of the screen for the interface and for the renderer.
#include "ACamera.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TMath.h"
#include "TRenderContext.h"

void ACamera::GetGuiScreenSize(Toshi::TVector2& size)
{
    Toshi::TGUIScreen* screen = g_oApplication.GetRootTask()->GetGUISystem()->GetScreen();
    int width = screen->GetWidth();
    int height = screen->GetHeight();
    size.x = static_cast<float>(width);
    size.y = static_cast<float>(height);
}

void ACamera::ConvertGuiScreenToRenderScreen(const Toshi::TVector2& guiPoint, Toshi::TVector2& renderPoint)
{
    Toshi::TVector2 guiSize;
    Toshi::TVector2 renderSize;
    GetGuiScreenSize(guiSize);
    GetRenderScreenSize(renderSize);
    renderPoint = guiPoint;
    renderPoint.Divide(guiSize);
    renderPoint.Multiply(renderSize);
    Toshi::TMath::Clip(renderPoint.x, 0.0f, renderSize.x);
    Toshi::TMath::Clip(renderPoint.y, 0.0f, renderSize.y);
}

void ACamera::ConvertRenderScreenToGuiScreen(const Toshi::TVector2& renderPoint, Toshi::TVector2& guiPoint)
{
    Toshi::TVector2 guiSize;
    Toshi::TVector2 renderSize;
    GetGuiScreenSize(guiSize);
    GetRenderScreenSize(renderSize);
    guiPoint = renderPoint;
    guiPoint.Divide(renderSize);
    guiPoint.Multiply(guiSize);
    Toshi::TMath::Clip(guiPoint.x, 0.0f, guiSize.x);
    Toshi::TMath::Clip(guiPoint.y, 0.0f, guiSize.y);
}

void ACamera::GetRenderScreenSize(Toshi::TVector2& size)
{
    Toshi::TRenderContext* context = g_oApplication.GetRootTask()->GetARenderer()->GetViewport()->GetRenderContext();
    size.x = context->GetViewportParameters().fWidth;
    size.y = context->GetViewportParameters().fHeight;
}
