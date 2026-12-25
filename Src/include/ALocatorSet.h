// ALocatorSet (SimJP.exe): a group of attach points, free or taken.
#ifndef ALOCATORSET_H
#define ALOCATORSET_H
#include "TCString.h"
#include "TObject.h"
#include "TNodeList.h"

#include "ALocator.h"

using Toshi::TClass;
using Toshi::TObject;

class ALocatorSet : public Toshi::TNodeList<ALocatorSet>::TNode
{
public:
    ALocatorSet();
    virtual ~ALocatorSet();
    bool LockLocator(ALocator& locator);
    void ReleaseLocator(ALocator& locator);
    bool AddLocator(ALocator& locator);
    Toshi::TNodeList<ALocator>& GetFreeLocatorList();
    void ClearFlags(unsigned int flags);
    void SetFlags(unsigned int flags);
    bool AreAnyLocatorsLocked();
    ALocator* GetFreeLocator();
    int GetNumFreeLocators();
    int GetNumLocators();

private:
    /* 0x10 */ unsigned int m_uiFlags;
    /* 0x14 */ Toshi::TNodeList<ALocator> m_oLockedLocators;
    /* 0x24 */ Toshi::TNodeList<ALocator> m_oFreeLocators;

public:
    bool GetFlags(unsigned int flags);

public:
    ALocator* GetLocator(const Toshi::TCString& name);
    ALocator* GetLocator(int id);
};

#endif
