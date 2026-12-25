// AToolbarHudElement: constructor and destructor, apart from the class factories in AToolbarHudElement.cpp, which call the
// constructor out of line.
#include "AToolbarHudElement.h"
#include "AUnit.h"
#include "TNewDelete.h"

AToolbarHudElement::AToolbarHudElement() : m_pUnitMenu(0)
{
}

AToolbarHudElement::~AToolbarHudElement()
{
    m_oSelectedUnit = 0;
}
