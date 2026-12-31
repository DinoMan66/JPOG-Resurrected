// Toshi terrain engine, TTerrainInterface.dll (Z:\Toshi\Source\TTerrain\THeightField.cpp,
// TTerrainDecal.cpp, TTerrainInterface.cpp): the height field, the terrain sections, decals and
// the terrain interface itself. Class, function and parameter types are the DLL's exported names;
// member layouts come from the exported accessors and constructors.
// Accessors written in the class bodies are the ones the DLL exports as separate functions
// (the exported class emits them); everything else is defined in the .cpp files.
#ifndef TTERRAININTERFACE_H
#define TTERRAININTERFACE_H
#include "TTerrainAPI.h"
#include "TObject.h"
#include "TVector.h"
#include "TDList.h"
#include "TManagedPtr.h"
#include "TQList.h"
#include "TNodeList.h"
#include "TRenderInterface.h"

namespace Toshi {

class TFile;
class TMaterial;
class TLightingNode;
class TRenderInterface;
class TSysMesh;
class TTerrainShader;
class TGrassMesh;
class TGrassShader;
class TWaterShader;
class TTerrainGrassMesh;
class TTerrainMesh;
class TResource;
class TTerrainMeshEx;
class TTerrainInterface;
class TTerrainDecal;
class TTerrainDecalSection;
class TTerrainSection;

// one height sample: a signed offset of s_fSectionHRangeOn128 units from its section's base height
class TTERRAIN_API THeightFieldElement
{
public:
    signed char GetRawOffset() const { return m_iRawOffset; }
    const signed char& operator=(const signed char& rawOffset)
    {
        m_iRawOffset = rawOffset;
        return m_iRawOffset;
    }
    THeightFieldElement& operator=(const THeightFieldElement& other)
    {
        m_iRawOffset = other.m_iRawOffset;
        return *this;
    }
    float GetHeight(float baseHeight);
    bool SetHeight(float height, float baseHeight);

private:
    /* 0x00 */ signed char m_iRawOffset;
};

// a locked part of the height field (THeightField::LockBuffer); the list node and the section are known
class THeightFieldBuffer : public TNodeList<THeightFieldBuffer>::TNode
{
public:
    /* 0x0C */ unsigned int m_uiSectionX;       // names: caller (TTerrainInterface::UnlockBuffer)
    /* 0x10 */ unsigned int m_uiSectionZ;
    /* 0x14 */ float m_afHeights[16 * 16];     // name: caller (THeightField::UnlockBuffer)

    // declared so that delete goes through the deleting destructor, as in ~THeightField
    ~THeightFieldBuffer() {}
};

// The tree that the sections are culled with. Neither the class nor its functions have a known name.
class TTerrainSectionTree
{
public:
    TTerrainSectionTree(TTerrainInterface* pTerrain);
    ~TTerrainSectionTree()
    {
        delete[] m_pNodes;
    }
    void f10007db0(TPlane* planes, unsigned int numPlanes, TTerrainSection** sections, unsigned int maxSections, TPlane* clipPlane, int clipMask);
    void f10007e20(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);

private:
    /* 0x00 */ unsigned int m_unk00;
    /* 0x04 */ unsigned int m_unk04;
    /* 0x08 */ unsigned char* m_pNodes;                 // name: guess (freed with the tree)
};

// one 16x16 block of the height field (GetSection: x >> 4, z >> 4); 4 bytes
class THeightFieldSection
{
public:
    /* 0x00 */ float m_fBaseHeight;     // added to every element's raw offset (THeightField::GetHeight)
};

class TTERRAIN_API THeightField : public TObject
{
    TOSHI_DECLARE_CLASS(THeightField)

public:
    static const float s_fSectionHRangeOn128;      // height of one raw offset step

    THeightField();
    virtual ~THeightField();

    bool Create(unsigned int sectionsX, unsigned int sectionsZ);

    signed char GetRawOffset(unsigned int x, unsigned int z) const;
    signed char GetRawOffset(float x, float z) const;
    float GetHeight(unsigned int x, unsigned int z) const;
    float GetHeight(float x, float z) const;
    void GetRegionHeights(unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ,
                          float* heights, unsigned int rowSkip) const;
    THeightFieldBuffer* LockBuffer(unsigned int x, unsigned int z);
    THeightFieldSection* GetSection(unsigned int x, unsigned int z) const;
    void GetSectionDataRaw(unsigned int x, unsigned int z, float& baseHeight, signed char* rawOffsets) const;
    bool Serialise(TFile* file) const;
    bool Deserialise(TFile* file);
    const THeightFieldElement* GetHeightElems(int x, int z) const;
    void Destroy();

