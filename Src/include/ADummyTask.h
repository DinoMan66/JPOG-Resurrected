// ADummyTask (SimJP.exe): a task that only holds other tasks.
#ifndef ADUMMYTASK_H
#define ADUMMYTASK_H
#include "TCString.h"
#include "TObject.h"
#include "TTask.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

// A task with only a name. AApplication's render, input and update root tasks are ADummyTasks.
class __declspec(dllexport) ADummyTask : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ADummyTask)

public:
    ADummyTask();

    void SetName(char* name);

public:
    virtual bool OnUpdate(float deltaTime);

private:
    /* 0x24 */ Toshi::TCString m_strName;
};

#endif
