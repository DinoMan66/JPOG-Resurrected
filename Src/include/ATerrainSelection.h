// ATerrainSelection (SimJP.exe): the area of terrain the player is pointing at.
#ifndef ATERRAINSELECTION_H
#define ATERRAINSELECTION_H
#include "ASimJPHeightField.h"
#include "TObject.h"
#include "TTask.h"
#include "TVector.h"

namespace Toshi
{
class TMaterial;
class TTerrainDecal;
class TVector2;
}

using Toshi::TClass;
using Toshi::TObject;

class ATerrainSelection : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ATerrainSelection)

public:
    ATerrainSelection();

public:
    static const Toshi::TVector3 sm_vValidCol;
    static const Toshi::TVector3 sm_vInvalidCol;

    enum eTerrainSelectTypeEnum
    {
        TERRAIN_SELECT_SQUARE,
        TERRAIN_SELECT_CIRCLE
    };

    const Toshi::TVector2& GetCenter();
    bool IsSquareSelection();
    bool IsCircleSelection();
    void SetSelectionType(eTerrainSelectTypeEnum type);
    void SetSelectionType(eTerrainSelectTypeEnum type, const Toshi::TVector2& center, unsigned int width, unsigned int height);
    void SetSquareSelection(const Toshi::TVector2& center, unsigned int width, unsigned int height);
    void ClearTerraformObstructions();
    unsigned int GetHeight();
    float GetSelectedHeight();
    unsigned int GetWidth();
    void ClearFlags(unsigned char flags);
    void SetFlags(unsigned char flags);
    void SetHeight(unsigned int height);
    void SetWidth(unsigned int width);
    void SetPathSelection(const Toshi::TVector2& start, Toshi::TVector2& end);

protected:
    void BuildCursor();

public:
    virtual void OnActivate();

public:

private:
    /* 0x24 */ Toshi::TVector2 m_oCenter;
    /* 0x2C */ Toshi::TVector3 m_oColour;    // name: caller (SetColour)
    /* 0x38 */ unsigned int m_uiWidth;
    /* 0x3C */ unsigned int m_uiHeight;
    /* 0x40 */ float m_fUnk40;                 // reset to 1 on activation; placeholder name
    /* 0x44 */ unsigned char m_ucFlags;
    /* 0x45 */ unsigned char m_unk45[3];
    /* 0x48 */ eTerrainSelectTypeEnum m_eSelectionType;
    /* 0x4C */ Toshi::TTerrainDecal* m_pDecal;
    /* 0x50 */ Toshi::TMaterial* m_pMaterial;       // name: caller (CreateTexture)
    /* 0x54 */ unsigned char m_unk54[0x20];
    /* 0x74 */ float m_afMeshBounds[8];             // name: caller (RenderTerrainMesh)
    /* 0x94 */ bool m_bRenderMesh;
    /* 0x98 */ int m_eMeshTerrainType;
    /* 0x9C */ unsigned char m_unk9C[0x10];
    /* 0xAC */ unsigned int m_uiNumTerraformObstructions;

public:
    void SetCenter(Toshi::TVector2 const&);

public:
    void SetSquareSelection(unsigned int, unsigned int);

public:
    bool Raise(float);

public:
    bool Lower(float);

private:
    /* 0xB0 */ unsigned int m_auiObstructionX[10];
    /* 0xD8 */ unsigned int m_auiObstructionZ[10];
protected:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnDeactivate();

public:
    virtual void Render();

public:
    bool Level(float, bool);
    bool Level(bool);

private:
    void RenderMesh();
    void RenderUIMeshes();

public:
    void RenderTerrainMesh(float, float, float, float, float, float, float, float, ASimJPHeightField::TERRAIN_TYPE);
    void AddTerraformObstruction(unsigned int, unsigned int);
    void SetColour(Toshi::TVector3 const &);
    void SetCircleSelection(Toshi::TVector2 const &, unsigned int, unsigned int);

protected:
    void RefreshTrees(unsigned int, unsigned int, unsigned int, unsigned int);
};

#endif