    unsigned int GetFieldSectionsZ() const { return m_uiFieldSectionsZ; }
    void UnlockBuffer(THeightFieldBuffer* pBuffer);
    unsigned int GetFieldSectionsX() const { return m_uiFieldSectionsX; }
    unsigned int GetFieldSizeZ() const { return m_uiFieldSizeZ; }
    unsigned int GetFieldSizeX() const { return m_uiFieldSizeX; }

private:
    /* 0x04 */ THeightFieldElement* m_pElems;           // m_uiFieldSizeX * m_uiFieldSizeZ
    /* 0x08 */ THeightFieldSection* m_pSections;        // m_uiFieldSectionsX * m_uiFieldSectionsZ
    /* 0x0C */ TNodeList<THeightFieldBuffer> m_unk0C;   // buffer lists (LockBuffer), not documented yet
    /* 0x1C */ TNodeList<THeightFieldBuffer> m_unk1C;
    /* 0x2C */ unsigned int m_uiFieldSectionsX;
    /* 0x30 */ unsigned int m_uiFieldSectionsZ;
    /* 0x34 */ unsigned int m_unk34;                    // serialised after the section counts
    /* 0x38 */ unsigned int m_uiFieldSizeX;
    /* 0x3C */ unsigned int m_uiFieldSizeZ;
};

inline float THeightFieldElement::GetHeight(float baseHeight)
{
    return m_iRawOffset * THeightField::s_fSectionHRangeOn128 + baseHeight;
}

// the meshes a terrain section draws its decals with
class TTERRAIN_API TTerrainDecalMesh : public TQList<TTerrainDecalMesh>::TNode
{
public:
    TTerrainDecalMesh() : m_uiExitMask(0), m_ucBlockMask(0) {}
    ~TTerrainDecalMesh() {}

    void SetMasks(unsigned int exitMask, unsigned char blockMask);
    void Render(TTerrainSection* pSection);
    unsigned char GetBlockMask() { return m_ucBlockMask; }
    unsigned int GetExitMask() { return m_uiExitMask; }

    static void __stdcall Create();
    static void __stdcall Destroy();
    static void __stdcall SetMaterials(TMaterial* material, TMaterial* altMaterial);

private:
    static bool sm_bCreated;
    static TSysMesh** sm_apMeshes;         // 16 shared meshes
    static TMaterial* sm_pNormMaterial;
    static TMaterial* sm_pAltMaterial;

    /* 0x08 */ unsigned int m_uiExitMask;
    /* 0x0C */ unsigned char m_ucBlockMask;
};

class TTerrainDecalSectionMesh;         // TTerrainDecalSectionMesh.h

// a decal's part inside one terrain section (linked into the section's decal list and the decal's own chain)
class TTERRAIN_API TTerrainDecalSection : public TQList<TTerrainDecalSection>::TNode
{
    friend class TTerrainDecal;
    friend class TTerrainSection;

public:
    static float __stdcall DistPointTo2DPlane(TVector2* point, TVector3* plane);
    ~TTerrainDecalSection();

protected:
    TTerrainDecalSection(TTerrainSection* pSection, TTerrainDecal* pDecal);

    void Invalidate();
    TTerrainDecal* GetDecal() { return m_pDecal; }
    TMaterial* GetMaterial();
    void Render();

private:
    void BuildMeshesFromPolyList();
    void SortDecalsByMaterial();
    void Tesselate();
    void NoTesselate();
    void BuildMeshes(int numVertices);
    void BuildMeshesQuickClip(int startX, int startZ, int endX, int endZ, const TVector2& uvStart, const TVector2& uvEndX,
                              const TVector2& uvEndZ, const TVector2& uvEnd);
    void AddClippedPolyToBuffer(short& numVertices, short& numIndices, signed char numPoints);

public:
    static bool __stdcall ClipPolygon2D(TVector2* points, TVector2* uvs, signed char numPoints, TVector2* outPoints, TVector2* outUVs, signed char& numOutPoints,
                                        TVector3* planes, signed char numPlanes);

private:

    static TVector2 s_avGeomBuffer[];       // the clipped polygon
    static TVector2 s_avUVBuffer[];

