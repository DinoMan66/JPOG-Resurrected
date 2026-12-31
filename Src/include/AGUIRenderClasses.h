// Pictures, models, sounds and textures for the user interface (SimJP.exe).
#ifndef AGUIRENDERCLASSES_H
#define AGUIRENDERCLASSES_H
// SimJP.exe imports the constructors of the PGUIRenderer classes
#ifndef PGUIRENDERER_API
#define PGUIRENDERER_API __declspec(dllimport)
#endif
#include "TGUISoundFactory.h"
#include "PPropertyName.h"
#include "TMap.h"
#include "AGUIRenderObject.h"
#include "PGUIRenderer.h"
#include "TCString.h"
#include "TGUIAudioContext.h"
#include "TGUIWidget.h"
#include "TObject.h"
#include "TManagedPtr.h"
#include "TVector.h"

class AUnitFactoryUnitType;
class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AGUIPicture : public Toshi::TObject, public Toshi::TRefCountBase
{
    TOSHI_DECLARE_CLASS(AGUIPicture)

public:
    // One texture of a picture that was cut into pieces
    struct SplitTexture                                         // name: guess, from split_texture_count
    {
        SplitTexture() : m_pMaterial(0), m_pTexture(0) {}
        ~SplitTexture();

        /* 0x0 */ Toshi::TMaterial* m_pMaterial;
        /* 0x4 */ Toshi::TResource* m_pTexture;
    };

    // One piece of the picture on the screen
    struct SplitTile                                            // name: guess, from split_tile_count
    {
        SplitTile();
        ~SplitTile();

        // names: caller (Render)
        /* 0x00 */ float m_fLeft;
        /* 0x04 */ float m_fTop;
        /* 0x08 */ float m_fRight;
        /* 0x0C */ float m_fBottom;
        /* 0x10 */ float m_fLeftU;
        /* 0x14 */ float m_fTopV;
        /* 0x18 */ float m_fRightU;
        /* 0x1C */ float m_fBottomV;
        /* 0x20 */ SplitTexture* m_pTexture;
    };

    AGUIPicture();
    virtual ~AGUIPicture();

public:
    // virtual functions in the original vtable order
    virtual void Create(const char* fileName, Toshi::TSpriteShader* shader);
    virtual void Render();
    virtual void Flush();
    virtual void Cache();
    virtual void Delete();
    Toshi::TCString& GetFileName();

protected:
    // Where each piece of a picture of 512 x 448 lies             names: caller (AGUIMatLibPicture::Cache)
    struct SplitRule
    {
        /* 0x00 */ float m_fLeft;
        /* 0x04 */ float m_fRight;
        /* 0x08 */ float m_fTop;
        /* 0x0C */ float m_fBottom;
        /* 0x10 */ float m_fLeftU;
        /* 0x14 */ float m_fRightU;
        /* 0x18 */ float m_fTopV;
        /* 0x1C */ float m_fBottomV;
        /* 0x20 */ int m_iTexture;
        /* 0x24 */ int m_unk24;
        /* 0x28 */ int m_unk28;
    };

    static const SplitRule split_rules[];
    static const int split_tile_count;
    static const int split_texture_count;

    /* 0x08 */ unsigned short m_usNumTiles;
    /* 0x0A */ unsigned short m_usNumTextures;
    /* 0x0C */ SplitTile* m_pTiles;
    /* 0x10 */ SplitTexture* m_pTextures;
    /* 0x14 */ Toshi::TCString m_oFileName;
    /* 0x1C */ Toshi::TSpriteShader* m_pShader;
};

class AGUIMatLibPicture : public AGUIPicture
{
    TOSHI_DECLARE_CLASS(AGUIMatLibPicture)

public:
    virtual ~AGUIMatLibPicture();

public:
    AGUIMatLibPicture();

private:
    /* 0x20 */ int m_unk20;
    /* 0x24 */ Toshi::TCString m_oName;

protected:
    void LoadMaterialLibrary();

    // virtual functions in the original vtable order
public:
    virtual void Create(Toshi::TSpriteShader* shader);
    virtual void Flush();
    virtual void Cache();

protected:
    void UnloadMaterialLibrary();

public:
    void SetFile(const char*);
};

class __declspec(dllexport) AGUIRenderModel : public AGUIRenderObject
{
    TOSHI_DECLARE_CLASS(AGUIRenderModel)

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo()
    {
        return ms_widget_info;
    }

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    AGUIRenderModel(bool lit = true, bool rotating = true);
    virtual ~AGUIRenderModel();
    virtual bool OnUpdate(float deltaTime);
    virtual AGUIRenderModel* Clone() const;
    AAnimatableObject* SetModel(const char* name, const char* animation);
    void SetViewPosition(const Toshi::TVector3& position);
    void SetModelAngle(float angle);
    void SetViewAngle(float angle);
    void SetViewRadius(float radius);
    void Load(AUnitFactoryUnitType* unitType);
    void AddTreesToPreview(AAnimatableObject* object);

protected:
    AGUIRenderModel(const AGUIRenderModel& other);
    void UpdateCamera(float deltaTime);
    void UpdateCameraSettings();

private:
    /* 0xCC */ Toshi::TQuaternion m_oModelFacing;           // name: caller (SetModelAngle)
    /* 0xDC */ float m_fViewAngle;
    /* 0xE0 */ float m_fViewRadius;
    /* 0xE4 */ bool m_unkE4;
    /* 0xE5 */ bool m_unkE5;
    /* 0xE8 */ Toshi::TVector3 m_oModelOffset;
    /* 0xF4 */ Toshi::TVector3 m_oViewPosition;             // name: caller (SetViewPosition)
    /* 0x100 */ AAnimatableObject* m_unk100;

public:
    void SetModelOffset(const Toshi::TVector3& offset);
};

class AGUITempAudioContext : public Toshi::TGUIAudioContext
{
    TOSHI_DECLARE_CLASS(AGUITempAudioContext)

public:
    AGUITempAudioContext();
    virtual ~AGUITempAudioContext();
    virtual void PlaySound(short sound);
};

class AGUITempSoundFactory : public Toshi::TGUISoundFactory
{
    TOSHI_DECLARE_CLASS(AGUITempSoundFactory)

public:
    AGUITempSoundFactory();
    virtual ~AGUITempSoundFactory();

private:
    /* 0x04 */ Toshi::TMap<PPropertyName, int, Toshi::TComparator<PPropertyName> > m_oSounds;      // name: caller (GetSoundID)

    // virtual functions in the original vtable order
public:
    virtual short GetSoundID(const PPropertyName&);
    virtual short FindSoundID(const PPropertyName&);
    virtual PPropertyName GetSoundName(short) const;
};

class AGUITextureFactory : public PGUITRTextureFactory
{
    TOSHI_DECLARE_CLASS(AGUITextureFactory)

public:
    virtual ~AGUITextureFactory();
    virtual Toshi::TTextureResource* LoadTTexture(const Toshi::TPCString& name, int& width, int& height);

public:
    AGUITextureFactory();
};

#endif
