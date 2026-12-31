// TGUIElement: what a style file says about a texture or a label.
#define TGUIINTERFACE_EXPORTS
#include "TGUIElement.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "TGUIFont.h"
#include "PProperties.h"
#include "PPropertyValue.h"

namespace Toshi {

extern TPCString g_100480a8;        // the property names of the elements: "label",
extern TPCString g_100480b0;        // "name"
extern TPCString g_100480b4;        // and "font"

bool TGUIElement::DeserialiseTexture(TGUIInterface* gui, const PProperties* properties)
{
    const PPropertyValue* name = properties->GetProperty(g_100480b0);
    if (!name)
    {
        gui->Error(TCString("TGUIElement(Texture): Property 'name' not specified"));
        return false;
    }
    if (!name->IsType(PPropertyValue::TYPE_TPCSTRING))
    {
        gui->Error(TCString("TGUIElement(Texture): Property 'name' has incorrect type"));
        return false;
    }
    TGUITextureSection* section = gui->FindTextureSection(name->GetTPCString());
    if (!section)
    {
        gui->Error(TCString("TGUIElement(Texture): Couldn't find texture section '") + name->GetTPCString() + "'");
        return false;
    }
    m_pTextureSection = section;
    return true;
}

// A label without a usable font or text only leaves a message
bool TGUIElement::DeserialiseLabel(TGUIInterface* gui, const PProperties* properties)
{
    const PPropertyValue* fontName = properties->GetProperty(g_100480b4);
    if (!fontName)
    {
        gui->Error(TCString("TGUIElement(Label): Property 'font' not specified"));
    }
    else if (!fontName->IsType(PPropertyValue::TYPE_TPCSTRING))
    {
        gui->Error(TCString("TGUIElement(Label): Property 'font' has incorrect type"));
    }
    else
    {
        TGUIFont* font = gui->FindFont(fontName->GetTPCString());
        if (!font)
        {
            gui->Error(TCString().Format("TGUIElement(Label): Couldn't find font '%s'", fontName->GetTPCString()->GetString(0)));
        }
        m_pFont = font;
    }
    const PPropertyValue* label = properties->GetProperty(g_100480a8);
    if (label)
    {
        if (!label->IsType(PPropertyValue::TYPE_TLSTRING))
        {
            gui->Error(TCString("TGUIElement(Label): Property 'label' has incorrect type"));
        }
        Label() = label->GetTLString();
    }
    return true;
}

} // namespace Toshi
