// PGUIRenderer.dll: the GUI's display context, render object and font/texture factories.
// Member names follow the exported accessor that reads or writes them.
#ifndef PGUIRENDERER_H
#define PGUIRENDERER_H
#include "TResource.h"
#include "TViewport.h"
#include "TCString.h"
#include "TPString.h"
#include "TGUIDisplayContext.h"
#include "TGUIFontFactory.h"
#include "TGUITextureFactory.h"
#include "TArray.h"
#include "TManagedPtr.h"
#include "TRenderInterface.h"
#include "TVector.h"
#include "TNodeWrapper.h"
#include "TTextureResource.h"
#include "TNodeList.h"

// SimJP.exe imports the constructor (ARegisteredClasses.h defines the macro)
#ifndef PGUIRENDERER_API
#define PGUIRENDERER_API
#else
#define PGUIRENDERER_IMPORTED
#endif

namespace Toshi {

class TViewport;
class TGUIScreen;
class TRenderInterface;
class TSpriteShader;
class TSpriteMaterial;
class TTextureResource;
class TUpdateEvent;

} // namespace Toshi

using Toshi::TClass;
using Toshi::TObject;

class PGUITRFontFactory;
class PGUITRTextureFactory;

class PGUITRDisplayContext;

class PGUITRFontFactory : public Toshi::TGUIFontFactory
{
    TOSHI_DECLARE_CLASS(PGUITRFontFactory)
public:
    // The implicit assignment is in the export table, so the class is exported as a whole
    class __declspec(dllexport) Font
    {
    public:
        Font();
        Font(const Toshi::TPCString& name);
        ~Font();
        const Toshi::TPCString& GetName() const { return m_name; }

    private:
        /* 0x00 */ Toshi::TPCString m_name;
    };

    PGUITRFontFactory();
    virtual ~PGUITRFontFactory();
    virtual int GetFontID(const Toshi::TPCString& name);
    virtual int FindFontID(const Toshi::TPCString& name);
    int GetFontCount() const;
    Font* GetFont(int id) const;
    virtual bool IsFontIDValid(int id) const;
    virtual const Toshi::TPCString& GetFontName(int id) const;
    void Create(PGUITRDisplayContext* context);

private:
    /* 0x04 */ Toshi::TArray<Font*> m_oFonts;
    /* 0x14 */ PGUITRDisplayContext* m_pDisplayContext;
};

class PGUITRTextureFactory : public Toshi::TGUITextureFactory
{
    TOSHI_DECLARE_CLASS(PGUITRTextureFactory)
public:
    class Texture
    {
    public:
        Texture(const Toshi::TPCString& name, PGUITRTextureFactory* factory, bool validate);
        Texture(const Toshi::TPCString& name, PGUITRTextureFactory* factory, Toshi::TSpriteMaterial* material, int width, int height);
        bool IsValidated();
        __declspec(dllexport) Toshi::TSpriteMaterial* GetMaterial() const { return m_pMaterial; }    // inline: InsertRectIntoMesh
        __declspec(dllexport) int GetHeight() { return m_iHeight; }
        __declspec(dllexport) int GetWidth() { return m_iWidth; }
        void SetFlag(TextureFlag flag, bool enable);
        bool GetFlag(TextureFlag flag) const;
        const Toshi::TPCString& GetName() const;
        void Invalidate();
        void Validate();
        ~Texture();

    protected:
        void SetMaterial(Toshi::TSpriteMaterial* material, int width, int height);

    private:
        /* 0x00 */ Toshi::TPCString m_name;
        friend class PGUITRTextureFactory;      // ReplaceTexture sets the texture and its size

        /* 0x04 */ PGUITRTextureFactory* m_pFactory;
        /* 0x08 */ Toshi::TSpriteMaterial* m_pMaterial;
        /* 0x0C */ Toshi::TTextureResource* m_pTexture;
        /* 0x10 */ int m_iWidth;
        /* 0x14 */ int m_iHeight;
        /* 0x18 */ unsigned int m_uiFlags;
        /* 0x1C */ bool m_unk1C;
    };

    // A group of textures that are validated and invalidated together
    class TextureSet : public Toshi::TNodeList< Toshi::TNodeWrapper<Texture> >
    {
    public:
        TextureSet(PGUITRTextureFactory* factory);
        ~TextureSet();
        void Add(const char* name);
        void Validate();
        void Invalidate();

    private:
        /* 0x10 */ PGUITRTextureFactory* m_pFactory;
    };