    /* 0x08 */ TTerrainDecalSection* m_pNextInDecal;    // TTerrainDecal::Invalidate walks this chain
    /* 0x0C */ bool m_unk0C;
    /* 0x10 */ TTerrainSection* m_pSection;
    /* 0x14 */ signed char m_iNumMeshes;                // names: guess (Invalidate destroys the meshes)
    /* 0x18 */ TSysMesh** m_apMeshes;
    /* 0x1C */ TTerrainDecal* m_pDecal;
    /* 0x20 */ signed char m_iLOD;                      // the section's LOD when this was built
    /* 0x24 */ TQList<TTerrainDecalSectionMesh> m_oMeshes;
};

class TTERRAIN_API TTerrainDecal
{
    friend class TTerrainDecalSection;
    friend class TTerrainInterface;
    friend class TTerrainSection;

public:
    static void __stdcall ClearPolyFreeList();

    // one clipped triangle of the decal
    class APoly : public TQList<APoly>::TNode
    {
    public:
        /* 0x08 */ TVector2 m_oPos1;                    // name: guess (the first of the two point sets)
        /* 0x10 */ TVector2 m_oPos2;                    // name: function (RemoveTrisWithMatchingPos2)
        /* 0x18 */ TVector2 m_oPos3;                    // names from here on: guess (AddTriangeToPolyList's order)
        /* 0x20 */ TVector2 m_oUV1;
        /* 0x28 */ TVector2 m_oUV2;
        /* 0x30 */ TVector2 m_oUV3;
        /* 0x38 */ unsigned int m_uiColour1;
        /* 0x3C */ unsigned int m_uiColour2;
        /* 0x40 */ unsigned int m_uiColour3;
    };

    void SetMaterial(TMaterial* material);
    void AddTriangeToPolyList(TVector2& pos1, TVector2& pos2, TVector2& pos3, TVector2& uv1, TVector2& uv2, TVector2& uv3,
                              unsigned int colour1, unsigned int colour2, unsigned int colour3);

    void ClearPolyList();
    void RemoveTrisWithMatchingPos2(TVector2& pos);
    void Invalidate();
    unsigned int GetType() { return m_uiFlags & 0x70000000; }
    unsigned int GetFlags() { return m_uiFlags; }
    void SetLightingNode(TLightingNode* pLightingNode) { m_pLightingNode = pLightingNode; }
    float GetAlpha() { return m_fAlpha; }
    void SetAlpha(float alpha)
    {
        m_fAlpha = alpha;
        Invalidate();
    }
    void SetZBias(int zBias)
    {
        m_iZBias = zBias;
        Invalidate();
    }
    void SetColour(const TVector3& colour)
    {
        m_oColour = colour;
        Invalidate();
    }
    unsigned int GetNumPolys() { return m_uiNumPolys; }
    TQList<APoly>& GetPolyList() { return m_oPolyList; }

protected:
    // made by TTerrainInterface::CreateDecal; what the two point sets mean is not known yet
    TTerrainDecal(TTerrainInterface* pTerrain, unsigned int type, TVector2* pPointsA, TVector2* pPointsB,
                  signed char numPoints, TMaterial* pMaterial, const TVector3& colour, int zBias, float alpha,
                  TLightingNode* pLightingNode);
    TTerrainDecal(TTerrainInterface* pTerrain, unsigned int type, const TVector2& a, const TVector2& b,
                  TMaterial* pMaterial, const TVector3& colour, int zBias, float alpha,
                  TLightingNode* pLightingNode);
    ~TTerrainDecal();

private:
    static TQList<APoly> m_oPolyFreeList;

    /* 0x00 */ TVector2* m_pPoints;                     // name: guess (freed with the decal)
    /* 0x04 */ TVector2* m_pUVs;                        // names: function (NoTesselate clips both)
    /* 0x08 */ signed char m_cNumPoints;
    /* 0x0C */ TMaterial* m_pMaterial;
    /* 0x10 */ TTerrainInterface* m_pTerrain;           // name: function (the constructor)
    /* 0x14 */ TVector3 m_oColour;
    /* 0x20 */ float m_fAlpha;
    /* 0x24 */ TVector2 m_oMinPos;                      // names: caller (TTerrainSection::CreateDecalSection)
    /* 0x2C */ TVector2 m_oMaxPos;
    /* 0x34 */ int m_iZBias;
    /* 0x38 */ unsigned int m_uiFlags;                  // decal type in bits 28-30 (GetType)
    /* 0x3C */ TLightingNode* m_pLightingNode;
    /* 0x40 */ TMatrix44 m_oTextureMatrix;              // name: guess (from the terrain to the picture of the decal)
    /* 0x80 */ TTerrainDecalSection* m_pSections;       // chained through m_pNextInDecal
    /* 0x84 */ TQList<APoly> m_oPolyList;
    /* 0x8C */ unsigned int m_uiNumPolys;
};

inline TMaterial* TTerrainDecalSection::GetMaterial()
{
    return m_pDecal->m_pMaterial;
}

// buffers a section borrows while it is active (TTerrainInterface keeps free lists of them)
class TStrataFieldBuffer : public TQList<TStrataFieldBuffer>::TNode
{
public:
    TStrataFieldBuffer();
    void f1000bfe0(signed char& min, signed char& max);         // the lowest and the highest layer (SetBounds)

