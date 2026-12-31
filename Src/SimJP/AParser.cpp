// AParser: a text parser.
#include "AParser.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AParser)

AParser::AParser()
    : m_pFile(0),
      m_iBufferLength(0),
      m_iPosition(0),
      m_iLine(0)
{
}

bool AParser::OpenFile(const Toshi::TCString& fileName)
{
    m_iBufferLength = 0;
    m_iPosition = 0;
    m_iLine = 0;
    m_szToken[0] = 0;
    Toshi::TCString fullName;       // the original makes one but does not use it
    m_pFile = Toshi::TFile::Create(fileName, Toshi::TFile::FileMode_Read);
    if (m_pFile)
    {
        return true;
    }
    return false;
}

bool AParser::GetToken(const Toshi::TCString& token, bool peek)
{
    do
    {
        SkipWhiteSpace();
    } while (SkipComments());
    int remaining = m_iBufferLength - m_iPosition;
    if (remaining < token.Length())
    {
        if (!FillBuffer())
        {
            return false;
        }
    }
    for (int i = 0; i < token.Length(); i++)
    {
        if (m_szBuffer[m_iPosition + i] != token.GetString(0)[i])
        {
            if (!peek)
            {
                m_szToken[0] = 0;
            }
            return false;
        }
    }
    if (!peek)
    {
        int length;
        for (length = 0; length < token.Length(); length++)
        {
            m_szToken[length] = m_szBuffer[m_iPosition + length];
        }
        m_szToken[length] = 0;
        m_iPosition += length;
    }
    return true;
}

// Letters, digits and underscores
bool AParser::GetTokenVarName()
{
    bool done = false;
    do
    {
        SkipWhiteSpace();
    } while (SkipComments());
    if (!FillBuffer())
    {
        return false;
    }
    int length = 0;
    while (!done)
    {
        char character = m_szBuffer[m_iPosition + length];
        if (IsAlpha(character) || IsNum(character) || character == '_')
        {
            m_szToken[length] = m_szBuffer[m_iPosition + length];
            length++;
        }
        else
        {
            done = true;
        }
    }
    m_szToken[length] = 0;
    m_iPosition += length;
    return true;
}

// A text between double quotes; the quotes are not part of the token
bool AParser::GetTokenString()
{
    do
    {
        SkipWhiteSpace();
    } while (SkipComments());
    if (!FillBuffer())
    {
        return false;
    }
    int length = 0;
    if (m_szBuffer[m_iPosition] == '"')
    {
        while (m_szBuffer[m_iPosition + length + 1] != '"')
        {
            m_szToken[length] = m_szBuffer[m_iPosition + length + 1];
            length++;
        }
        m_szToken[length] = 0;
        m_iPosition += length + 2;
        return true;
    }
    return false;
}

bool AParser::GetTokenNumber(bool& isFloat, int& number, float& floatNumber)
{
    bool negative = false;
    bool done = false;
    bool empty = true;
    int divisor = 1;
    isFloat = false;
    number = 0;
    floatNumber = 0.0f;
    do
    {
        SkipWhiteSpace();
    } while (SkipComments());
    if (!FillBuffer())
    {
        return false;
    }
    int length = 0;
    if (m_szBuffer[m_iPosition] == '-')
    {
        negative = true;
        m_szToken[0] = m_szBuffer[m_iPosition];
        length = 1;
    }
    while (!done)
    {
        char character = m_szBuffer[m_iPosition + length];
        if (character == '.')
        {
            if (isFloat)
            {
                return false;
            }
            isFloat = true;
            floatNumber = static_cast<float>(number);
            divisor = 10;
            length++;
        }
        else if (IsNum(character))
        {
            if (isFloat)
            {
                floatNumber += static_cast<float>(character - '0') / static_cast<float>(divisor);
                divisor *= 10;
            }
            else
            {
                number = number * 10 + (character - '0');
            }
            length++;
            empty = false;
        }
        else
        {
            done = true;
        }
    }
    if (empty)
    {
        return false;
    }
    if (negative)
    {
        if (isFloat)
        {
            floatNumber = -floatNumber;
        }
        else
        {
            number = -number;
        }
    }
    m_iPosition += length;
    return true;
}

bool AParser::SkipWhiteSpace()
{
    while (m_iPosition < m_iBufferLength || FillBuffer())
    {
        char character = m_szBuffer[m_iPosition];
        if (character != ' ' && character != '\n' && character != '\t' && character != '\r')
        {
            return true;
        }
        if (character == '\n')
        {
            m_iLine++;
        }
        m_iPosition++;
    }
    return false;
}

// Skips one comment: from a semicolon to the end of the line, or between /* and */
bool AParser::SkipComments()
{
    if (m_iPosition >= m_iBufferLength)
    {
        if (!FillBuffer())
        {
            return false;
        }
    }
    if (m_szBuffer[m_iPosition] == ';')
    {
        while (m_szBuffer[m_iPosition] != '\n' && m_szBuffer[m_iPosition] != '\r')
        {
            m_iPosition++;
            if (m_iPosition >= m_iBufferLength)
            {
                if (!FillBuffer())
                {
                    return false;
                }
            }
        }
        m_iLine++;
        return true;
    }
    if (m_szBuffer[m_iPosition] == '/')
    {
        if (!FillBuffer())
        {
            return false;
        }
        if (m_iPosition + 1 < m_iBufferLength && m_szBuffer[m_iPosition + 1] == '*')
        {
            m_iPosition += 2;
            if (m_iPosition >= m_iBufferLength)
            {
                if (!FillBuffer())
                {
                    return false;
                }
            }
            bool star = false;
            while (true)
            {
                if (star)
                {
                    if (m_szBuffer[m_iPosition] == '/')
                    {
                        m_iPosition++;
                        return true;
                    }
                    star = false;
                }
                if (m_szBuffer[m_iPosition] == '*')
                {
                    star = true;
                }
                if (m_szBuffer[m_iPosition] == '\n')
                {
                    m_iLine++;
                }
                m_iPosition++;
                if (m_iPosition >= m_iBufferLength)
                {
                    if (!FillBuffer())
                    {
                        return false;
                    }
                }
            }
        }
    }
    return false;
}

// Reads the next block when little of the current one is left; the unread part is read again
bool AParser::FillBuffer()
{
    int remaining = m_iBufferLength - m_iPosition;
    if (remaining < TOKEN_SIZE)
    {
        m_pFile->Seek(-remaining, static_cast<Toshi::TFile::TSEEK>(1));     // 1: from the current position
        m_iBufferLength = m_pFile->Read(m_szBuffer, BUFFER_SIZE);
        m_iPosition = 0;
        if (m_iBufferLength <= 0)
        {
            return false;
        }
    }
    return true;
}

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

bool AParser::PeekToken(const Toshi::TCString& token)
{
    return GetToken(token, true);
}

void AParser::CloseFile()
{
    if (m_pFile)
    {
        Toshi::TFile::Destroy(m_pFile);
        m_pFile = 0;
    }
}
