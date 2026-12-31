// Z:\Projects\SimJP\Source\World\ASimJPTerrain.cpp - the park terrain: section flags, UI flags
// per 8x8 block, placement of buildings, trees, roads and fences.
// The flag values are defined at the top of the file, so the functions below compare against
// them as constants (the helpers written in ASimJPTerrain.h read them from memory).
// Not written yet: Create, Precache, the strata/shadow/grass buffers, GenerateCustom, Copy,
// GetTerrainScore(x0, z0, x1, z1), IsCoast, RefreshGrassFlags, Get/SetUIFlags, the region tests and
// placement functions that walk regions, GetShadow, Deserialise, the ClampPositionToTerrain overloads
// other than the int one, CalcTerrainIntersectDist, PlaceRegion, IsInRegion(Fast), the initialisers,
// ComputeStrataPoint, ApplyOffsetToPos, s_vSunlight.
#define SIMJPTERRAIN_EXPORTS
#include <stdlib.h>
#include "ASimJPTerrain.h"
#include "TMath.h"
#include "ASimJPHeightField.h"
#include "TNewDelete.h"

const unsigned int ASimJPTerrain::s_uiNumBitsPerUI = 5;
const unsigned int ASimJPTerrain::s_uiUIMask = 31;
const unsigned int ASimJPTerrain::s_uiTLUIShift = 10;
const unsigned int ASimJPTerrain::s_uiTRUIShift = 15;
const unsigned int ASimJPTerrain::s_uiBLUIShift = 20;
const unsigned int ASimJPTerrain::s_uiBRUIShift = 25;
const unsigned int ASimJPTerrain::s_uiBuilding = 1;
const unsigned int ASimJPTerrain::s_uiFreeBuilding = 2;
const unsigned int ASimJPTerrain::s_uiFence = 3;
const unsigned int ASimJPTerrain::s_uiPaleoTree = 4;
const unsigned int ASimJPTerrain::s_uiModernTree = 5;
const unsigned int ASimJPTerrain::s_uiRoad = 6;
const unsigned int ASimJPTerrain::s_uiWater = 7;
const unsigned int ASimJPTerrain::s_uiSafariPoint = 8;
const unsigned int ASimJPTerrain::s_uiDirtyRoad = 9;
const unsigned int ASimJPTerrain::s_uiRoadWithBench = 10;
const unsigned int ASimJPTerrain::s_uiDirtyRoadWithBench = 11;
const unsigned int ASimJPTerrain::s_uiRoadWithBin = 12;
const unsigned int ASimJPTerrain::s_uiDirtyRoadWithBin = 13;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectBL = 14;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectBR = 15;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectTL = 16;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighRectTR = 17;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusBL = 18;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusBR = 19;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusTL = 20;
const unsigned int ASimJPTerrain::s_uiFreeBuildingHighPlusTR = 21;
const unsigned int ASimJPTerrain::s_uiPartialObstructedBuilding = 22;
const unsigned int ASimJPTerrain::s_uiRoad4Mask = 0x0C631800;       // s_uiRoad in all four UI fields
const unsigned int ASimJPTerrain::s_uiSerialise4Mask = 0xF9CE73FF;  // clears s_uiFence in all four UI fields
const unsigned int ASimJPTerrain::TerrainSectionGrass = 0x40000000;
const unsigned int ASimJPTerrain::TerrainSectionIsActive = 0x80000000;
const unsigned int ASimJPTerrain::s_uiTerrainUIBlockSize = 8;
const unsigned int ASimJPTerrain::s_uiTerrainUIShift = 3;

TOSHI_DEFINE_CLASS(ASimJPTerrain, Toshi::TTerrainInterface)