    /* 0x08 */ unsigned char m_ucPosX;                  // names: caller (CacheStrataBuffer)
    /* 0x09 */ unsigned char m_ucPosZ;
    /* 0x0A */ unsigned char m_ucLOD;                   // 0xFF while the buffer is free
    /* 0x0B */ unsigned char m_unk0B;
    /* 0x0C */ TTerrainSection* m_pSection;
    /* 0x10 */ unsigned char m_aucStrata[17 * 17];      // name: caller (ComputeStrataBuffer)
};

class TShadowFieldBuffer : public TQList<TShadowFieldBuffer>::TNode
{
public:
    TShadowFieldBuffer() { m_ucLOD = 0xFF; }

    /* 0x08 */ unsigned char m_ucPosX;                  // names: caller (CacheShadowBuffer)
    /* 0x09 */ unsigned char m_ucPosZ;
    /* 0x0A */ unsigned char m_ucLOD;                   // 0xFF while the buffer is free
    /* 0x0B */ unsigned char m_unk0B;
    /* 0x0C */ TTerrainSection* m_pSection;
    // The light on each point of the section, for the two directions of the triangles.  names: caller (ComputeShadowBuffer)
    /* 0x10 */ unsigned char m_aucShadow[17 * 17];
    /* 0x131 */ unsigned char m_aucShadow2[17 * 17];
};

class TTerrainSectionSetElem : public TQList<TTerrainSectionSetElem>::TNode
{
public:
    /* 0x08 */ float m_unk08;                           // GetSectionSetSphere writes 1
    /* 0x0C */ TTerrainSection* m_pSection;             // name: function (GetSectionSetSphere)
};

// one 16x16 block of terrain (0x50 bytes); TTerrainInterface keeps them in one array
class TTERRAIN_API TTerrainSection : public TDList<TTerrainSection>::TNode
{
    friend class TTerrainInterface;
    friend class TTerrainDecal;
    friend class TTerrainDecalSection;

public:
    static unsigned int sm_ui32Counter;                 // LOD update counter, in steps of 0x2000

    TTerrainSection();
    ~TTerrainSection();

    static void __stdcall ResetCounter(TTerrainInterface& terrain);
    static void __stdcall TickLODCounter(TTerrainInterface& terrain);

    void SetDirty(bool bDirty);
    void InvalidateDecals();
    void RenderDecals();
    signed char GetHighestCurrentLOD();
    signed char ComputeLOD(TVector3& position, signed char& highestLOD);
    unsigned short ComputePackedLOD(TTerrainInterface& terrain, TVector3& position);
    TTerrainDecal* GetDecalWithMaterial(TMaterial* pMaterial);
    TTerrainDecalSection* CreateDecalSection(TTerrainDecal* pDecal);
    // name of the last two parameters: guess (a bit per plane, the planes that matter)
    int SectionFrustumCheck(TPlane* planes, unsigned int numPlanes, int clipFlags, int planeMask);
    void ComputeBounds(TTerrainInterface* pTerrain);
    void SetLOD(signed char lod);
    void AddFlags(unsigned int flags);
    void SetFlags(unsigned int flags);
    bool HasGrass();
    void SetGrass(bool bGrass);
    bool IsActivated() const;

