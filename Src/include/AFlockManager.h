// AFlockManager (SimJP.exe): keeps the flocks of dinosaurs.
#ifndef AFLOCKMANAGER_H
#define AFLOCKMANAGER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFlock;

class AFlockManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFlockManager)

public:
    bool JoinFlock(AFlock* flock, unsigned int uid);
    bool GetRenderDebugData();
    void SetRenderDebugData(bool render);
    bool Create();

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
    /* 0x14 */ bool m_bRenderDebugData;
};

#endif
