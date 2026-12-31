// Z:\Toshi\Source\TGUI - TGUIStyleBlock. The original file name is not in the binary's strings.
// The constructor, Load and Save are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIStyleBlock.h"
#include "TSystem.h"
#include "PProperties.h"
#include "PPropertyWriter.h"
#include "TGUIStyle.h"
#include "TGUIInterface.h"
#include "PPropertyReader.h"
#include "TGUIDeserialisable.h"

namespace Toshi {

TGUIStyleBlock::~TGUIStyleBlock()
{
}

TClass TGUIStyleBlock::m_sClass("TGUIStyleBlock", &PPropertyBlock::m_sClass, TGUIStyleBlock::CreateObject,
                                TGUIStyleBlock::CreateObjectInPlace, TGUIStyleBlock::InitialiseStatic,
                                TGUIStyleBlock::DeinitialiseStatic, 0x10000);

TClass& TGUIStyleBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIStyleBlock::DeinitialiseStatic()
{
}

void __stdcall TGUIStyleBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUIStyleBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIStyleBlock::CreateObject()
{
    return 0;
}

TGUIStyleBlock::TGUIStyleBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("style"), PRIORITY_2), m_pInterface(gui)
{
}

bool TGUIStyleBlock::Save(PPropertyWriter* writer)
{
    const TNodeList<TGUIStyle>& list = m_pInterface->GetStyleInstanceList();
    TNodeList<TGUIStyle>::Iterator it = list.Begin();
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

bool TGUIStyleBlock::Load(PPropertyReader* reader)
{
    PProperties* properties = reader->LoadPropertyBlock();
    if (properties != 0) {
        static TPCString s_oStyleName = TSystem::GetCStringPool()->Get("TGUIStyle");
        TGUIDeserialisable* style = TGUIDeserialisable::Create(m_pInterface, properties);
        if (style == 0) {
            delete properties;
            return false;
        }
        if (!style->GetClass().IsA(TGUIStyle::m_sClass)) {
            reader->Error(TCString(TWString("Top-level style is not a TGUIStyle!")));
            delete properties;
            return false;
        }
        if (style->Deserialise(properties) == true) {
            m_pInterface->AddStyleInstance(static_cast<TGUIStyle*>(style));
        } else {
            delete style;
        }
        delete properties;
    }
    return true;
}

} // namespace Toshi
