// ADrive: one of a dinosaur's drives.
#include "ADrive.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADrive)

void ADrive::SetLastDriveValue(float value)
{
    m_fLastDriveValue = value;
}

float ADrive::GetA()
{
    return m_fA;
}

float ADrive::GetN()
{
    return m_fN;
}

unsigned int ADrive::GetDriveTypeA()
{
    return m_uiDriveType;
}

float ADrive::GetLastDriveValue()
{
    return m_fLastDriveValue;
}

unsigned int ADrive::GetDriveType()
{
    return m_uiDriveType;
}

ADrive::ADrive()
    : m_fLastDriveValue(0.0f)
{
    m_oDriveValue.m_uiIDX = 0;
    m_oDriveValue.m_fValue = 0;
}

ADrive::~ADrive()
{
}

bool ADrive::Create(unsigned int index, const AActiveUnit& unit)
{
    m_oDriveValue.m_uiIDX = index;
    Update(unit);
    return true;
}
