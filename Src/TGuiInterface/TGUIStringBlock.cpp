// Z:\Toshi\Source\TGUI - TGUIStringBlock. The original file name is not in the binary's strings.
// The constructor, Load and Save are still to do.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIStringBlock.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "PPropertyWriter.h"
#include "TLString.h"
#include "TSystem.h"

namespace Toshi {

TGUIStringBlock::~TGUIStringBlock()
{
}

TClass TGUIStringBlock::m_sClass("TGUIStringBlock", &PPropertyBlock::m_sClass, TGUIStringBlock::CreateObject,
                                 TGUIStringBlock::CreateObjectInPlace, TGUIStringBlock::InitialiseStatic,
                                 TGUIStringBlock::DeinitialiseStatic, 0x10000);

TClass& TGUIStringBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIStringBlock::DeinitialiseStatic()
{
}

void __stdcall TGUIStringBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUIStringBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIStringBlock::CreateObject()
{
    return 0;
}

TGUIStringBlock::TGUIStringBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("strings"), PRIORITY_1), m_pInterface(gui)
{
}

// Every property is a string of the locale
bool TGUIStringBlock::Load(PPropertyReader* reader)
{
    PProperties* properties = reader->LoadPropertyBlock();
    if (properties != 0) {
        TLocale* locale = TSystem::GetLocale();
        TWStringPool* pool = TSystem::GetWStringPool();
        for (TQList<PProperties::PProperty>::Iterator it = properties->Begin(); it != properties->End(); ++it) {
            TPCString name = it->GetName().GetName();
            TPCString text = it->GetValue()->GetTPCString();
            TPWString string = pool->Get(TWString(text->GetString(0)));
            locale->Insert(name, string);
        }
        delete properties;
    }
    return true;
}

} // namespace Toshi
