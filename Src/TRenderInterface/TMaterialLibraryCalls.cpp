// TMaterialLibrary: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TMaterialLibrary.h"
#include "TRenderInterface.h"
#include "TShader.h"
#include "TTextureFactory.h"
#include "TTextureResource.h"
#include "TFile.h"
#include "TCString.h"
#include "TSystem.h"


namespace Toshi {

// The platform shaders and materials (TRenderD3DInterface.dll) - only the virtual slots this file
// calls; the names are placeholders.
class TSkinShaderI : public TShader
{
public:
    virtual void _Slot12() = 0;
    virtual void _Slot13() = 0;
    virtual void _Slot14() = 0;
    virtual void _Slot15() = 0;
    virtual void _Slot16() = 0;
    virtual void _Slot17() = 0;
    virtual void _Slot18() = 0;
    virtual void _Slot19() = 0;
    virtual void _Slot20() = 0;
    virtual void _Slot21() = 0;
    virtual void _Slot22() = 0;
    virtual void _Slot23() = 0;
    virtual void _Slot24() = 0;
    virtual void _Slot25() = 0;
    virtual void _Slot26() = 0;
    virtual void _Slot27() = 0;
    virtual void _Slot28() = 0;
    virtual void _Slot29() = 0;
    virtual void _Slot30() = 0;
    virtual void _Slot31() = 0;
    virtual void _Slot32() = 0;
    virtual void _Slot33() = 0;
    virtual TMaterial* CreateMaterial(const char* name) = 0;   // slot 34
};

class TTerrainShaderI : public TShader
{
public:
    virtual void _Slot12() = 0;
    virtual void _Slot13() = 0;
    virtual void _Slot14() = 0;
    virtual void _Slot15() = 0;
    virtual void _Slot16() = 0;
    virtual void _Slot17() = 0;
    virtual void _Slot18() = 0;
    virtual void _Slot19() = 0;
    virtual void _Slot20() = 0;
    virtual void _Slot21() = 0;
    virtual void _Slot22() = 0;
    virtual void _Slot23() = 0;
    virtual void _Slot24() = 0;
    virtual void _Slot25() = 0;
    virtual void _Slot26() = 0;
    virtual void _Slot27() = 0;
    virtual void _Slot28() = 0;
    virtual void _Slot29() = 0;
    virtual void _Slot30() = 0;
    virtual void _Slot31() = 0;
    virtual void _Slot32() = 0;
    virtual void _Slot33() = 0;
    virtual void _Slot34() = 0;
    virtual void _Slot35() = 0;
    virtual void _Slot36() = 0;
    virtual void _Slot37() = 0;
    virtual void _Slot38() = 0;
    virtual void _Slot39() = 0;
    virtual void _Slot40() = 0;
    virtual void _Slot41() = 0;
    virtual void _Slot42() = 0;
    virtual void _Slot43() = 0;
    virtual void _Slot44() = 0;
    virtual void _Slot45() = 0;
    virtual void _Slot46() = 0;
    virtual void _Slot47() = 0;
    virtual void _Slot48() = 0;
    virtual void _Slot49() = 0;
    virtual void _Slot50() = 0;
    virtual void _Slot51() = 0;
    virtual void _Slot52() = 0;
    virtual void _Slot53() = 0;
    virtual void _Slot54() = 0;
    virtual void _Slot55() = 0;
    virtual void _Slot56() = 0;
    virtual void _Slot57() = 0;
    virtual void _Slot58() = 0;
    virtual void _Slot59() = 0;
    virtual void _Slot60() = 0;
    virtual void _Slot61() = 0;
    virtual void _Slot62() = 0;
    virtual void _Slot63() = 0;
    virtual void _Slot64() = 0;
    virtual void _Slot65() = 0;
    virtual void _Slot66() = 0;
    virtual void _Slot67() = 0;
    virtual void _Slot68() = 0;
    virtual void _Slot69() = 0;
    virtual void _Slot70() = 0;
    virtual void _Slot71() = 0;
    virtual TMaterial* CreateMaterial(const char* name) = 0;   // slot 72
};

class TTerrainDecalShaderI : public TShader
{
public:
    virtual void _Slot12() = 0;
    virtual void _Slot13() = 0;
    virtual void _Slot14() = 0;
    virtual void _Slot15() = 0;
    virtual void _Slot16() = 0;
    virtual void _Slot17() = 0;
    virtual void _Slot18() = 0;
    virtual void _Slot19() = 0;
    virtual void _Slot20() = 0;
    virtual void _Slot21() = 0;
    virtual void _Slot22() = 0;
    virtual void _Slot23() = 0;
    virtual void _Slot24() = 0;
    virtual void _Slot25() = 0;
    virtual void _Slot26() = 0;
    virtual void _Slot27() = 0;
    virtual void _Slot28() = 0;
    virtual void _Slot29() = 0;
    virtual void _Slot30() = 0;
    virtual void _Slot31() = 0;
    virtual void _Slot32() = 0;
    virtual void _Slot33() = 0;
    virtual void _Slot34() = 0;
    virtual void _Slot35() = 0;
    virtual void _Slot36() = 0;
    virtual void _Slot37() = 0;
    virtual void _Slot38() = 0;
    virtual void _Slot39() = 0;
    virtual void _Slot40() = 0;
    virtual void _Slot41() = 0;
    virtual void _Slot42() = 0;
    virtual void _Slot43() = 0;
    virtual void _Slot44() = 0;
    virtual void _Slot45() = 0;
    virtual void _Slot46() = 0;
    virtual void _Slot47() = 0;
    virtual void _Slot48() = 0;
    virtual void _Slot49() = 0;
    virtual void _Slot50() = 0;
    virtual void _Slot51() = 0;
    virtual void _Slot52() = 0;
    virtual void _Slot53() = 0;
    virtual void _Slot54() = 0;
    virtual void _Slot55() = 0;
    virtual void _Slot56() = 0;
    virtual void _Slot57() = 0;
    virtual void _Slot58() = 0;
    virtual void _Slot59() = 0;
    virtual void _Slot60() = 0;
    virtual void _Slot61() = 0;
    virtual void _Slot62() = 0;
    virtual void _Slot63() = 0;
    virtual void _Slot64() = 0;
    virtual void _Slot65() = 0;
    virtual void _Slot66() = 0;
    virtual void _Slot67() = 0;
    virtual void _Slot68() = 0;
    virtual void _Slot69() = 0;
    virtual void _Slot70() = 0;
    virtual void _Slot71() = 0;
    virtual void _Slot72() = 0;
    virtual TMaterial* CreateMaterial(const char* name) = 0;   // slot 73
};

class TSysShaderI : public TShader
{
public:
    virtual void _Slot12() = 0;
    virtual void _Slot13() = 0;
    virtual TMaterial* CreateMaterial(const char* name) = 0;   // slot 14
};

class TSpriteShaderI : public TShader
{
public:
    virtual TMaterial* CreateMaterial(const char* name) = 0;   // slot 12
};

// every platform material: blend mode in slot 12, textures from +0x40
class TPlatformMaterialI : public TMaterial
{
public:
    virtual void SetBlendMode(int mode) = 0;    // slot 12
    virtual void _Slot13() = 0;
    virtual void Finalise() = 0;                // slot 14 (skin materials)

