// ALocator (SimJP.exe): a named attachment point of a model.
#ifndef ALOCATOR_H
#define ALOCATOR_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

struct ALocatorData
{
    /* 0x00 */ unsigned char m_unk00[0x91];
    /* 0x91 */ char m_szName[1];
};

class ALocator : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ALocator)

public:
    void SetFlags(unsigned int flags);
    unsigned int GetFlags();
    bool IsLocked() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ int m_iID;
    /* 0x14 */ unsigned int m_uiFlags;
    /* 0x18 */ const ALocatorData* m_pData;

public:
    void SetLocked(bool locked);

public:
    int GetID() const;

public:

public:
    const char* GetName() const;
};

#endif
