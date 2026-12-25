// AParser (SimJP.exe): a text parser.
#ifndef APARSER_H
#define APARSER_H
#include "TCString.h"
#include "TFile.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AParser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParser)

public:
    AParser();

protected:
    // The read functions skip white space and comments first and leave what they read in m_szToken.
    // GetToken reads a given word; with peek it only looks whether the word is next.
    bool GetToken(const Toshi::TCString& token, bool peek);
    bool PeekToken(const Toshi::TCString& token);
    bool GetTokenVarName();
    bool GetTokenString();
    bool GetTokenNumber(bool& isFloat, int& number, float& floatNumber);
    bool SkipWhiteSpace();
    bool SkipComments();
    bool FillBuffer();
    bool IsNum(char character);
    bool IsAlpha(char character);

public:
    bool OpenFile(const Toshi::TCString& fileName);
    void CloseFile();

protected:
    enum
    {
        BUFFER_SIZE = 0x2000,
        TOKEN_SIZE = 0x100      // FillBuffer keeps at least this much text ahead of the position
    };

    /* 0x04 */ Toshi::TFile* m_pFile;
    /* 0x08 */ char m_szBuffer[BUFFER_SIZE];
    /* 0x2008 */ char m_szToken[TOKEN_SIZE];
    /* 0x2108 */ int m_iBufferLength;
    /* 0x210C */ int m_iPosition;
    /* 0x2110 */ int m_iLine;

public:
    virtual ~AParser();
};

#endif