ASimJPTerrain::ASimJPTerrain()
{
    m_pKernel = 0;
    m_fDeepWaterHeight = -3.0f;
    m_unk66C = 1.0f;
    m_unk670 = 6.0f;
    m_fHillsHeight = 0.3f;
    m_unk678 = 0.3f;
    m_unk67C = 5.0f;
    m_unk680 = 21.18f;
    m_unk684 = 0.0f;
    m_unk68C = 0.0f;
    m_unk690 = 0.1f;
    m_unk694 = 0.25f;
    m_unk69C = 0.12f;
    m_unk6A0 = 0.15f;
    m_unk6A4 = 0.32f;
    m_unk6AC = 0.7f;
    m_unk6B0 = 0.8f;
    m_unk6B4 = 3.6f;
    m_unk6B8 = 0.2f;
    m_unk6BC = 1234;
    m_unk6C0 = 0.0f;
    m_unk6C4 = 0.1f;
    m_unk6C8 = 0.0f;
    m_unk688 = 0.05f * (1.0f / 255.0f);
    m_unk698 = 0.46f * (1.0f / 255.0f);
    m_unk6A8 = 0.4f * (1.0f / 255.0f);
}

// Generates a custom island; the meaning of the settings after the seed is not known yet
void ASimJPTerrain::GenerateCustom(unsigned int seed, float unk2, float unk3, float unk4, float unk5, int unk6,
                                   int unk7, int unk8, int unk9, int unk10, float unk11, float unk12, float unk13)
{
    ASimJPHeightField* pHeightField = (ASimJPHeightField*)GetHeightField();

    pHeightField->SetKernel(GetKernel());
    ResetSections();
    pHeightField->GenerateCustomHeightField(seed, unk2, unk3, unk4, unk5, unk6, unk7, unk8, unk9, unk10, unk11,
                                            unk12, unk13);
    UpdateQuadTree(0, 0, GetHeightField()->GetFieldSectionsX(), GetHeightField()->GetFieldSectionsZ());
    UpdateWaterDepth();
    InitializeGrass();
    InitializeUIFlags();
    Precache();
}

// Takes the heights of a generated island
void ASimJPTerrain::Copy(ASimJPHeightFieldGeneration* pGeneration)
{
    ASimJPHeightField* pHeightField = (ASimJPHeightField*)GetHeightField();

    pHeightField->SetKernel(GetKernel());
    ResetSections();
    pHeightField->Copy(pGeneration);
    UpdateQuadTree(0, 0, GetHeightField()->GetFieldSectionsX(), GetHeightField()->GetFieldSectionsZ());
    UpdateWaterDepth();
    InitializeGrass();
    InitializeUIFlags();
    Precache();
}

void ASimJPTerrain::GenerateIslaNublar()
{
    ASimJPHeightField* pHeightField = (ASimJPHeightField*)GetHeightField();

    pHeightField->SetKernel(GetKernel());
    ResetSections();
    pHeightField->GenerateIslaNublar();
    UpdateQuadTree(0, 0, GetHeightField()->GetFieldSectionsX(), GetHeightField()->GetFieldSectionsZ());
    UpdateWaterDepth();
    InitializeGrass();
    InitializeUIFlags();
    Precache();
}

// Land next to water in x or z. The last row in z is tested against the field size in x, which
// only works because the fields are square (the original's own slip, kept)
bool ASimJPTerrain::IsCoast(unsigned int x, unsigned int z) const
{
    if (IsLand(x, z))
    {
        if ((z > 0 && !IsLand(x, z - 1)) ||
            (x < GetHeightField()->GetFieldSizeX() - 1 && !IsLand(x + 1, z)) ||
            (z < GetHeightField()->GetFieldSizeX() - 1 && !IsLand(x, z + 1)) ||
            (x > 0 && !IsLand(x - 1, z)))
            return true;
    }
    return false;
}

