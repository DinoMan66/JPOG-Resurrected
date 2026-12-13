// ALocatorSet (SimJP.exe): a group of attach points, free or taken.
#ifndef ALOCATORSET_H
#define ALOCATORSET_H
#include "TObject.h"
#include "TNodeList.h"

class ALocator;

using Toshi::TClass;
using Toshi::TObject;

class ALocatorSet : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ALocatorSet)

public:
    ~ALocatorSet();
    Toshi::TNodeList<ALocator>& GetFreeLocatorList();
    void ClearFlags(unsigned int flags);
    void SetFlags(unsigned int flags);
    bool AreAnyLocatorsLocked();
    ALocator* GetFreeLocator();
    int GetNumFreeLocators();
    int GetNumLocators();

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ unsigned int m_uiFlags;
    /* 0x14 */ Toshi::TNodeList<ALocator> m_oLockedLocators;
    /* 0x24 */ Toshi::TNodeList<ALocator> m_oFreeLocators;

public:
    bool GetFlags(unsigned int flags);
};

#endif
