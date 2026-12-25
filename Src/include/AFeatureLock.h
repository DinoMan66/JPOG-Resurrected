// AFeatureLock (SimJP.exe): forbids the path and building features and the research, fossil and mail dialogs for a while and then
// puts the earlier settings back. The class is not named anywhere: name guess.
#ifndef AFEATURELOCK_H
#define AFEATURELOCK_H

class AFeatureLock
{
public:
    AFeatureLock();
    ~AFeatureLock();
    void f53a960();                 // puts the earlier settings back
    void f53aae0();                 // keeps the current settings and forbids the features

private:
    /* 0x00 */ bool m_bLocked;
    /* 0x01 */ bool m_bPathAllowed;
    /* 0x02 */ bool m_bBuildAllowed;
    /* 0x03 */ bool m_bResearchAllowed;
    /* 0x04 */ bool m_bFossilHuntAllowed;
    /* 0x05 */ bool m_bFossilMarketAllowed;
    /* 0x06 */ bool m_bDNAInventoryAllowed;
    /* 0x07 */ bool m_bMailAllowed;
};

#endif
