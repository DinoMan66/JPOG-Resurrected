// AMainTask (SimJP.exe): the task at the root of the game's task tree.
#ifndef AMAINTASK_H
#define AMAINTASK_H
#include "TObject.h"

namespace Toshi
{
class TTask;
}

using Toshi::TClass;
using Toshi::TObject;

class AMainTask : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMainTask)

public:
    virtual void OnChildDied(const Toshi::TClass& type, const Toshi::TTask* child);
    virtual bool OnChildDying(const Toshi::TTask* child);
    virtual void OnDestroy();

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ float m_fTime;

public:
    virtual bool OnUpdate(float deltaTime);
};

#endif
