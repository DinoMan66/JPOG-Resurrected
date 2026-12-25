// AMainTask (SimJP.exe): the task at the root of the game's task tree.
#ifndef AMAINTASK_H
#define AMAINTASK_H
#include "TObject.h"
#include "TTask.h"

using Toshi::TClass;
using Toshi::TObject;

class AMainTask : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AMainTask)

public:
    AMainTask();
    virtual ~AMainTask();

    virtual void OnChildDied(const Toshi::TClass& type, const Toshi::TTask* child);
    virtual bool OnChildDying(const Toshi::TTask* child);
    virtual void OnDestroy();
    virtual bool OnCreate();

private:
    /* 0x24 */ unsigned char m_unk24[0x4];
    /* 0x28 */ float m_fTime;

public:
    virtual bool OnUpdate(float deltaTime);
};

#endif
