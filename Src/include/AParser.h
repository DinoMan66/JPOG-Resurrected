// AParser (SimJP.exe): a text parser.
#ifndef APARSER_H
#define APARSER_H
#include "TFile.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AParser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParser)

protected:
    bool IsNum(char character);
    bool IsAlpha(char character);

public:
    void CloseFile();

private:
    /* 0x04 */ Toshi::TFile* m_pFile;

public:
    virtual ~AParser();
};

#endif
