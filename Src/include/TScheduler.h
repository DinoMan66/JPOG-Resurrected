// Toshi::TScheduler (TKernelInterface.dll) as the game sees it: creates and runs the tasks.
#ifndef TSCHEDULER_H
#define TSCHEDULER_H
#include "TNodeTree.h"
#include "TObject.h"
#include "TTask.h"

namespace Toshi {

class TScheduler : public TObject
{
public:
    TOSHI_API TTask* CreateTask(const TClass& taskClass, TTask* parent);
    TOSHI_API TNodeTree<TTask>* GetTree();
    TOSHI_API void DestroyTask(TTask& task);
    TOSHI_API void DestroyDyingTasks(TTask* task);
    TOSHI_API void Debug_PrintTaskTree() const;

    float GetCurrentTime()                                  // name: guess (AGUISystem::SetHUDVisible stamps the change with it)
    {
        return m_fCurrentTime;
    }

    int GetFrameCount()                                     // name: guess (AToshiAnimationSystem::UpdateAttachments)
    {
        return m_iFrameCount;
    }
    float GetCurrentTimeDelta()                             // name: guess (the frame time of AInteriorAnimatingPath::GetUserPosition)
    {
        return m_fCurrentTimeDelta;
    }

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ float m_fCurrentTimeDelta;
    /* 0x28 */ float m_fCurrentTime;
    /* 0x2C */ int m_unk2C;
    /* 0x30 */ int m_iFrameCount;                 // name: caller (AToshiAnimationSystem::UpdateAttachments)
};

} // namespace Toshi
#endif