    void SetTimeStamp(unsigned int timeStamp) { m_uiTimeStamp = timeStamp; }
    unsigned int GetTimeStamp() const { return m_uiTimeStamp; }
    TTerrainDecalMesh& GetDecalMesh() { return m_oDecalMesh; }
    unsigned int IsLODUpdatedOthers() const { return (m_uiSystemFlags & 0xFFFFF000) > sm_ui32Counter; }
    unsigned int IsLODUpdatedSelf() const { return (m_uiSystemFlags & 0xFFFFF000) >= sm_ui32Counter; }
    signed char GetHighestPossibleLOD() { return (m_uiSystemFlags & 0xC00) >> 10; }
    signed char GetLOD() { return m_uiSystemFlags & 3; }
    void SetGrassMesh(TTerrainGrassMesh* pGrassMesh) { m_pGrassMesh = pGrassMesh; }
    TTerrainGrassMesh* GetGrassMesh() const { return m_pGrassMesh; }
    void SetMeshList(TTerrainMeshEx* pMeshList) { m_pMeshList = pMeshList; }
    TTerrainMeshEx* GetMeshList() const { return m_pMeshList; }
    TTerrainSection* NextSection() const { return m_pNextSection; }
    void InsertInList(TTerrainSection** ppHead)
    {
        m_pNextSection = *ppHead;
        *ppHead = this;
    }
    // name: guess; the highest point of the section (ComputeBounds: half height - centre)
    float GetMaxHeight() const { return m_unk0C - m_unk08; }
    unsigned int GetFlags() const { return m_uiFlags; }
    void SetBounds(signed char min, signed char max)
    {
        m_iBoundsMin = min;
        m_iBoundsMax = max;
    }
    void GetBounds(signed char& min, signed char& max) const
    {
        min = m_iBoundsMin;
        max = m_iBoundsMax;
    }
    void GetBox(TAABox& box) const
    {
        float x = (float)(unsigned int)(m_ucPosX * 16 + 8);
        float z = (float)(unsigned int)(m_ucPosZ * 16 + 8);
        box.m_oCentre.Set(x, m_unk08, z);
        box.m_oBounds.Set(8.0f, m_unk0C, 8.0f);
    }
    void SetShadowBuffer(TShadowFieldBuffer* pBuffer) { m_pShadowBuffer = pBuffer; }
    void SetStrataBuffer(TStrataFieldBuffer* pBuffer) { m_pStrataBuffer = pBuffer; }
    void GetPos(unsigned int& x, unsigned int& z) const
    {
        x = m_ucPosX;
        z = m_ucPosZ;
    }
    void SetPos(unsigned int x, unsigned int z)
    {
        m_ucPosX = x;
        m_ucPosZ = z;
    }
    TShadowFieldBuffer* GetShadowBuffer() const { return m_pShadowBuffer; }
    TStrataFieldBuffer* GetStrataBuffer() const { return m_pStrataBuffer; }

private:
    void SetSystemFlags(unsigned int flags);

    /* 0x08 */ float m_unk08;                           // centre height of the section's box (GetBox)
    /* 0x0C */ float m_unk0C;                           // half height of the box; ActivateTempSection uses 40
    /* 0x10 */ float m_unk10;                           // the lowest height of the section (ComputeBounds)
    /* 0x14 */ TTerrainSection* m_pNextSection;         // InsertInList / NextSection
    /* 0x18 */ unsigned int m_uiSystemFlags;            // bits 0-1 LOD, 10-11 highest LOD, 12-31 counter stamp
    /* 0x1C */ unsigned int m_uiFlags;                  // 0x100 grass, 0x200 dirty
    /* 0x20 */ unsigned int m_uiTimeStamp;
    /* 0x24 */ TStrataFieldBuffer* m_pStrataBuffer;
    /* 0x28 */ TShadowFieldBuffer* m_pShadowBuffer;
    /* 0x2C */ TTerrainMeshEx* m_pMeshList;
    /* 0x30 */ signed char m_iBoundsMin;
    /* 0x31 */ signed char m_iBoundsMax;
    /* 0x32 */ unsigned char m_ucPosX;
    /* 0x33 */ unsigned char m_ucPosZ;
    /* 0x34 */ TQList<TTerrainDecalSection> m_oDecalSections;
    /* 0x3C */ TTerrainGrassMesh* m_pGrassMesh;
    /* 0x40 */ TTerrainDecalMesh m_oDecalMesh;
};

// a terrain mesh: free ones wait in TTerrainInterface's free list, used ones are chained per section
class TTerrainMeshEx : public TQList<TTerrainMeshEx>::TNode
{
public:
    TTerrainMeshEx() : m_pSection(0), m_pMesh(0), m_pNextInSection(0) {}

    /* 0x08 */ TTerrainSection* m_pSection;             // name: caller (ASimJPTerrain::Precache)
    /* 0x0C */ TTerrainMesh* m_pMesh;                   // name: caller (TTerrainSection::RenderDecals)
    /* 0x10 */ TTerrainMeshEx* m_pNextInSection;        // TTerrainSection::m_pMeshList chain
};

// a section's grass mesh; only the field the terrain clears is known
class TTerrainGrassMesh
{
public:
    /* 0x00 */ unsigned char m_unk00[0x0C];
    /* 0x0C */ void* m_unk0C;                           // cleared when the section gives the mesh up
};

// one entry of TTerrainInterface::s_oTTerrainVertexCache; only the time stamp is known
class TTerrainVertexCache
{
public:
    TTerrainVertexCache() { m_uiTStamp = 0; }

