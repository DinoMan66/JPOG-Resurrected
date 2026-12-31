// Z:\Toshi\Source\TGUI - TGUITextureBlock. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUITextureBlock.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "PProperties.h"
#include "PPropertyReader.h"

namespace Toshi {

TGUITextureBlock::~TGUITextureBlock()
{
}

TClass TGUITextureBlock::m_sClass("TGUITextureBlock", &PPropertyBlock::m_sClass, TGUITextureBlock::CreateObject,
                                  TGUITextureBlock::CreateObjectInPlace, TGUITextureBlock::InitialiseStatic,
                                  TGUITextureBlock::DeinitialiseStatic, 0x10000);

TClass& TGUITextureBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUITextureBlock::DeinitialiseStatic()
{
}

void __stdcall TGUITextureBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUITextureBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUITextureBlock::CreateObject()
{
    return 0;
}

// Textures are not written to a definition file. What the two calls return is not used.
bool TGUITextureBlock::Save(PPropertyWriter* writer)
{
    m_pInterface->GetTextureFactory();
    TSystem::GetCStringPool();
    return true;
}

bool TGUITextureBlock::Load(PPropertyReader* reader)
{
    PProperties* properties = reader->LoadPropertyBlock();
    if (properties != 0) {
        delete properties;
    }
    return true;
}

// The names used in a definition file.  names: string (the constructor sets them)
static TPCString s_oTextureName;                // "texture"
static TPCString s_oAllowTransparentName;       // "allow_transparent"

TGUITextureBlock::TGUITextureBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("textures"), PRIORITY_1), m_pInterface(gui)
{
    if (s_oTextureName.IsEmpty()) {
        s_oTextureName = TSystem::GetCStringPool()->Get("texture");
        s_oAllowTransparentName = TSystem::GetCStringPool()->Get("allow_transparent");
    }
}

} // namespace Toshi
