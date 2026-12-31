// ATreeDistribution: how trees are spread over an area.
#include "ATreeDistribution.h"
#include "TNewDelete.h"
#include <string.h>

extern char g_850180[32];                 // the text of the value that is being read

unsigned short ATreeDistribution::GetNumberOfType2Points()
{
    return m_usNumType2Points;
}

unsigned short ATreeDistribution::GetNumberOfType1Points()
{
    return m_usNumType1Points;
}

ATreeDistribution::AType2Trees* ATreeDistribution::GetNextType2PointFromUISquare()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
        return 0;
    return &m_pType2Points[m_usSquarePoint++];
}

ATreeDistribution::AType1Trees* ATreeDistribution::GetNextType1PointFromUISquare()
{
    if (m_usSquarePoint >= m_usNumSquarePoints)
        return 0;
    return &m_pType1Points[m_usSquarePoint++];
}

// Reads the decimal number at the start of text.
short ATreeDistribution::ToInt(char* text)
{
    short value = *text - '0';
    while (text[1] >= '0' && text[1] <= '9')
    {
        value = value * 10 + text[1] - '0';
        text++;
    }
    return value;
}

// Reads what stands behind the next '=' and goes on to the next line
void ATreeDistribution::GetVariable(IniFileVariable& variable)
{
    m_pText = strchr(m_pText, '=') + 1;
    memset(g_850180, 0, sizeof(g_850180));
    for (unsigned int length = 0; *m_pText != 0 && *m_pText != '\n' && length < sizeof(g_850180); length++)
    {
        g_850180[length] = *m_pText++;
    }
    m_pText++;
    char* point = strchr(g_850180, '.');
    if (point)
    {
        if (point != strrchr(g_850180, '.'))
        {
            char* second = strchr(g_850180, ' ') + 1;
            variable.m_eType = IniFileVariable::TYPE_VECTOR;
            variable.m_fX = ToFloat(g_850180);
            variable.m_fY = ToFloat(second);
        }
        else
        {
            variable.m_eType = IniFileVariable::TYPE_FLOAT;
            variable.m_fFloat = ToFloat(g_850180);
        }
    }
    else
    {
        variable.m_eType = IniFileVariable::TYPE_INT;
        variable.m_sInt = ToInt(g_850180);
    }
}