// Grass grows on a section whose strata value at its centre is between 0.25 and 0.6. The rows are
// counted from x0 / 16, not z0 / 16 (the original's own slip, kept)
void ASimJPTerrain::RefreshGrassFlags(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    unsigned int sectionX0 = x0 / 16;
    unsigned int sectionX1 = x1 / 16;
    unsigned int sectionZ1 = z1 / 16;

    if (sectionX1 >= GetHeightField()->GetFieldSectionsX())
        sectionX1 = GetHeightField()->GetFieldSectionsX() - 1;
    if (sectionZ1 >= GetHeightField()->GetFieldSectionsZ())
        sectionZ1 = GetHeightField()->GetFieldSectionsZ() - 1;

    for (unsigned int sectionZ = sectionX0; sectionZ <= sectionZ1; sectionZ++)
        for (unsigned int sectionX = sectionX0; sectionX <= sectionX1; sectionX++)
        {
            unsigned int x = sectionX * 16 + 8;
            unsigned int z = sectionZ * 16 + 8;
            float strata = ComputeStrataPoint(x, z);

            if (strata > 0.25f && strata < 0.6f)
                AddFlags(x, z, TerrainSectionGrass);
            else
            {
                unsigned int flags = GetFlags(x, z);
                if (flags & TerrainSectionGrass)
                    SetFlags(x, z, flags & ~TerrainSectionGrass);
            }
        }
}

// the section flags of the 16x16 section holding (x, z)
void ASimJPTerrain::SetFlags(unsigned int x, unsigned int z, unsigned int flags)
{
    unsigned int sectionX = x / 16;
    unsigned int sectionZ = z / 16;

    SetSectionFlags(sectionX, sectionZ, flags);
    GetSection(sectionX, sectionZ)->SetDirty(true);
}

// The UI flags of the 8x8 block holding (x, z): which quarter of its section it is picks the field
unsigned int ASimJPTerrain::GetUIFlags(unsigned int x, unsigned int z) const
{
    if (x >= m_pHeightField->GetFieldSizeX() || z >= m_pHeightField->GetFieldSizeZ())
        return 0;

    unsigned int sectionX = x >> 4;
    unsigned int sectionZ = z >> 4;
    unsigned int flags = GetSectionFlags(sectionX, sectionZ);
    // the position inside the section
    x = x - (sectionX << 4);
    z = z - (sectionZ << 4);

    if (x >= 8)
    {
        if (z >= 8)
            return GetTRUIFromFlags(flags);
        return GetBRUIFromFlags(flags);
    }
    if (z >= 8)
        return GetTLUIFromFlags(flags);
    return GetBLUIFromFlags(flags);
}

void ASimJPTerrain::SetUIFlags(unsigned int x, unsigned int z, unsigned int uiFlags)
{
    unsigned int sectionX = x / 16;
    unsigned int sectionZ = z / 16;
    unsigned int flags = GetSectionFlags(sectionX, sectionZ);
    unsigned int localX = x - sectionX * 16;
    unsigned int localZ = z - sectionZ * 16;

    if (localX < 8)
    {
        if (localZ < 8)
            flags = (flags & ~(s_uiUIMask << s_uiBLUIShift)) | (uiFlags << s_uiBLUIShift);
        else
            flags = (flags & ~(s_uiUIMask << s_uiTLUIShift)) | (uiFlags << s_uiTLUIShift);
    }
    else if (localZ < 8)
        flags = (flags & ~(s_uiUIMask << s_uiBRUIShift)) | (uiFlags << s_uiBRUIShift);
    else
        flags = (flags & ~(s_uiUIMask << s_uiTRUIShift)) | (uiFlags << s_uiTRUIShift);

    SetSectionFlags(sectionX, sectionZ, flags);
    GetSection(sectionX, sectionZ)->SetDirty(true);
}

bool ASimJPTerrain::IsObstructedBuilding(unsigned int x, unsigned int z) const
{
    unsigned int flags = GetUIFlags(x, z);
    return flags == s_uiBuilding || flags == s_uiPartialObstructedBuilding || flags == s_uiFence;
}