    TTextureResource* m_apTextures[1];          // +0x40
};

const TTEXTURERESOURCEFORMAT TMaterialLibrary::gs_aRemapFormat[] =       // 0x10030538
{
    (TTEXTURERESOURCEFORMAT)1, (TTEXTURERESOURCEFORMAT)2, (TTEXTURERESOURCEFORMAT)3,
    (TTEXTURERESOURCEFORMAT)0, (TTEXTURERESOURCEFORMAT)0, (TTEXTURERESOURCEFORMAT)0,
    (TTEXTURERESOURCEFORMAT)4, (TTEXTURERESOURCEFORMAT)5, (TTEXTURERESOURCEFORMAT)0,
    (TTEXTURERESOURCEFORMAT)0, (TTEXTURERESOURCEFORMAT)8
};

bool TMaterialLibrary::Create(const char* fileName)                    // 0xcf10
{
    TFile* file = TFile::Create(fileName, TFile::FileMode_Read);
    if (!file || !ReadHeader(file) || !LoadTextures(file) || !LoadMaterials(file))
    {
        TFile::Destroy(file);
        Destroy();
        return false;
    }
    TFile::Destroy(file);
    return true;
}

bool TMaterialLibrary::LoadMaterial(int index, TFile* file)             // 0xd340
{
    TMLDISKMATERIALHEADER header;
    if (file->Read(&header, sizeof(header)) != sizeof(header))
        return false;
    switch (header.m_usFlags & 0xf000)
    {
    case 0x0000: return LoadSkinMaterial(index, file, header);
    case 0x1000: return LoadTerrainMaterial(index, file, header);
    case 0x2000: return LoadTerrainDecalMaterial(index, file, header);
    case 0x3000: return LoadSystemMaterial(index, file, header);
    case 0x4000: return LoadSpriteMaterial(index, file, header);
    }
    return false;
}

} // namespace Toshi
