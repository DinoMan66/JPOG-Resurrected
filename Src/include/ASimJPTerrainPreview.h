// ASimJPTerrainPreview (SimJP.exe): the preview of an island shown when a park is set up.
#ifndef ASIMJPTERRAINPREVIEW_H
#define ASIMJPTERRAINPREVIEW_H
#include "TObject.h"

class ACamera;

using Toshi::TClass;
using Toshi::TObject;

class ASimJPTerrainPreview : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASimJPTerrainPreview)

public:
    ACamera* GetCamera();
    void RenderSky(bool render);
    void SetIslandShape(float shape);
    void SetMountains(unsigned int mountains);

private:
    void CreateClouds();
    void ResetTrees();

private:
    friend class AFrontEndNewGameState;
    /* 0x04 */ unsigned char m_unk04[0x8];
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
    /* 0x34 */ unsigned char m_unk34[0x8];
    /* 0x3C */ bool m_bRotateIsland;
    /* 0x3D */ bool m_bShowTrees;
    /* 0x3E */ bool m_bRenderSky;
    /* 0x3F */ unsigned char m_unk3F[0x9];
    /* 0x48 */ ACamera* m_pCamera;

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
};

#endif