bool ASimJPTerrain::IsTree(unsigned int x, unsigned int z) const
{
    unsigned int flags = GetUIFlags(x, z);
    return flags == s_uiPaleoTree || flags == s_uiModernTree;
}

bool ASimJPTerrain::IsObstructedInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1) const
{
    return IsInRegion(x0, z0, x1, z1, s_uiBuilding) || IsInRegion(x0, z0, x1, z1, s_uiPartialObstructedBuilding) ||
           IsInRegion(x0, z0, x1, z1, s_uiFence);
}

// Grass grows on a section marked for grass, in a block that holds no building, road or water
bool ASimJPTerrain::IsGrass(unsigned int x, unsigned int z) const
{
    if (x < GetHeightField()->GetFieldSizeX() && z < GetHeightField()->GetFieldSizeZ())
    {
        unsigned int flags = GetSectionFlags(x / 16, z / 16);
        if (flags & TerrainSectionGrass)
        {
            unsigned int uiFlags;
            if (x % 16 < 8)
            {
                if (z % 16 < 8)
                    uiFlags = GetBLUIFromFlags(flags);
                else
                    uiFlags = GetTLUIFromFlags(flags);
            }
            else if (z % 16 < 8)
                uiFlags = GetBRUIFromFlags(flags);
            else
                uiFlags = GetTRUIFromFlags(flags);

            if (IsUIFlagABuilding(uiFlags) || IsUIFlagRoad(uiFlags))
                return false;
            if (!IsUIFlagWater(uiFlags))
                return true;
            return false;
        }
    }
    return false;
}

void ASimJPTerrain::PlaceTreeRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                                    bool bPaleoTree)
{
    PlaceRegion(x0, z0, x1, z1, (bPaleoTree == true) ? s_uiPaleoTree : s_uiModernTree, false);
}

// anything but nothing or a tree
bool ASimJPTerrain::IsObstructed(unsigned int x, unsigned int z) const
{
    unsigned int flags = GetUIFlags(x, z);
    return flags != 0 && flags != s_uiPaleoTree && flags != s_uiModernTree;
}

// clamps to the height field; true when the position was outside it
bool ASimJPTerrain::ClampPositionToTerrain(int& x, int& z) const
{
    bool bClamped = false;

    if (x < 0)
    {
        x = 0;
        bClamped = true;
    }
    else if ((unsigned int)x > GetHeightField()->GetFieldSizeX())
    {
        x = GetHeightField()->GetFieldSizeX();
        bClamped = true;
    }

    if (z < 0)
    {
        z = 0;
        bClamped = true;
    }
    else if ((unsigned int)z > GetHeightField()->GetFieldSizeZ())
    {
        z = GetHeightField()->GetFieldSizeZ();
        bClamped = true;
    }

    return bClamped;
}

bool ASimJPTerrain::ClampPositionToTerrain(Toshi::TVector2& pos) const
{
    bool bClamped = false;

    if (pos.x < 0.0f)
    {
        pos.x = 0.0f;
        bClamped = true;
    }
    else if (pos.x > GetHeightField()->GetFieldSizeX())
    {
        pos.x = (int)GetHeightField()->GetFieldSizeX();
        bClamped = true;
    }

    if (pos.y < 0.0f)
    {
        pos.y = 0.0f;
        bClamped = true;
    }
    else if (pos.y > GetHeightField()->GetFieldSizeZ())
    {
        pos.y = (int)GetHeightField()->GetFieldSizeZ();
        bClamped = true;
    }

    return bClamped;
}

// clamps x and z; the height is left alone
bool ASimJPTerrain::ClampPositionToTerrain(Toshi::TVector3& pos) const
{
    bool bClamped = false;

    if (pos.x < 0.0f)
    {
        pos.x = 0.0f;
        bClamped = true;
    }
    else if (pos.x > GetHeightField()->GetFieldSizeX())
    {
        pos.x = (int)GetHeightField()->GetFieldSizeX();
        bClamped = true;
    }

    if (pos.z < 0.0f)
    {
        pos.z = 0.0f;
        bClamped = true;
    }
    else if (pos.z > GetHeightField()->GetFieldSizeZ())
    {
        pos.z = (int)GetHeightField()->GetFieldSizeZ();
        bClamped = true;
    }

    return bClamped;
}

