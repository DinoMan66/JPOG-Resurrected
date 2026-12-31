// ARenderer (SimJP.exe): draws the park.
#ifndef ARENDERER_H
#define ARENDERER_H
#include "AGUIRenderObject.h"
#include "TObject.h"
#include "TTask.h"
#include "TViewport.h"

namespace Toshi
{
class TLString;
class TQuaternion;
class TRenderCapture;
class TTerrainSection;
class TVector2;
class TVector3;
class TViewport;
class TWaterShader;
}

using Toshi::TClass;
using Toshi::TObject;

class ACamera;
class AOptions;
class AOptionLoadEvent;
class AGUIRenderObject;

class ARenderer : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ARenderer)

public:
    ARenderer();
    virtual ~ARenderer();

public:
    class PreRenderEvent
    {
    };

    enum MoviePlayerState { };

    float GetLastRenderTime();
    float GetCurrentRenderTime();
    Toshi::TWaterShader* GetWaterShader();
    bool DidScreenCaptureFail();
    bool IsScreenCaptureReady();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TEmitter<ARenderer, ARenderer::PreRenderEvent>& GetPreRenderEmitter()
    {
        return m_oPreRenderEmitter;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TViewport* GetViewport()
    {
        return m_pViewport;
    }
    float GetFarClip();
    // In-class inline: ARootTask::LoadGameController writes the member directly.
    __declspec(dllexport) float SetFarClip(float farClip)
    {
        float previous = m_fFarClip;
        m_fFarClip = farClip;
        return previous;
    }
    void RenderSea(Toshi::TTerrainSection* section);
    unsigned char* GetScreenCaptureBuffer();
    void InitialiseWindow();
    virtual void OnDestroy();

private:
    // vtable slots 13 and 14, called by RenderHandler and RenderSkyHandler.
    virtual void Render(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);
    virtual void RenderSky(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);
    static bool __stdcall RenderSkyHandler(ARenderer* renderer, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);
    static bool __stdcall RenderHandler(ARenderer* renderer, Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);

private:
    /* 0x24 */ float m_fLastRenderTime;
    /* 0x28 */ float m_fCurrentRenderTime;
    /* 0x2C */ Toshi::TViewport* m_pViewport;
    /* 0x30 */ Toshi::TScene* m_pSkyScene;               // name: string "SkyScene"
    /* 0x34 */ Toshi::TViewport* m_pSkyViewport;         // name: guess (SetBackgroundColour sets both)
    /* 0x38 */ float m_fFarClip;
    /* 0x3C */ int m_iScreenCaptureState;
    /* 0x40 */ Toshi::TRenderCapture* m_pScreenCapture; // name: caller (RequestScreenCapture)
    /* 0x44 */ unsigned char* m_pScreenCaptureBuffer;
    /* 0x48 */ unsigned int m_uiCaptureWidth;           // names: caller (RequestScreenCapture)
    /* 0x4C */ unsigned int m_uiCaptureHeight;
    /* 0x50 */ Toshi::TWaterShader* m_pWaterShader;
    // OnCreate connects the three listeners (names invented).
    /* 0x54 */ Toshi::TListener<ARenderer, Toshi::TViewport, Toshi::TViewport::RenderEvent> m_oRenderListener;
    /* 0x68 */ Toshi::TListener<ARenderer, Toshi::TViewport, Toshi::TViewport::RenderEvent> m_oRenderSkyListener;
    /* 0x7C */ Toshi::TListener<ARenderer, AOptions, AOptionLoadEvent> m_oOptionLoadListener;
    /* 0x90 */ Toshi::TEmitter<ARenderer, PreRenderEvent> m_oPreRenderEmitter;

public:
    bool DeserialiseOptions(AOptions& options);
    bool SerialiseOptions(AOptions& options);
    void FreeScreenCaptureBuffer();
    void AddRenderObject(AGUIRenderObject* object, int priority);

private:
    static const Toshi::TMatrix44 ms_mLightDir;
    static const Toshi::TMatrix44 ms_mLightCol;

    static bool __stdcall OnOptionLoad(ARenderer* renderer, AOptions* options, AOptionLoadEvent* event);

private:
    /* 0x9C */ Toshi::TPriList<AGUIRenderObject> m_oRenderObjects;
public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual bool OnUpdateKernelPaused();

private:
    void ThrowPreRenderEvents();

public:
    void ConvertScreenCoordsToWorldCoords(ACamera const *, Toshi::TVector2 const &, Toshi::TVector3 &, Toshi::TVector3 &);
    void ConvertScreenCoordsToWorldCoords(Toshi::TVector3 const &, Toshi::TQuaternion const &, Toshi::TVector2 const &, Toshi::TVector3 &, Toshi::TVector3 &);

public:
    void SetLoadingMessage(Toshi::TLString);
    void SetBackgroundColour(unsigned char, unsigned char, unsigned char);
    bool RequestScreenCapture(unsigned int, unsigned int);
    void UpdateMovie(float);

private:
    MoviePlayerState RenderMovie(float);

public:
    void ConvertToScreenCoords(Toshi::TVector3 &);
    bool ConvertToScreenCoords(ACamera const *, Toshi::TVector3 const &, Toshi::TVector2 &);

public:
    void RemoveRenderObject(AGUIRenderObject*);

public:
    void LeaveInGameState();

private:
    void CheckScreenCapture(Toshi::TRenderInterface*);

    static Toshi::TTerrainSection* ms_pStartOfSectionList;
};

#endif
