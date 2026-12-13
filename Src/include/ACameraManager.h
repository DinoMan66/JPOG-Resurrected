// ACameraManager (SimJP.exe): the manager of the game cameras.
#ifndef ACAMERAMANAGER_H
#define ACAMERAMANAGER_H
#include "ATargetController.h"
#include "TObject.h"

class ACamera;

using Toshi::TClass;
using Toshi::TObject;

class ACameraManager : public ATargetController
{
    TOSHI_DECLARE_CLASS(ACameraManager)

public:
    static ACameraManager* __stdcall GetCameraManager();
    ACamera* GetActiveCamera() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ ACamera* m_pActiveCamera;

public:
    ACameraManager();
    virtual ~ACameraManager();
};

#endif