    PGUIRENDERER_API PGUITRTextureFactory();
    virtual ~PGUITRTextureFactory();
    // vtable slots 3-13 in this order (PGUITRTextureFactory's vtable)
    virtual short GetTextureID(const Toshi::TPCString& name);
    virtual short FindTextureID(const Toshi::TPCString& name);
    virtual const Toshi::TPCString& GetTextureName(short id) const;
    virtual short GetTextureWidth(short id) const;
    virtual short GetTextureHeight(short id) const;
    virtual bool GetTextureFlag(short id, TextureFlag flag) const;
    virtual void SetTextureFlag(short id, TextureFlag flag, bool enable);
    virtual short GetFirstTextureID() const;
    virtual short GetNextTextureID(short id) const;
    virtual short ReserveTextureID(const Toshi::TPCString& name);
    virtual bool IsTextureIDValid(short id) const;
    PGUIRENDERER_API virtual Toshi::TTextureResource* LoadTTexture(const Toshi::TPCString& name, int& width, int& height);
    Toshi::TSpriteShader* GetShader();
    void Create(PGUITRDisplayContext* context);
    short GetTextureID(Toshi::TTextureResource* texture);
    Texture* GetTexture(short id);
    Texture* GetTexture(const Toshi::TPCString& name);
    void SetTextureRoot(const Toshi::TCString& root);
    void ResolveMaterials();
    void DestroyTexture(short id);
    void ReplaceTexture(short id, Toshi::TTextureResource* texture);

protected:
    short AllocateTextureID();
    bool TestRGBA16(unsigned char* data, int width, int height, int rowSize, int pixelSize);
    unsigned char InsertColour(unsigned int* palette, unsigned char& count, unsigned int colour);

protected:
    /* 0x04 */ Toshi::TArray<Texture*> m_oTextures;
    /* 0x14 */ Toshi::TCString m_oTextureRoot;     // name: from SetTextureRoot
    /* 0x1C */ PGUITRDisplayContext* m_pDisplayContext;
};

class PGUITRDisplayContext : public Toshi::TGUIDisplayContext
{
    TOSHI_DECLARE_CLASS(PGUITRDisplayContext)
public:
    PGUITRDisplayContext();
    virtual ~PGUITRDisplayContext();
    void Create(Toshi::TManagedPtr<Toshi::TRenderInterface> renderer);
    void Create(Toshi::TManagedPtr<Toshi::TRenderInterface> renderer, PGUITRTextureFactory* textureFactory,
                PGUITRFontFactory* fontFactory);
    // Overrides of TGUIDisplayContext's slots 5-26.
    virtual void PushRotation(float angle, int centreX, int centreY);
    virtual void PushScale(float scaleX, float scaleY);
    virtual void PopTransform();
    virtual void PushModulateColour(const Toshi::TGUIColour& colour);
    virtual void PopModulateColour();
    virtual void PushAdditiveColour(const Toshi::TGUIColour& colour);
    virtual void PopAdditiveColour();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void BeginPostpone();
    virtual void EndPostpone();
    virtual void DrawPostpone();
    virtual void DrawLine(int x1, int y1, int x2, int y2, const Toshi::TGUIColour& colour);
    virtual void DrawTexturePie(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour,
                                int x, int y, float startAngle, float endAngle);
    virtual void DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                           const Toshi::TWString& text, bool wrap);
    virtual void DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                           const Toshi::TLString& text);
    virtual void DrawLabel(const Toshi::TGUIRectangle* rect, const Toshi::TGUIFont* font, const Toshi::TGUIColour& colour,
                           const Toshi::TLString& text, const Toshi::TGUIRectangle* clip);
    // Its own slots 27-29.
    virtual float GetBackDepth();
    virtual float GetFrontDepth();
    virtual float GetDepthIncrement();
    __declspec(dllexport) Toshi::TSpriteShader* GetShader() const { return m_pShader; }
    PGUITRFontFactory* GetFontFactory();
    PGUITRTextureFactory* GetTextureFactory();
#ifdef PGUIRENDERER_IMPORTED
    // inline here: SimJP reads the members and does not import the functions
    float GetScaleY() const { return m_fScaleY; }
    float GetScaleX() const { return m_fScaleX; }
#else
    float GetScaleY() const;
    float GetScaleX() const;
#endif
    // In-class inline: SetViewport and SetScreen have them inlined
    __declspec(dllexport) void SetScaleY(float scale) { m_fScaleY = scale; }
    __declspec(dllexport) void SetScaleX(float scale) { m_fScaleX = scale; }
    Toshi::TRenderInterface* GetRenderInterface() const;

    enum StripDirection
    {
    };
    void InsertRectIntoMesh(PGUITRTextureFactory::Texture* texture, const Toshi::TGUIColour& colour, float x1, float y1, float x2, float y2,
                            float depth, float u1, float v1, float u2, float v2, StripDirection direction);
    void FollowRectIntoMesh(PGUITRTextureFactory::Texture* texture, const Toshi::TGUIColour& colour, float x1, float y1, float x2, float y2,
                            float depth, float u1, float v1, float u2, float v2, StripDirection direction);

