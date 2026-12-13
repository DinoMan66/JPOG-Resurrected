// PGUIRenderer.dll: the GUI's display context, render object and font/texture factories.
// Member names follow the exported accessor that reads or writes them.
#ifndef PGUIRENDERER_H
#define PGUIRENDERER_H
#include "TResource.h"

namespace Toshi {

class TViewport;
class TGUIScreen;
class TRenderInterface;
class TSpriteShader;
class TSpriteMaterial;
class TTextureResource;
class TUpdateEvent;

class TPCString
{
private:
    char* m_pString;
};

class TGUIDisplayContext : public TObject
{
};

class TGUIFontFactory : public TObject
{
};

class TGUITextureFactory : public TObject
{
public:
    enum TextureFlag { };
};

} // namespace Toshi

using Toshi::TClass;
using Toshi::TObject;

class PGUITRFontFactory;
class PGUITRTextureFactory;

class PGUITRDisplayContext : public Toshi::TGUIDisplayContext
{
    TOSHI_DECLARE_CLASS(PGUITRDisplayContext)
public:
    PGUITRDisplayContext();
    virtual float GetDepthIncrement();
    virtual float GetFrontDepth();
    virtual float GetBackDepth();
    virtual void DrawPostpone();
    virtual void EndPostpone();
    virtual void BeginPostpone();
    __declspec(dllexport) Toshi::TSpriteShader* GetShader() const { return m_pShader; }
    PGUITRFontFactory* GetFontFactory();
    PGUITRTextureFactory* GetTextureFactory();
    float GetScaleY() const;
    float GetScaleX() const;
    void SetScaleY(float scale);
    void SetScaleX(float scale);
    Toshi::TRenderInterface* GetRenderInterface() const;

protected:
    void MirrorUV(float& u1, float& v1, float& u2, float& v2, bool mirrorU, bool mirrorV);

private:
    /* 0x004 */ unsigned char m_unk004[0x20C];
    /* 0x210 */ Toshi::TRenderInterface* m_pRenderInterface;
    /* 0x214 */ PGUITRTextureFactory* m_pTextureFactory;
    /* 0x218 */ PGUITRFontFactory* m_pFontFactory;
    /* 0x21C */ Toshi::TSpriteShader* m_pShader;
    /* 0x220 */ unsigned char m_unk220[4];
    /* 0x224 */ float m_fScaleX;
    /* 0x228 */ float m_fScaleY;
    /* 0x22C */ unsigned char m_unk22C[0x890];

    static float ms_fDepthIncrement;
    static float ms_fFrontDepth;
    static float ms_fBackDepth;
};

class PGUITRFontFactory : public Toshi::TGUIFontFactory
{
    TOSHI_DECLARE_CLASS(PGUITRFontFactory)
public:
    class Font
    {
    public:
        __declspec(dllexport) const Toshi::TPCString& GetName() const { return m_name; }

    private:
        /* 0x00 */ Toshi::TPCString m_name;
    };

    PGUITRFontFactory();
    int GetFontCount() const;
    Font* GetFont(int id) const;
    virtual bool IsFontIDValid(int id) const;
    virtual const Toshi::TPCString& GetFontName(int id) const;
    void Create(PGUITRDisplayContext* context);

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ int m_iFontCount;
    /* 0x0C */ unsigned char m_unk0C[4];
    /* 0x10 */ Font** m_ppFonts;
    /* 0x14 */ PGUITRDisplayContext* m_pDisplayContext;
};

class PGUITRTextureFactory : public Toshi::TGUITextureFactory
{
    TOSHI_DECLARE_CLASS(PGUITRTextureFactory)
public:
    class Texture
    {
    public:
        bool IsValidated();
        Toshi::TSpriteMaterial* GetMaterial() const;
        __declspec(dllexport) int GetHeight() { return m_iHeight; }
        __declspec(dllexport) int GetWidth() { return m_iWidth; }
        void SetFlag(TextureFlag flag, bool enable);
        bool GetFlag(TextureFlag flag) const;
        __declspec(dllexport) const Toshi::TPCString& GetName() const { return m_name; }

    private:
        /* 0x00 */ Toshi::TPCString m_name;
        /* 0x04 */ unsigned char m_unk04[4];
        /* 0x08 */ Toshi::TSpriteMaterial* m_pMaterial;
        /* 0x0C */ unsigned char m_unk0C[4];
        /* 0x10 */ int m_iWidth;
        /* 0x14 */ int m_iHeight;
        /* 0x18 */ unsigned int m_uiFlags;
    };

    PGUITRTextureFactory();
    virtual bool IsTextureIDValid(short id) const;
    Toshi::TSpriteShader* GetShader();
    Texture* GetTexture(short id);
    virtual short GetNextTextureID(short id) const;
    virtual short GetFirstTextureID() const;
    virtual void SetTextureFlag(short id, TextureFlag flag, bool enable);
    virtual bool GetTextureFlag(short id, TextureFlag flag) const;
    virtual short GetTextureHeight(short id) const;
    virtual short GetTextureWidth(short id) const;

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ int m_iTextureCount;
    /* 0x0C */ unsigned char m_unk0C[4];
    /* 0x10 */ Texture** m_ppTextures;
    /* 0x14 */ unsigned char m_unk14[8];
    /* 0x1C */ PGUITRDisplayContext* m_pDisplayContext;
};

class PGUITRRenderObject : public Toshi::TResource
{
    TOSHI_DECLARE_CLASS(PGUITRRenderObject)
public:
    PGUITRRenderObject();
    Toshi::TGUIScreen* GetScreen();
    Toshi::TViewport* GetViewport() const;
    virtual void OnDestroy();
    virtual bool Create(int renderOrder);
    int GetRenderOrder() const;

private:
    /* 0x30 */ unsigned char m_unk30[0x58];
    /* 0x88 */ Toshi::TViewport* m_pViewport;
    /* 0x8C */ Toshi::TGUIScreen* m_pScreen;
    /* 0x90 */ int m_iRenderOrder;
};

class PGUITRViewportHandler
{
public:
    static bool __stdcall OnUpdateEvent(PGUITRViewportHandler* handler, Toshi::TViewport* viewport,
                                        Toshi::TUpdateEvent* event);
    PGUITRRenderObject& GetRenderObject();

private:
    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ PGUITRRenderObject* m_pRenderObject;
};

#endif
