// APopupHudElement: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "APopupHudClasses.h"
#include "AGUISystem.h"
#include "TGUIInterface.h"
#include "TGUITextureSection.h"
#include "ALocale.h"

bool APopupHudElement::SetDefaultPopupLabel(int textId)
{
    Toshi::TGUIWidget* widget = f5ae7f0();
    Toshi::TGUIWidget* label = widget->FindNamedChild("PopupLabel");
    AGUISystem::GetGUISystem();
    label->SetParameter(0, ALocale::FormatTags(textId));
    widget->Layout(-1, -1);
    widget->Pack();
    return true;
}

bool APopupHudElement::SetDefaultPopupFace(const Toshi::TPCString& section)
{
    Toshi::TGUIWidget* face = f5ae7f0()->FindNamedChild("PopupFace");
    Toshi::TGUITextureSection* texture = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(section);
    PPropertyValue value;
    value.SetTObject(texture);
    face->SetParameter(0, value);
    return true;
}