    /* 0x00 */ unsigned int m_unk00;
    /* 0x04 */ unsigned int m_uiTStamp;                 // TTerrainInterface::s_ui32TStamp when filled
};

// the patches of a triangle strip (TTerrainInterface::OutputIndex); what the seven values mean is not known yet
class TTPatchStrip
{
public:
    /* 0x00 */ unsigned char m_aucUnk00[7];
};

// A grass mesh that waits for a section
struct GrassMeshCacheEntry : public TDList<GrassMeshCacheEntry>::TNode                                      // name: guess, from s_ui32DefaultGrassMeshCacheSize
{
    GrassMeshCacheEntry() : m_pMesh(0), m_pSection(0), m_uiTimeStamp(0) {}

    /* 0x08 */ TGrassMesh* m_pMesh;
    /* 0x0C */ TTerrainSection* m_pSection;             // name: guess (cleared when a section gives the mesh up)
    /* 0x10 */ unsigned int m_uiTimeStamp;              // name: caller (BeginSceneCallback clears it with the sections' stamps)
};

class TTERRAIN_API TTerrainInterface : public TObject
{
    TOSHI_DECLARE_CLASS(TTerrainInterface)
    friend class TTerrainSection;

public:
    enum TERRAINLOD { };

    static TERRAINLOD sm_eLOD;
    // The distances and heights that each level of detail uses, set by SetLODDetail
    static float sm_fLowLODDist;
    static float sm_fLev2LODDist;
    static float sm_fLev1LODDist;
    static float sm_fLowMountLODDist;
    static float sm_fLev2MountLODDist;
    static float sm_fLev1MountLODDist;
    static float sm_fMountainBounds;
    static float sm_fWaterHeight;
    static float sm_fLowLODHeightChange;

    TTerrainInterface();
    virtual ~TTerrainInterface();

