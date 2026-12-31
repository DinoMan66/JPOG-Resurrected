// Z:\Toshi\Source\TGUI - TGUIFontBlock. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIFontBlock.h"
#include "TSystem.h"
#include "PProperties.h"
#include "PPropertyWriter.h"
#include "TGUIFont.h"
#include "TGUIInterface.h"
#include "PPropertyReader.h"
#include "TGUIDeserialisable.h"

namespace Toshi {

TGUIFontBlock::~TGUIFontBlock()
{
}

TClass TGUIFontBlock::m_sClass("TGUIFontBlock", &PPropertyBlock::m_sClass, TGUIFontBlock::CreateObject,
                               TGUIFontBlock::CreateObjectInPlace, TGUIFontBlock::InitialiseStatic,
                               TGUIFontBlock::DeinitialiseStatic, 0x10000);

TClass& TGUIFontBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIFontBlock::DeinitialiseStatic()
{
}

void __stdcall TGUIFontBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUIFontBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIFontBlock::CreateObject()
{
    return 0;
}

TGUIFontBlock::TGUIFontBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("font"), PRIORITY_1), m_pInterface(gui)
{
}

bool TGUIFontBlock::Save(PPropertyWriter* writer)
{
    const TNodeList<TGUIFont>& list = m_pInterface->GetFontList();
    TNodeList<TGUIFont>::Iterator it = list.Begin();
    while (it != list.End()) {
        if (!writer->PutBlockHeader(GetName())) {
            return false;
        }
        PProperties properties;
        it->Serialise(&properties);
        if (!writer->PutPropertyBlock(&properties)) {
            return false;
        }
        ++it;
    }
    return true;
}

bool TGUIFontBlock::Load(PPropertyReader* reader)
{
    PProperties* properties = reader->LoadPropertyBlock();
    if (properties != 0) {
        static TPCString s_oFontName = TSystem::GetCStringPool()->Get("TGUIFont");
        TGUIDeserialisable* object = TGUIDeserialisable::Create(m_pInterface, properties);
        if (object == 0) {
            delete properties;
            return false;
        }
        if (!object->GetClass().IsA(TGUIFont::m_sClass)) {
            reader->Error(TCString(TWString("Font is not a TGUIFont!")));
            delete properties;
            return false;
        }
        TGUIFont* font = static_cast<TGUIFont*>(object);
        if (font->Deserialise(properties) == true) {
            if (m_pInterface->FindFont(font->GetName()) != 0) {
                reader->Warning(TCString().Format("TGUIFontBlock::Load(): ignoring duplicate font '%s'", font->GetName()->GetString(0)));
                delete font;
            } else {
                m_pInterface->AddFont(font);
            }
        } else {
            delete font;
        }
        delete properties;
    }
    return true;
}

} // namespace Toshi
