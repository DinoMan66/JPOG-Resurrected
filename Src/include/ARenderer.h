// ARenderer (SimJP.exe): draws the park.
#ifndef ARENDERER_H
#define ARENDERER_H
#include "TObject.h"

namespace Toshi
{
class TTerrainSection;
class TViewport;
class TWaterShader;
}

using Toshi::TClass;
using Toshi::TObject;

class AOptions;
class AOptionLoadEvent;

class ARenderer : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARenderer)

public:
    class PreRenderEvent
    {
    };

    float GetLastRenderTime();
    float GetCurrentRenderTime();
    Toshi::TWaterShader* GetWaterShader();
    bool DidScreenCaptureFail();
    bool IsScreenCaptureReady();
    Toshi::TEmitter<ARenderer, ARenderer::PreRenderEvent>& GetPreRenderEmitter();
    Toshi::TViewport* GetViewport();
    float GetFarClip();
    float SetFarClip(float farClip);
    void RenderSea(Toshi::TTerrainSection* section);
    unsigned char* GetScreenCaptureBuffer();
    void InitialiseWindow();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ float m_fLastRenderTime;
    /* 0x28 */ float m_fCurrentRenderTime;
    /* 0x2C */ Toshi::TViewport* m_pViewport;
    /* 0x30 */ unsigned char m_unk30[8];
    /* 0x38 */ float m_fFarClip;
    /* 0x3C */ int m_iScreenCaptureState;
    /* 0x40 */ unsigned char m_unk40[4];
    /* 0x44 */ unsigned char* m_pScreenCaptureBuffer;
    /* 0x48 */ unsigned char m_unk48[8];
    /* 0x50 */ Toshi::TWaterShader* m_pWaterShader;
    /* 0x54 */ unsigned char m_unk54[0x3C];
    /* 0x90 */ Toshi::TEmitter<ARenderer, PreRenderEvent> m_oPreRenderEmitter;

public:
    bool DeserialiseOptions(AOptions& options);
    bool SerialiseOptions(AOptions& options);
    void FreeScreenCaptureBuffer();

private:
    static bool __stdcall OnOptionLoad(ARenderer* renderer, AOptions* options, AOptionLoadEvent* event);
};

#endif
