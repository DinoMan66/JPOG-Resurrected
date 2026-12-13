// ATriggerManager (SimJP.exe): the manager of the triggers.
#ifndef ATRIGGERMANAGER_H
#define ATRIGGERMANAGER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATrigger;

class ATriggerManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ATriggerManager)

public:
    int GetTriggerCount();
    class ATrigger* GetTriggerFromIndex(const int& index);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ int m_iTriggerCount;
};

extern ATriggerManager* g_850040;

#endif
