// AFrontEndController (SimJP.exe): the task that runs the front end.
#ifndef AFRONTENDCONTROLLER_H
#define AFRONTENDCONTROLLER_H
#include "TCString.h"
#include "TObject.h"
#include "TTask.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndController : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AFrontEndController)

public:
    AFrontEndController();
    virtual ~AFrontEndController();

public:
    virtual bool OnCreate();
    virtual void OnDestroy();
};

#endif