// Writes the UI flags of every block in the region; the corners may come in either order
void ASimJPTerrain::PlaceRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                                unsigned int uiFlags, bool bMarkDirty)
{
    unsigned int temp;

    if (x1 < x0)
    {
        temp = x0;
        x0 = x1;
        x1 = temp;
    }
    if (z1 < z0)
    {
        temp = z0;
        z0 = z1;
        z1 = temp;
    }

    for (unsigned int z = z0; z < z1; z += s_uiTerrainUIBlockSize)
        for (unsigned int x = x0; x < x1; x += s_uiTerrainUIBlockSize)
        {
            unsigned int sectionX = x / 16;
            unsigned int sectionZ = z / 16;
            unsigned int flags = GetSectionFlags(sectionX, sectionZ);
            unsigned int localX = x - sectionX * 16;
            unsigned int localZ = z - sectionZ * 16;

            if (localX < 8)
            {
                if (localZ < 8)
                    flags = (flags & ~(s_uiUIMask << s_uiBLUIShift)) | (uiFlags << s_uiBLUIShift);
                else
                    flags = (flags & ~(s_uiUIMask << s_uiTLUIShift)) | (uiFlags << s_uiTLUIShift);
            }
            else if (localZ < 8)
                flags = (flags & ~(s_uiUIMask << s_uiBRUIShift)) | (uiFlags << s_uiBRUIShift);
            else
                flags = (flags & ~(s_uiUIMask << s_uiTRUIShift)) | (uiFlags << s_uiTRUIShift);

            SetSectionFlags(sectionX, sectionZ, flags);
            if (bMarkDirty)
                GetSection(sectionX, sectionZ)->SetDirty(true);
        }
}

// True when any block of the region holds the given UI flags
bool ASimJPTerrain::IsInRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1,
                               unsigned int uiFlags) const
{
    unsigned int temp;

    if (x1 < x0)
    {
        temp = x0;
        x0 = x1;
        x1 = temp;
    }
    if (z1 < z0)
    {
        temp = z0;
        z0 = z1;
        z1 = temp;
    }

    for (unsigned int z = z0; z < z1; z += s_uiTerrainUIBlockSize)
    {
        unsigned int sectionZ = z / 16;
        for (unsigned int x = x0; x < x1; x += s_uiTerrainUIBlockSize)
        {
            unsigned int sectionX = x / 16;
            unsigned int localX = x - sectionX * 16;
            unsigned int localZ = z - sectionZ * 16;
            unsigned int flags = GetSectionFlags(sectionX, sectionZ);

            if (localX < 8)
            {
                if (localZ < 8)
                {
                    if (GetBLUIFromFlags(flags) == uiFlags)
                        return true;
                }
                else if (GetTLUIFromFlags(flags) == uiFlags)
                    return true;
            }
            else if (localZ < 8)
            {
                if (GetBRUIFromFlags(flags) == uiFlags)
                    return true;
            }
            else if (GetTRUIFromFlags(flags) == uiFlags)
                return true;
        }
    }

    return false;
}

// Marks the sections whose strata value at the centre is between 0.25 and 0.6 for grass
void ASimJPTerrain::InitializeGrass()
{
    for (unsigned int sectionZ = 0; sectionZ < GetHeightField()->GetFieldSectionsZ(); sectionZ++)
        for (unsigned int sectionX = 0; sectionX < GetHeightField()->GetFieldSectionsX(); sectionX++)
        {
            unsigned int x = sectionX * 16 + 8;
            unsigned int z = sectionZ * 16 + 8;
            float strata = ComputeStrataPoint(x, z);

            if (strata > 0.25f && strata < 0.6f)
                AddFlags(x, z, TerrainSectionGrass);
        }
}

