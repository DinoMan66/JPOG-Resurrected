// AFloatHudElement: adding a float.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFloatHudElement.h"

void AFloatHudElement::AddFloat(const Toshi::TLString& text, const Toshi::TGUIColour& colour, const Toshi::TVector3& position)
{
    AFloat* item = AddFloat(colour, position);
    if (item)
    {
        item->m_oText = text;
    }
}

void AFloatHudElement::AddFloat(Toshi::TGUITextureSection* icon, Toshi::TGUITextureSection* secondIcon, const Toshi::TGUIColour& colour, const Toshi::TVector3& position)
{
    AFloat* item = AddFloat(colour, position);
    if (item)
    {
        item->m_pIcon = icon;
        item->m_pSecondIcon = secondIcon;
    }
}
