// AUnitOrder: an order given to a unit.
#include "AUnitOrder.h"

AUnitOrder::Type AUnitOrder::GetType() const
{
    return m_eType;
}

Toshi::TLString AUnitOrder::GetLabel() const
{
    return m_oLabel;
}

Toshi::TPCString AUnitOrder::GetName() const
{
    return m_oName;
}
