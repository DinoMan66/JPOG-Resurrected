// AAwardItem: construction.
// the TLString destructor is a call in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AAwardItem.h"
#include "AAwardRequirement.h"
#include "AAwardTrophyEffect.h"

AAwardItem::AAwardItem()
    : m_iTimesReceived(0)
{
}

AAwardItem::~AAwardItem()
{
}
