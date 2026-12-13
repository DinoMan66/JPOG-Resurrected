// AParser: a text parser.
#include "AParser.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AParser)

bool AParser::IsNum(char character)
{
    if (character >= '0' && character <= '9')
    {
        return true;
    }
    return false;
}

bool AParser::IsAlpha(char character)
{
    if (character >= 'A' && character <= 'z')
    {
        return true;
    }
    return false;
}

void AParser::CloseFile()
{
    if (m_pFile)
    {
        Toshi::TFile::Destroy(m_pFile);
        m_pFile = 0;
    }
}
