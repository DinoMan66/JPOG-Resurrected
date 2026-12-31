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
class TGUITextureSection;
class TResource;
}

class AAnimatableObject;
class ACamera;

using Toshi::TClass;
using Toshi::TObject;

class AParticles;
class ASimJPHeightFieldGeneration;
class ASimJPTerrain;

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
    /* 0x34 */ ASimJPHeightFieldGeneration** m_ppGenerations;              // names: caller (GenerateTerrain)
    /* 0x38 */ ATreeManager::ATreeRegionsPreview** m_ppTreeRegions;     // name: caller (GenerateTrees)
    /* 0x3C */ bool m_bRotateIsland;
    /* 0x3D */ bool m_bShowTrees;
    /* 0x3E */ bool m_bRenderSky;
    /* 0x3F */ unsigned char m_unk3F;
    /* 0x40 */ Toshi::TResource* m_pUnk40;               // the destructor destroys these resources
    /* 0x44 */ Toshi::TResource* m_pUnk44;
    /* 0x48 */ ACamera* m_pCamera;
    /* 0x4C */ int m_unk4C;
    /* 0x50 */ Toshi::TListener<ASimJPTerrainPreview, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;      // name: guess (OnGUIPaint)
    /* 0x64 */ Toshi::TGUITextureSection* m_unk64;     // the left half of the sky (RenderSky)
    /* 0x68 */ short m_sUnk68;                                // the textures of the two sections
    /* 0x6C */ Toshi::TGUITextureSection* m_unk6C;     // the right half of the sky (RenderSky)
    /* 0x70 */ short m_sUnk70;
    /* 0x72 */ unsigned char m_unk72[0xE];
    /* 0x80 */ Toshi::TVector3 m_oUnk80;
    /* 0x8C */ unsigned char m_unk8C[0x54];
    /* 0xE0 */ unsigned int m_uiNumTerrains;                  // name: guess (the length of m_ppGenerations and m_ppTreeRegions)
    /* 0xE4 */ int m_unkE4;
    /* 0xE8 */ int m_iTreeRegions;
    /* 0xEC */ unsigned char m_unkEC[0x10];
    /* 0xFC */ ASimJPTerrain* m_pTerrain;                    // name: caller (GenerateTerrain)
    /* 0x100 */ Toshi::TNodeList<TreeNode> m_oTrees;             // names: function (ResetTrees)
    /* 0x110 */ Toshi::TNodeList<TreeNode> m_oFreeTrees;
    /* 0x120 */ unsigned int m_uiTreeModel;                  // name: guess (MAXUINT when no model is loaded)
    /* 0x124 */ Toshi::TResource* m_pUnk124;
    /* 0x128 */ int m_unk128;
    /* 0x12C */ AParticles* m_pBirds;                           // name: guess (AddBirds)
    /* 0x130 */ AParticles* m_pUnk130;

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
