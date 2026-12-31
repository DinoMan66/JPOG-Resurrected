// TGUIElement: the names used when reading and writing elements, and Serialise.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#define TGUICOLOUR_COMPARE_INLINED
#include "TNewDelete.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIElement.h"
#include "TGUIFont.h"
#include "TGUITextureSection.h"
#include "TSystem.h"

namespace Toshi {

// InitialiseStatic sets each from the string of the same name (name: from that string)
static TPCString s_oTypeName;           // "type"
static TPCString s_oTextureName;        // "texture"
static TPCString s_oLabelName;          // "label"
static TPCString s_oSolidName;          // "solid"
static TPCString s_oNameName;           // "name"
static TPCString s_oFontName;           // "font"
static TPCString s_oColourName;         // "colour"
static TPCString s_oAlignXName;         // "alignx"
static TPCString s_oAlignYName;         // "aligny"
static TPCString s_oFillXName;          // "fillx"
static TPCString s_oFillYName;          // "filly"
static TPCString s_aoAlignXValues[3];   // indexed by TGUIAlignment
static TPCString s_aoAlignYValues[3];   // indexed by TGUIAlignment
static TPCString s_aoFillValues[3];     // indexed by TGUIElement::Fill

void __stdcall TGUIElement::InitialiseStatic()
{
    ms_saElementTypeName = new TPCString[ms_iElementTypeCount];
    for (int i = 0; i < ms_iElementTypeCount; i++) {
        ms_saElementTypeName[i] = TSystem::GetCStringPool()->Get(ms_csaElementTypeNameStr[i]);
    }

    TCStringPool* pool = TSystem::GetCStringPool();
    s_oTypeName = pool->Get("type");
    s_oTextureName = pool->Get("texture");
    s_oLabelName = pool->Get("label");
    s_oSolidName = pool->Get("solid");
    s_oNameName = pool->Get("name");
    s_oFontName = pool->Get("font");
    s_oColourName = pool->Get("colour");
    s_oAlignXName = pool->Get("alignx");
    s_oAlignYName = pool->Get("aligny");
    s_oFillXName = pool->Get("fillx");
    s_oFillYName = pool->Get("filly");
    s_aoAlignXValues[0] = pool->Get("center");
    s_aoAlignXValues[1] = pool->Get("left");
    s_aoAlignXValues[2] = pool->Get("right");
    s_aoAlignYValues[0] = pool->Get("center");
    s_aoAlignYValues[1] = pool->Get("top");
    s_aoAlignYValues[2] = pool->Get("bottom");
    s_aoFillValues[0] = pool->Get("none");
    s_aoFillValues[1] = pool->Get("repeat");
    s_aoFillValues[2] = pool->Get("stretch");
}

// Only what differs from the defaults is written. The texture section or font and the label go into properties of
// their own, unless a parameter of the style supplies them.
bool TGUIElement::Serialise(PProperties* properties)
{
    TSystem::GetCStringPool();
    if (m_oColour != TGUIColour()) {
        properties->PutProperty(s_oColourName, PPropertyValue(m_oColour.GetARGB()));
    }
    if (m_eAlignX != 0) {
        properties->PutProperty(s_oAlignXName, PPropertyValue(s_aoAlignXValues[m_eAlignX]));
    }
    if (m_eAlignY != 0) {
        properties->PutProperty(s_oAlignYName, PPropertyValue(s_aoAlignYValues[m_eAlignY]));
    }
    if (m_eFillX != 1) {
        properties->PutProperty(s_oFillXName, PPropertyValue(s_aoFillValues[m_eFillX]));
    }
    if (m_eFillY != 1) {
        properties->PutProperty(s_oFillYName, PPropertyValue(s_aoFillValues[m_eFillY]));
    }
    PProperties* element = new PProperties;
    properties->PutProperty(ms_saElementTypeName[m_eType], PPropertyValue(element));
    if (m_eType == ELEMENT_TEXTURE) {
        if (m_iParameter == 0 && m_pTextureSection != 0) {
            element->PutProperty(s_oNameName, PPropertyValue(m_pTextureSection->GetName()));
        }
    } else if (m_eType == ELEMENT_TEXT) {
        if (m_pFont != 0) {
            element->PutProperty(s_oFontName, PPropertyValue(m_pFont->GetName()));
        }
        if (m_iParameter == 0) {
            element->PutProperty(s_oLabelName, PPropertyValue(Label()));
        }
    }
    return true;
}

bool TGUIElement::Deserialise(TGUIInterface* gui, const PProperties* properties)
{
    int i;
    const PPropertyValue* value = properties->GetProperty(s_oColourName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_UINT32)) {
            gui->Error(TCString("TGUIElement: Property 'colour' has incorrect type"));
        } else {
            m_oColour.SetARGB(value->GetUINT32());
        }
    }
    value = properties->GetProperty(s_oAlignXName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            gui->Error(TCString("TGUIElement: Property 'alignx' has incorrect type"));
        } else {
            for (i = 0; i < 3; i++) {
                if (value->GetTPCString() == s_aoAlignXValues[i]) {
                    m_eAlignX = static_cast<TGUIAlignment>(i);
                    break;
                }
            }
            if (i == 3) {
                gui->Error(TCString("TGUIElement: Property 'alignx' has illegal value"));
            }
        }
    }
    value = properties->GetProperty(s_oAlignYName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            gui->Error(TCString("TGUIElement: Property 'aligny' has incorrect type"));
        } else {
            for (i = 0; i < 3; i++) {
                if (value->GetTPCString() == s_aoAlignYValues[i]) {
                    m_eAlignY = static_cast<TGUIAlignment>(i);
                    break;
                }
            }
            if (i == 3) {
                gui->Error(TCString("TGUIElement: Property 'aligny' has illegal value"));
            }
        }
    }
    value = properties->GetProperty(s_oFillXName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            gui->Error(TCString("TGUIElement: Property 'fillx' has incorrect type"));
        } else {
            for (i = 0; i < 3; i++) {
                if (value->GetTPCString() == s_aoFillValues[i]) {
                    m_eFillX = static_cast<Fill>(i);
                    break;
                }
            }
            if (i == 3) {
                gui->Error(TCString("TGUIElement: Property 'fillx' has illegal value"));
            }
        }
    }
    value = properties->GetProperty(s_oFillYName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            gui->Error(TCString("TGUIElement: Property 'filly' has incorrect type"));
        } else {
            for (i = 0; i < 3; i++) {
                if (value->GetTPCString() == s_aoFillValues[i]) {
                    m_eFillY = static_cast<Fill>(i);
                    break;
                }
            }
            if (i == 3) {
                gui->Error(TCString("TGUIElement: Property 'filly' has illegal value"));
            }
        }
    }

    // the kind of element is the name of the first of these properties that is there
    value = properties->GetOptionalProperty(s_oTextureName, PPropertyValue::TYPE_PROPS);
    if (value != 0) {
        ChangeType(ELEMENT_TEXTURE);
        if (value->GetProperties()->IsEmpty()) {
            return true;
        }
        return DeserialiseTexture(gui, value->GetProperties());
    }
    value = properties->GetOptionalProperty(s_oLabelName, PPropertyValue::TYPE_PROPS);
    if (value != 0) {
        ChangeType(ELEMENT_TEXT);
        if (value->GetProperties()->IsEmpty()) {
            return true;
        }
        return DeserialiseLabel(gui, value->GetProperties());
    }
    value = properties->GetOptionalProperty(s_oSolidName, PPropertyValue::TYPE_PROPS);
    if (value != 0) {
        ChangeType(ELEMENT_SOLID);
        if (value->GetProperties()->IsEmpty()) {
            return true;
        }
        return DeserialiseSolid(gui, value->GetProperties());
    }
    gui->Error(TCString("TGUIElement: Invalid element type!"));
    return false;
}

} // namespace Toshi