protected:
    void MirrorUV(float& u1, float& v1, float& u2, float& v2, bool mirrorU, bool mirrorV);

protected:
    virtual void Imp_DrawTextureSection(const Toshi::TGUITextureSection* section, const Toshi::TGUIColour& colour,
                                        int x, int y, int width, int height,
                                        Toshi::TGUIAlignment horizontal, Toshi::TGUIAlignment vertical);
    virtual void Imp_DrawFilledRectangle(int left, int top, int right, int bottom, const Toshi::TGUIColour& colour);
    virtual void Imp_DrawOutlineRectangle(int left, int top, int right, int bottom, const Toshi::TGUIColour& colour);

private:
    void Create();

    /* 0x210 */ Toshi::TManagedPtr<Toshi::TRenderInterface> m_pRenderInterface;
    /* 0x214 */ PGUITRTextureFactory* m_pTextureFactory;
    /* 0x218 */ PGUITRFontFactory* m_pFontFactory;
    /* 0x21C */ Toshi::TSpriteShader* m_pShader;
    /* 0x220 */ Toshi::TResource* m_pRootResource;     // name: string "GUIRoot"
    /* 0x224 */ float m_fScaleX;
    /* 0x228 */ float m_fScaleY;
    /* 0x22C */ int m_iTransformDepth;                       // name: guess (PopTransform's stack index)
    /* 0x230 */ Toshi::TMatrix44 m_aTransforms[32];
    /* 0xA30 */ int m_iModulateColourDepth;                  // name: guess (Push/PopModulateColour)
    /* 0xA34 */ Toshi::TGUIColour m_aModulateColours[16];
    /* 0xA74 */ int m_iAdditiveColourDepth;                  // name: guess (Push/PopAdditiveColour)
    /* 0xA78 */ Toshi::TGUIColour m_aAdditiveColours[16];
    /* 0xAB8 */ int m_unkAB8;

    static float ms_fDepthIncrement;
    static float ms_fFrontDepth;
    static float ms_fBackDepth;
};

class PGUITRRenderObject;

// Listens to the viewport's events for a render object (the same shape as TCameraViewportHandler).
class PGUITRViewportHandler
{
    friend class PGUITRRenderObject;    // SetViewport connects the handlers

public:
    PGUITRViewportHandler(PGUITRRenderObject& renderObject);
    ~PGUITRViewportHandler()
    {
    }

    static bool __stdcall OnBeginRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                             Toshi::TViewport::BeginRenderEvent* event);
    static bool __stdcall OnRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                        Toshi::TViewport::RenderEvent* event);
    static bool __stdcall OnEndRenderEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                           Toshi::TViewport::EndRenderEvent* event);
    static bool __stdcall OnUpdateEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                        Toshi::TViewport::UpdateEvent* event);
    Toshi::TViewport* GetViewport();
    PGUITRRenderObject& GetRenderObject();
    Toshi::TRenderInterface* GetRenderer();

private:
    void ConnectEventHandlers();
    void DisconnectEventHandlers();

    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ PGUITRRenderObject* m_pRenderObject;
    /* 0x08 */ Toshi::TListener<PGUITRViewportHandler, Toshi::TViewport, Toshi::TViewport::UpdateEvent> m_oUpdateListener;
    /* 0x1C */ Toshi::TListener<PGUITRViewportHandler, Toshi::TViewport, Toshi::TViewport::BeginRenderEvent> m_oBeginRenderListener;
    /* 0x30 */ Toshi::TListener<PGUITRViewportHandler, Toshi::TViewport, Toshi::TViewport::RenderEvent> m_oRenderListener;
    /* 0x44 */ Toshi::TListener<PGUITRViewportHandler, Toshi::TViewport, Toshi::TViewport::EndRenderEvent> m_oEndRenderListener;
};

class PGUITRRenderObject : public Toshi::TResource
{
    TOSHI_DECLARE_CLASS(PGUITRRenderObject)
public:
    PGUITRRenderObject();
    virtual ~PGUITRRenderObject();
    Toshi::TGUIScreen* GetScreen();
    Toshi::TViewport* GetViewport() const;
    Toshi::TGUIScreen* SetScreen(Toshi::TGUIScreen* screen);
    Toshi::TViewport* SetViewport(Toshi::TViewport* viewport);
    virtual void OnDestroy();
    virtual bool Create(int renderOrder);
    __declspec(dllexport) int GetRenderOrder() const { return m_iRenderOrder; }    // inline: OnRenderEvent has it inlined

private:
    /* 0x30 */ PGUITRViewportHandler m_oViewportHandler;
    /* 0x88 */ Toshi::TViewport* m_pViewport;
    /* 0x8C */ Toshi::TGUIScreen* m_pScreen;
    /* 0x90 */ int m_iRenderOrder;
};

#endif
