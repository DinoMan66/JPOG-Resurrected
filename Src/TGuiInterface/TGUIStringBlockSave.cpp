// TGUIStringBlock::Save: writes the strings of the locale.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "PPropertyWriter.h"
#include "TGUIStringBlock.h"
#include "TLString.h"
#include "TSystem.h"

namespace Toshi {

// Without the strings of the GUI itself (their names begin with "TGUI") and those that nothing uses
bool TGUIStringBlock::Save(PPropertyWriter* writer)
{
    if (!writer->PutBlockHeader(GetName())) {
        return false;
    }
    PProperties properties;
    const TMap<TPCString, TLocalisedString*, TPCString::Comparator>& strings = TSystem::GetLocale()->GetNamedStrings();
    for (TMap<TPCString, TLocalisedString*, TPCString::Comparator>::Iterator it = strings.Begin(); it.IsValid(); ++it) {
        TLocalisedString* string = it->m_oValue;
        const TPCString& name = string->m_oIdentifier;
        if (name.GetCString().Compare("TGUI", 4) != 0 && string->m_iRefCount > 1) {
            properties.PutProperty(name, PPropertyValue(string->m_oString));
        }
    }
    if (!writer->PutPropertyBlock(&properties)) {
        return false;
    }
    return true;
}

} // namespace Toshi
