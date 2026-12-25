// Z:\Toshi\Source\TTerrain\TTerrainInterface.cpp - the terrain: owns the height field and the
// section array, hands out strata/shadow buffers to active sections, creates decals.
// Not written yet: the constructor, destructor and Destroy, section activation and culling,
// GetSectionSetSphere, GetLODHeight, the buffer computations.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TTerrainShader.h"
#include "TNewDelete.h"
#include "TMath.h"

namespace Toshi {

TOSHI_DEFINE_CLASS(TTerrainInterface, TObject)

TTerrainInterface* TTerrainInterface::ms_pTerrainInterface;
unsigned int TTerrainInterface::s_ui32TStamp;
TTerrainVertexCache TTerrainInterface::s_oTTerrainVertexCache[TTerrainInterface::VERTEX_CACHE_SIZE];
TTerrainInterface::TERRAINLOD TTerrainInterface::sm_eLOD;

static int s_iNumThrashedStrata;                                          // 0x10012524
static int s_iNumThrashedShadow;                                          // 0x10012528

void TTerrainInterface::DiscardSectionList(TQList<TTerrainSectionSetElem>& list)
{
    while (!list.IsEmpty())
        m_oFreeSetElems.InsertTail(list.RemoveHead());
}

TTerrainSection* TTerrainInterface::ActivateTerrainSection(TTerrainSection* pSection, TVector3* pPos)
{
    unsigned int x;
    unsigned int z;
    pSection->GetPos(x, z);
    return ActivateTerrainSection(x, z, pSection, pPos);
}

// activates the first section found in the lists at 0xA0 with a box 40 units high
TTerrainSection* TTerrainInterface::ActivateTempSection(TVector3* pPos)
{
    TTerrainSection* pSection;
    if (!m_unkA0[0].IsEmpty())
        pSection = m_unkA0[0].Head();
    else if (!m_unkA0[1].IsEmpty())
        pSection = m_unkA0[1].Head();
    else if (!m_unkA0[2].IsEmpty())
        pSection = m_unkA0[2].Head();
    else
        return 0;

    unsigned int x;
    unsigned int z;
    pSection->GetPos(x, z);
    float oldHalfHeight = pSection->m_unk0C;
    pSection->m_unk0C = 40.0f;
    TTerrainSection* pResult = ActivateTerrainSection(x, z, pSection, pPos);
    pSection->m_unk0C = oldHalfHeight;
    return pResult;
}

void TTerrainInterface::DeactivateTerrainSectionMesh(TTerrainSection* pSection)
{
    while (pSection->m_pMeshList)
    {
        TTerrainMeshEx* pMesh = pSection->m_pMeshList;
        pSection->m_pMeshList = pMesh->m_pNextInSection;
        pMesh->Remove();
        m_oFreeMeshes.InsertTail(pMesh);
    }
    pSection->InvalidateDecals();
    if (pSection->m_pGrassMesh)
    {
        pSection->m_pGrassMesh->m_unk0C = 0;
        pSection->m_pGrassMesh = 0;
    }
    pSection->Remove();
    pSection->m_uiTimeStamp = 0;
}

void TTerrainInterface::DeactivateTerrainSectionShadow(TTerrainSection* pSection)
{
    TShadowFieldBuffer* pBuffer = pSection->GetShadowBuffer();
    if (pBuffer)
    {
        pBuffer->Remove();
        pBuffer->m_unk0A = 0xFF;
        pSection->SetShadowBuffer(0);
        m_oFreeShadowBuffers.InsertHead(pBuffer);
        m_iNumUsedShadow--;
    }
}

void TTerrainInterface::DeactivateTerrainSectionStrata(TTerrainSection* pSection)
{
    TStrataFieldBuffer* pBuffer = pSection->GetStrataBuffer();
    if (pBuffer)
    {
        pBuffer->Remove();
        pBuffer->m_unk0A = 0xFF;
        pSection->SetStrataBuffer(0);
        m_oFreeStrataBuffers.InsertHead(pBuffer);
        m_iNumUsedStrata--;
    }
}

TTerrainInterface::TERRAINLOD __stdcall TTerrainInterface::GetLODDetail()
{
    return sm_eLOD;
}

float* TTerrainInterface::GetHeightCache()
{
    return m_pHeightCache;
}

void TTerrainInterface::CompileUVMatrices()
{
}

void TTerrainInterface::SetMaterial(int index, TMaterial* pMaterial)
{
    m_apMaterials[index] = pMaterial;
}

int TTerrainInterface::GetNumThrashedShadow()
{
    return s_iNumThrashedShadow;
}

int TTerrainInterface::GetNumThrashedStrata()
{
    return s_iNumThrashedStrata;
}

int TTerrainInterface::GetActiveMeshCount()
{
    return m_iActiveMeshCount;
}

void TTerrainInterface::SetWaterHeight(float height)
{
    m_pTerrainShader->SetWaterHeight(height);
}

void TTerrainInterface::SetGrassModulateScale(float scale)
{
    m_pTerrainShader->SetGrassModulateScale(scale);
}

// When the stamp wraps round, every cache entry is cleared so that none looks newer than the
// stamp, and counting starts again one step past zero.
unsigned int TTerrainInterface::IncreaseVertexCacheTStamp()
{
    unsigned int stamp = s_ui32TStamp + 1;
    if (stamp < s_ui32TStamp)
    {
        for (int i = 0; i < VERTEX_CACHE_SIZE; i++)
            s_oTTerrainVertexCache[i].m_uiTStamp = 0;
        stamp = s_ui32TStamp + 2;
    }
    s_ui32TStamp = stamp;
    return stamp;
}

// fills in pos.y only when pos lies inside the height field
bool TTerrainInterface::SafeGetHeight(TVector3& pos) const
{
    if (pos.x >= 0.0f && pos.z >= 0.0f && pos.x < GetSizeX() - TMath::FLOATEPSILON
        && pos.z < GetSizeZ() - TMath::FLOATEPSILON)
    {
        GetHeight(pos);
        return true;
    }
    return false;
}

// The cache holds 19 x 19 heights: the section's 16 x 16 with one row and column before it and
// two after it.
void TTerrainInterface::CacheSectionHeights(unsigned int x, unsigned int z)
{
    if (x != m_uiCachedSectionX || z != m_uiCachedSectionZ)
    {
        m_unk78--;
        unsigned int index = 0;
        for (unsigned int row = 0; row < 19; row++)
        {
            for (unsigned int column = 0; column < 19; column++)
                m_pHeightCache[index++] = GetHeight(x * 16 - 1 + column, z * 16 - 1 + row);
        }
        m_uiCachedSectionX = x;
        m_uiCachedSectionZ = z;
    }
}

// moves pos inside the height field first, then fills in pos.y
void TTerrainInterface::SafeGetHeightPositionSet(TVector3& pos) const
{
    if (pos.x < 0.0f)
        pos.x = 0.0f;
    if (pos.x > GetSizeX() - TMath::FLOATEPSILON)
        pos.x = GetSizeX() - TMath::FLOATEPSILON;

    if (pos.z < 0.0f)
        pos.z = 0.0f;
    if (pos.z > GetSizeZ() - TMath::FLOATEPSILON)
        pos.z = GetSizeZ() - TMath::FLOATEPSILON;

    GetHeight(pos);
}

// The grass shader takes non-const colours, so each setter keeps its own copy for it.
void TTerrainInterface::SetLightColours(const TVector3& ambient, const TVector3& sun)
{
    TVector3 grassAmbient;
    TVector3 grassSun;
    grassAmbient = ambient;
    grassSun = sun;
    m_oAmbientColour = ambient;
    m_oSunColour = sun;
    m_pTerrainShader->SetLightColours(m_oSunColour, m_oAmbientColour);
    if (m_pGrassShader)
    {
        m_pGrassShader->SetAmbient(grassAmbient);
        m_pGrassShader->SetSun(grassSun);
    }
}

void TTerrainInterface::SetAmbientColour(const TVector3& colour)
{
    TVector3 grassAmbient;
    grassAmbient = colour;
    m_oAmbientColour = colour;
    m_pTerrainShader->SetLightColours(m_oSunColour, m_oAmbientColour);
    if (m_pGrassShader)
        m_pGrassShader->SetAmbient(grassAmbient);
}

void TTerrainInterface::SetSunColour(const TVector3& colour)
{
    TVector3 grassSun;
    grassSun = colour;
    m_oSunColour = colour;
    m_pTerrainShader->SetLightColours(m_oSunColour, m_oAmbientColour);
    if (m_pGrassShader)
        m_pGrassShader->SetSun(grassSun);
}

// without a colour, a decal takes the sun colour
TTerrainDecal* TTerrainInterface::CreateDecal(int type, TVector2* pPointsA, TVector2* pPointsB,
                                              unsigned int numPoints, TMaterial* pMaterial, int zBias,
                                              float alpha, TLightingNode* pLightingNode)
{
    return CreateDecal(type, pPointsA, pPointsB, numPoints, pMaterial, m_oSunColour, zBias, alpha, pLightingNode);
}

TTerrainDecal* TTerrainInterface::CreateDecal(int type, TVector2* pPointsA, TVector2* pPointsB,
                                              unsigned int numPoints, TMaterial* pMaterial,
                                              const TVector3& colour, int zBias, float alpha,
                                              TLightingNode* pLightingNode)
{
    return new TTerrainDecal(this, type, pPointsA, pPointsB, numPoints, pMaterial, colour, zBias, alpha,
                             pLightingNode);
}

TTerrainDecal* TTerrainInterface::CreateDecal(int type, const TVector2& a, const TVector2& b,
                                              TMaterial* pMaterial, const TVector3& colour, int zBias,
                                              float alpha, TLightingNode* pLightingNode)
{
    return new TTerrainDecal(this, type, a, b, pMaterial, colour, zBias, alpha, pLightingNode);
}

void TTerrainInterface::DestroyDecal(TTerrainDecal* pDecal)
{
    delete pDecal;
}

void TTerrainInterface::AddRoadDecal(unsigned char x, unsigned char z, TMaterial* pMaterial)
{
}

void TTerrainInterface::SetSectionFlags(unsigned int x, unsigned int z, unsigned int flags)
{
    GetSection(x, z)->m_uiFlags = flags;
}

void TTerrainInterface::AddSectionFlags(unsigned int x, unsigned int z, unsigned int flags)
{
    GetSection(x, z)->m_uiFlags |= flags;
}

unsigned int TTerrainInterface::GetSectionFlags(unsigned int x, unsigned int z) const
{
    return GetSection(x, z)->m_uiFlags;
}

unsigned int TTerrainInterface::ComputeGrassMask(TTerrainSection* pSection)
{
    return 0;
}

float TTerrainInterface::GetShadow(float x, float z) const
{
    return GetShadow((unsigned int)x, (unsigned int)z);
}

float TTerrainInterface::GetShadow(unsigned int x, unsigned int z) const
{
    return 1.0f;
}

THeightFieldBuffer* TTerrainInterface::LockBuffer(unsigned int x, unsigned int z)
{
    return m_pHeightField->LockBuffer(x, z);
}

void TTerrainInterface::EnableRenderEnvMap(bool bEnable)
{
    m_bRenderEnvMap = bEnable;
}

void TTerrainInterface::DeactivateTerrainSection(TTerrainSection* pSection)
{
    DeactivateTerrainSectionMesh(pSection);
    DeactivateTerrainSectionStrata(pSection);
    DeactivateTerrainSectionShadow(pSection);
}

void TTerrainInterface::ComputeAuxBuffer(unsigned int x, unsigned int z)
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TTerrainInterface)

} // namespace Toshi