    virtual void Destroy();                                                                  // slot 3
    virtual void DiscardSectionList(TQList<TTerrainSectionSetElem>& list);                    // slot 4
    // names of the two directions: guess
    virtual void GetSectionSetSphere(TVector3& centre, float radius, TVector3& lightDirection, TVector2& forward,
                                     TQList<TTerrainSectionSetElem>& list);                   // slot 5
    // overloads take their vtable slots in reverse declaration order
    virtual TTerrainSection* ActivateTerrainSection(unsigned int x, unsigned int z, TTerrainSection* pSection,
                                                    TVector3* pPos);                         // slot 7
    virtual TTerrainSection* ActivateTerrainSection(TTerrainSection* pSection, TVector3* pPos); // slot 6
    virtual TTerrainSection* ActivateTempSection(TVector3* pPos);                             // slot 8
    virtual float GetShadow(unsigned int x, unsigned int z) const;                           // slot 10
    virtual float GetShadow(float x, float z) const;                                         // slot 9
    virtual void ComputeStrataBuffer(TStrataFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 11
    virtual void ComputeShadowBuffer(TShadowFieldBuffer& buffer, unsigned int, unsigned int,
                                     unsigned int, unsigned int);                            // slot 12
    virtual void ComputeAuxBuffer(unsigned int x, unsigned int z);                           // slot 13
    virtual unsigned int ComputeGrassMask(TTerrainSection* pSection);                        // slot 14
    virtual void CullTerrain(TPlane* pPlanes, unsigned int numPlanes, TTerrainSection** ppSections,
                             unsigned int maxSections, TPlane* pPlanesOut, int flags);   // slot 15
    void UnlockBuffer(THeightFieldBuffer* pBuffer);

    float GetLODHeight(float x, float z) const;
    float GetLODHeightFromCache(float x, float z);
    void Create(TClass& heightFieldClass, unsigned int sectionsX, unsigned int sectionsZ, TRenderInterface* pRenderer, const char* pName);
    void ResetSections();
    void UpdateQuadTree(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1);
    void UpdateWaterDepth();
    void DeactivateTerrainSection(TTerrainSection* pSection);
    void DeactivateTerrainSectionMesh(TTerrainSection* pSection);
    TTerrainMeshEx* GetFreeMesh();
    void DeactivateTerrainSectionShadow(TTerrainSection* pSection);
    void DeactivateTerrainSectionStrata(TTerrainSection* pSection);
    TStrataFieldBuffer* CacheStrataBuffer(unsigned int x, unsigned int z, TTerrainSection* pSection);
    TShadowFieldBuffer* CacheShadowBuffer(unsigned int x, unsigned int z, TTerrainSection* pSection);
    TTerrainDecal* CreateDecal(int type, TVector2* pPointsA, TVector2* pPointsB, unsigned int numPoints,
                               TMaterial* pMaterial, int zBias, float alpha, TLightingNode* pLightingNode);
    TTerrainDecal* CreateDecal(int type, TVector2* pPointsA, TVector2* pPointsB, unsigned int numPoints,
                               TMaterial* pMaterial, const TVector3& colour, int zBias, float alpha,
                               TLightingNode* pLightingNode);
    TTerrainDecal* CreateDecal(int type, const TVector2& a, const TVector2& b, TMaterial* pMaterial,
                               const TVector3& colour, int zBias, float alpha, TLightingNode* pLightingNode);
    void DestroyDecal(TTerrainDecal* pDecal);
    void CacheSectionHeights(unsigned int x, unsigned int z);
    bool SafeGetHeight(TVector3& pos) const;
    void SafeGetHeightPositionSet(TVector3& pos) const;
    void AddRoadDecal(unsigned char x, unsigned char z, TMaterial* pMaterial);
    void SetSectionFlags(unsigned int x, unsigned int z, unsigned int flags);
    void AddSectionFlags(unsigned int x, unsigned int z, unsigned int flags);
    unsigned int GetSectionFlags(unsigned int x, unsigned int z) const;
    void CompileUVMatrices();
    void SetUVMatrix(TMatrix44* pMatrix, int index);
    void GetUVMatrix(TMatrix44* pMatrix, int index);
    void SetMaterial(int index, TMaterial* pMaterial);
    int GetNumThrashedShadow();
    int GetNumThrashedStrata();
    int GetActiveMeshCount();
    void SetWaterHeight(float height);
    void SetGrassModulateScale(float scale);
    void SetLightColours(const TVector3& ambient, const TVector3& sun);
    void SetAmbientColour(const TVector3& colour);
    void SetSunColour(const TVector3& colour);
    float* GetHeightCache();
    THeightFieldBuffer* LockBuffer(unsigned int x, unsigned int z);
    void EnableRenderEnvMap(bool bEnable);
    bool OnLostDevice();
    bool OnResetDevice();
    static TERRAINLOD __stdcall GetLODDetail();
    static void __stdcall SetLODDetail(TERRAINLOD lod);

    unsigned int GetHeightCacheWidth() { return m_uiHeightCacheWidth; }
    static TTerrainInterface* __stdcall GetTerrainInterface() { return ms_pTerrainInterface; }
    TGrassShader* GetGrassShader() { return m_pGrassShader; }
    TTerrainShader* GetTerrainShader() { return m_pTerrainShader; }
    const TVector3& GetSunColour() const { return m_oSunColour; }
    const TVector3& GetAmbientColour() const { return m_oAmbientColour; }
    unsigned int GetVertexCacheTStamp() const { return s_ui32TStamp; }
    unsigned int IncreaseVertexCacheTStamp();
    TTerrainSection* GetSection(unsigned int x, unsigned int z) const
    {
        return m_pSections + x + z * m_pHeightField->GetFieldSectionsX();
    }
    THeightField* GetHeightField() const { return m_pHeightField; }
    unsigned int GetSizeZ() const { return m_pHeightField->GetFieldSizeZ(); }
    unsigned int GetSizeX() const { return m_pHeightField->GetFieldSizeX(); }
    void GetLODHeight(TVector3& pos) const { pos.y = -GetLODHeight(pos.x, pos.z); }
    void GetHeight(TVector3& pos) const { pos.y = -m_pHeightField->GetHeight(pos.x, pos.z); }
    float GetHeight(float x, float z) const { return m_pHeightField->GetHeight(x, z); }
    float GetHeight(int x, int z) const { return m_pHeightField->GetHeight((unsigned int)x, (unsigned int)z); }
    float GetHeight(unsigned int x, unsigned int z) const { return m_pHeightField->GetHeight(x, z); }
    unsigned int StataFromTexture(float texture) const { return (unsigned int)texture; }
    TRenderInterface* GetRenderer() { return m_pRenderer; }

private:
    static bool __stdcall BeginSceneCallback(TTerrainInterface* pTerrain, TRenderInterface* pRenderer,
                                             TRenderInterface::BeginSceneEvent* pEvent);
    void OutputIndex(TTPatchStrip* pStrips, unsigned int& numStrips, TTerrainSection* pSection, unsigned char a,
                     unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f, unsigned char g);

    static TTerrainInterface* ms_pTerrainInterface;
public:     // the access is in the export names (public: 2IA)
    static unsigned int s_ui32DefaultMeshBufferCacheSize;
    static unsigned int s_ui32DefaultGrassMeshCacheSize;
    static unsigned int s_ui32DefaultStrataBufferCacheSize;
    static unsigned int s_ui32DefaultShadowBufferCacheSize;
protected:
    static TVector2 s_avSectionUV[17 * 17];             // the texture coordinates of a section's samples (constructor)

private:
    static unsigned int s_ui32TStamp;                   // vertex cache time stamp
    enum { VERTEX_CACHE_SIZE = 6069 };                  // invented name; the size is from the static initialiser
    static TTerrainVertexCache s_oTTerrainVertexCache[VERTEX_CACHE_SIZE];

protected:
    unsigned short* GetVRemapTable();

private:
    /* 0x04 */ unsigned int m_uiTimeStamp;              // stamp of the active sections (TTerrainSection::IsActivated)
    /* 0x08 */ int m_iActiveMeshCount;
    /* 0x0C */ bool m_unk0C;                           // the constructor writes a byte
    /* 0x0D */ unsigned char m_unk0D[3];
    /* 0x10 */ TVector3 m_oSunColour;
    /* 0x1C */ TVector3 m_oAmbientColour;
protected:   // ASimJPTerrain::GetUIFlags reads it itself
    /* 0x28 */ THeightField* m_pHeightField;

private:
    /* 0x2C */ TTerrainSectionTree* m_pSectionTree;                 // culling tree (CullTerrain, UpdateQuadTree)
    /* 0x30 */ TTerrainSection* m_pSections;            // sections X * sections Z
    /* 0x34 */ unsigned int m_uiMaxStrata;                        // names: caller (CacheStrataBuffer, CacheShadowBuffer)
    /* 0x38 */ unsigned int m_uiMaxShadow;
    /* 0x3C */ TManagedPtr<TRenderInterface> m_pRenderer;
    /* 0x40 */ TQList<TStrataFieldBuffer> m_oFreeStrataBuffers;
    /* 0x48 */ TQList<TStrataFieldBuffer> m_oUsedStrataBuffers;     // the last one used comes first
    /* 0x50 */ TQList<TShadowFieldBuffer> m_oFreeShadowBuffers;
    /* 0x58 */ TQList<TShadowFieldBuffer> m_oUsedShadowBuffers;
    /* 0x60 */ int m_iNumUsedStrata;
    /* 0x64 */ int m_iNumUsedShadow;
protected:   // ASimJPPrevTerrain reads the height cache itself
    /* 0x68 */ unsigned int m_uiCachedSectionX;         // section whose heights m_pHeightCache holds
    /* 0x6C */ unsigned int m_uiCachedSectionZ;
    /* 0x70 */ float* m_pHeightCache;
    /* 0x74 */ unsigned int m_uiHeightCacheWidth;
private:
    /* 0x78 */ int m_unk78;                             // counted down when the height cache is refilled
    /* 0x7C */ TListener<TTerrainInterface, TRenderInterface, TRenderInterface::BeginSceneEvent> m_oBeginSceneListener;   // name: guess (BeginSceneCallback is the static callback of that event)
    /* 0x90 */ TQList<TTerrainMeshEx> m_oFreeMeshes;
    /* 0x98 */ TQList<TTerrainSectionSetElem> m_oFreeSetElems;
    /* 0xA0 */ TDList<TTerrainSection> m_unkA0;         // ActivateTempSection takes the first section found in these
    /* 0xA8 */ TDList<TTerrainSection> m_unkA8;
    /* 0xB0 */ TDList<TTerrainSection> m_unkB0;
    /* 0xB8 */ TDList<GrassMeshCacheEntry> m_oFreeGrassMeshes;  // name: function (Create puts every grass mesh in it)
    /* 0xC0 */ TTerrainMeshEx* m_pMeshCache;            // name: s_ui32DefaultMeshBufferCacheSize
    /* 0xC4 */ GrassMeshCacheEntry* m_pGrassMeshCache;          // name: s_ui32DefaultGrassMeshCacheSize
    /* 0xC8 */ unsigned char m_unkC8[0x10];
    /* 0xD8 */ TTerrainShader* m_pTerrainShader;
    /* 0xDC */ TMaterial* m_apMaterials[7];             // SetMaterial
    /* 0xF8 */ void* m_unkF8;                           // cleared with the members, apart from the materials
    /* 0xFC */ TMatrix44 m_aoUVMatrices[16];            // name: caller (SetUVMatrix, GetUVMatrix)
    /* 0x4FC */ bool m_bRenderEnvMap;
    /* 0x500 */ TGrassShader* m_pGrassShader;
    /* 0x504 */ TWaterShader* m_pWaterShader;           // name: string ("SHSSWATER", Create)
};

} // namespace Toshi

#endif
