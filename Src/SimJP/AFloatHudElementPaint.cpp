// AFloatHudElement: the constructor, the destructor and what draws the floats. Apart from the class's other functions, which
// these call out of line (TU-split rule, MATCHING_NOTES).
#include "TNewDelete.h"
#include "AFloatHudElement.h"
#include "AGUISystem.h"
#include "TGUIDisplayContext.h"
#include "TGUIInterface.h"
#include "TGUIRectangle.h"
#include "TGUIScreen.h"
#include "TPString.h"
#include "TSystem.h"

AFloatHudElement::AFloatHudElement()
    : m_pFont(0), m_oSortedFloats(10), m_iNumFloats(0), m_oSortedTimedFloats(10), m_iNumSortedTimedFloats(0)
{
    m_oPaintListener.Connect(AGUISystem::GetGUISystem()->GetScreen()->GetPaintEmitter(), this, OnGUIPaint, 0);
    m_oSortedFloats.SetCount(MAX_FLOATS);
    m_oSortedTimedFloats.SetCount(MAX_FLOATS);
    for (int i = 0; i < MAX_FLOATS; i++)
    {
        m_oFreeTimedFloats.InsertHead(new ATimedFloat());
    }
    SetVisible(true);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_pFont = AGUISystem::GetGUISystem()->GetGUIInterface()->FindFont(pool->Get("Jungle14"));
}

AFloatHudElement::~AFloatHudElement()
{
    m_oPaintListener.Disconnect();
}

// False when all the timed floats are in use
bool AFloatHudElement::AddTimedFloat(const Toshi::TLString& text, const Toshi::TGUIColour& colour, const Toshi::TVector3& position, float time, float speed)
{
    if (m_oFreeTimedFloats.IsEmpty())
    {
        return false;
    }
    ATimedFloat* item = m_oFreeTimedFloats.RemoveHead();
    item->m_oColour = colour;
    item->m_oText = text;
    item->m_oPosition = position;
    item->m_fTime = time;
    item->m_fSpeed = speed;
    m_oTimedFloats.InsertTail(item);
    return true;
}

// Draws the texts from the back to the front. The two arrays are sorted already
bool AFloatHudElement::GUIPaintHandler(Toshi::TGUIScreen* screen)
{
    SortTimedFloats();
    if (m_bVisible && m_bEnabled)
    {
        int floatIndex = m_iNumFloats - 1;
        int timedIndex = m_iNumSortedTimedFloats - 1;
        while (floatIndex >= 0 || timedIndex >= 0)
        {
            AFloat* item;
            if (floatIndex < 0)
            {
                item = m_oSortedTimedFloats[timedIndex];
                timedIndex--;
            }
            else if (timedIndex < 0)
            {
                item = m_oSortedFloats[floatIndex];
                floatIndex--;
            }
            else
            {
                item = m_oSortedFloats[floatIndex];
                AFloat* timedItem = m_oSortedTimedFloats[timedIndex];
                if (item->m_fDistanceSq <= timedItem->m_fDistanceSq)
                {
                    item = timedItem;
                    timedIndex--;
                }
                else
                {
                    floatIndex--;
                }
            }
            Toshi::TGUIRectangle rect(item->m_sX, item->m_sY, 0, 0);
            screen->GetDisplayContext()->DrawLabel(&rect, m_pFont, item->m_oColour, item->m_oText);
        }
    }
    m_oSortedFloats.SetCount(0);
    m_iNumFloats = 0;
    return true;
}