void ASimJPTerrain::ComputeAuxBuffer(unsigned int x, unsigned int z)
{
    AddSectionFlags(x, z, TerrainSectionIsActive);
}

void ASimJPTerrain::UnloadTerrainTextures()
{
}

void ASimJPTerrain::LoadTerrainTextures()
{
}

bool ASimJPTerrain::Serialise(Toshi::TFile* pFile)
{
    GetHeightField()->Serialise(pFile);
    return true;
}

void ASimJPTerrain::SaveUIDataAsPPM(const Toshi::TCString&)
{
}

void ASimJPTerrain::ClearRegion(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1)
{
    PlaceRegion(x0, z0, x1, z1, 0, true);
}

void ASimJPTerrain::PlaceBuilding(unsigned int x, unsigned int z)
{
    SetUIFlags(x, z, s_uiBuilding);
}

void ASimJPTerrain::PlaceSafariPoint(unsigned int x, unsigned int z)
{
    SetUIFlags(x, z, s_uiSafariPoint);
}

void ASimJPTerrain::PlaceRoad(unsigned int x, unsigned int z)
{
    SetUIFlags(x, z, s_uiRoad);
}

bool ASimJPTerrain::IsSafariPoint(unsigned int x, unsigned int z) const
{
    return GetUIFlags(x, z) == s_uiSafariPoint;
}

bool ASimJPTerrain::IsWater(unsigned int x, unsigned int z) const
{
    return GetUIFlags(x, z) == s_uiWater;
}

bool ASimJPTerrain::IsRoad(unsigned int x, unsigned int z) const
{
    return GetUIFlags(x, z) == s_uiRoad;
}

bool ASimJPTerrain::IsFence(unsigned int x, unsigned int z) const
{
    return GetUIFlags(x, z) == s_uiFence;
}

bool ASimJPTerrain::IsBuilding(unsigned int x, unsigned int z) const
{
    return IsUIFlagABuilding(GetUIFlags(x, z));
}

unsigned int ASimJPTerrain::GetFlags(unsigned int x, unsigned int z) const
{
    return GetSectionFlags(x / 16, z / 16);
}

void ASimJPTerrain::AddFlags(unsigned int x, unsigned int z, unsigned int flags)
{
    AddSectionFlags(x / 16, z / 16, flags);
}

// inline: IsCoast has it inlined in the original (the heightfield GetHeight call through [this+0x28] and the bool test for
// the centre and each neighbour), and the exported copy stays here
inline bool ASimJPTerrain::IsLand(unsigned int x, unsigned int z) const
{
    return GetHeight(x, z) > 0.0f;
}

float ASimJPTerrain::GetTerrainScore() const
{
    return GetTerrainScore(0, 0, GetHeightField()->GetFieldSizeX(), GetHeightField()->GetFieldSizeZ());
}

void ASimJPTerrain::Destroy()
{
}

ASimJPTerrain::~ASimJPTerrain()
{
    Destroy();
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASimJPTerrain)

