// ASimJPTerrainPreview (SimJP.exe): the preview of an island shown when a park is set up.
#ifndef ASIMJPTERRAINPREVIEW_H
#define ASIMJPTERRAINPREVIEW_H
#include "TObject.h"
#include "TNodeList.h"
#include "ATreeManager.h"

#include "TGUIScreenPaintEvent.h"

namespace Toshi
{
class TGUIScreen;
}

class AAnimatableObject;
class ACamera;

using Toshi::TClass;
using Toshi::TObject;

// Not a TObject: its vtable holds only the destructor.
class ASimJPTerrainPreview
{
public:
    ASimJPTerrainPreview();
    virtual ~ASimJPTerrainPreview();

public:
    ACamera* GetCamera();
    void RenderSky(bool render);
    bool Update(float deltaTime);
    void SetIslandShape(float shape);
    void SetMountains(unsigned int mountains);

private:
    void CreateClouds();
    void ResetTrees();

private:
    // One tree of the preview. name: function (ResetTrees)
    struct TreeNode : public Toshi::TNodeList<TreeNode>::TNode
    {
        /* 0x0C */ AAnimatableObject* m_pObject;
    };

    friend class AFrontEndNewGameState;
    /* 0x04 */ int m_iWidth;                 // names: caller (GenerateTrees)
    /* 0x08 */ int m_iHeight;
    /* 0x0C */ unsigned int m_uiSeed;
    /* 0x10 */ float m_fIslandShape;
    /* 0x14 */ unsigned char m_ucMountains;
    /* 0x15 */ unsigned char m_ucRiverCount;
    /* 0x16 */ unsigned char m_ucRiverSize;
    /* 0x17 */ unsigned char m_unk17;
    /* 0x18 */ int m_unk18;
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ float m_unk20;
    /* 0x24 */ float m_unk24;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ float m_unk2C;
    /* 0x30 */ float m_unk30;
    /* 0x34 */ int m_unk34;
    /* 0x38 */ ATreeManager::ATreeRegionsPreview** m_ppTreeRegions;     // name: caller (GenerateTrees)
    /* 0x3C */ bool m_bRotateIsland;
    /* 0x3D */ bool m_bShowTrees;
    /* 0x3E */ bool m_bRenderSky;
    /* 0x3F */ unsigned char m_unk3F[0x9];
    /* 0x48 */ ACamera* m_pCamera;
    /* 0x4C */ unsigned char m_unk4C[0x9C];
    /* 0xE8 */ int m_iTreeRegions;
    /* 0xEC */ unsigned char m_unkEC[0x14];
    /* 0x100 */ Toshi::TNodeList<TreeNode> m_oTrees;             // names: function (ResetTrees)
    /* 0x110 */ Toshi::TNodeList<TreeNode> m_oFreeTrees;

public:
    void SetRivers(unsigned int count, unsigned int size);
    void SetTrees(int a, int b, float c, float d, float e, float f, float g);

public:
    void ShowTrees(bool);

public:
    void GenTextureFromTerrain(bool);

public:
    void GenerateTrees();

public:
    void GenerateTerrain();

public:
    void Render();

public:
    void RotateIsland(bool rotate);
    void SetSeed(unsigned int seed);

public:
    static bool __stdcall OnGUIPaint(ASimJPTerrainPreview* preview, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);

private:
    void RenderSky(Toshi::TGUIScreen* screen);

private:
    void SetDefaultGenerationValuesFromCurrent();

private:
    void AddBirds();
};

#endif