// Goes from UI block to UI block with Bresenham's method. Trees do not stop who walks there, but slow him down.
bool ASimJPTerrain::IsLineObstructed(unsigned int x0, unsigned int z0, unsigned int x1, unsigned int z1, float* pSpeed, bool bSkipFirst, bool bSkipLast) const
{
    unsigned int x = x0;
    unsigned int z = z0;
    unsigned int distanceX = abs((int)(x1 - x0));
    unsigned int distanceZ = abs((int)(z1 - z0));
    int stepX = x1 > x0 ? (int)s_uiTerrainUIBlockSize : -(int)s_uiTerrainUIBlockSize;
    int stepZ = z1 > z0 ? (int)s_uiTerrainUIBlockSize : -(int)s_uiTerrainUIBlockSize;
    int sideX = stepX;
    int sideZ = stepZ;
    int denominator;
    int numerator;
    int add;
    int count;
    if (distanceX >= distanceZ)
    {
        stepZ = 0;
        sideX = 0;
        denominator = distanceX;
        numerator = distanceX / 2;
        add = distanceZ;
        count = (int)(distanceX * 0.125f) + 1;
    }
    else
    {
        stepX = 0;
        sideZ = 0;
        denominator = distanceZ;
        numerator = distanceZ / 2;
        add = distanceX;
        count = (int)(distanceZ * 0.125f) + 1;
    }

    int i = 0;
    if (bSkipFirst == true)
    {
        numerator += add;
        if (numerator >= denominator)
        {
            numerator -= denominator;
            x += sideX;
            z += sideZ;
        }
        x += stepX;
        z += stepZ;
        i = 1;
    }
    if (bSkipLast == true)
    {
        count--;
    }

    int buildings = 0;
    int waterBlocks = 0;
    int trees = 0;
    for (; i <= count; i++)
    {
        unsigned int flags = GetUIFlags(x, z);
        if (flags == s_uiBuilding || flags == s_uiPartialObstructedBuilding || flags == s_uiFence)
        {
            buildings++;
        }
        else if (flags == s_uiWater)
        {
            waterBlocks++;
        }
        else if (flags == s_uiPaleoTree || flags == s_uiModernTree)
        {
            trees++;
        }
        numerator += add;
        if (numerator >= denominator)
        {
            numerator -= denominator;
            x += sideX;
            z += sideZ;
        }
        x += stepX;
        z += stepZ;
    }

    bool bObstructed = false;
    float speed = 1.0f;
    if (buildings > 0)
    {
        bObstructed = true;
        speed = 0.0f;
    }
    if (trees >= 2)
    {
        speed = Toshi::TMath::Min(speed, (float)trees / (float)count * -0.5f + 0.75f);
    }
    if (waterBlocks > 0)
    {
        bObstructed = true;
    }
    if (pSpeed != 0)
    {
        *pSpeed = speed;
    }
    return bObstructed;
}

// Only a section that crosses the zero level is looked at point by point
void ASimJPTerrain::InitializeUIFlags()
{
    for (unsigned int z = 0; z < GetHeightField()->GetFieldSectionsZ(); z++)
    {
        for (unsigned int x = 0; x < GetHeightField()->GetFieldSectionsX(); x++)
        {
            float baseHeight = GetHeightField()->GetSection(x, z)->m_fBaseHeight;
            float highest = baseHeight + 127.0f * Toshi::THeightField::s_fSectionHRangeOn128;
            float lowest = baseHeight - 128.0f * Toshi::THeightField::s_fSectionHRangeOn128;
            if (lowest > 0.0f)
            {
                SetUIFlags(x * 16 + 4, z * 16 + 4, s_uiWater);
                SetUIFlags(x * 16 + 12, z * 16 + 4, s_uiWater);
                SetUIFlags(x * 16 + 4, z * 16 + 12, s_uiWater);
                SetUIFlags(x * 16 + 12, z * 16 + 12, s_uiWater);
            }
            else if (highest > 0.0f)
            {
                for (int blockZ = 0; blockZ < 2; blockZ++)
                {
                    for (int blockX = 0; blockX < 2; blockX++)
                    {
                        unsigned int startX = x * 16 + blockX * 8;
                        unsigned int startZ = z * 16 + blockZ * 8;
                        bool water = false;
                        for (unsigned int pointZ = 0; pointZ < 8; pointZ++)
                        {
                            for (unsigned int pointX = 0; pointX < 8; pointX++)
                            {
                                water |= GetHeightField()->GetHeight(startX + pointX, startZ + pointZ) <= 0.0f;
                            }
                        }
                        if (water)
                        {
                            SetUIFlags(startX + 4, startZ + 4, s_uiWater);
                        }
                    }
                }
            }
            GetSection(x, z)->SetDirty(true);
        }
    }
}
