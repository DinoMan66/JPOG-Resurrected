// TTask - kernel-internal declaration: a unit of work owned by a TScheduler.
// vtable: [0] GetClass  [1] Delete  [2] destructor  [3] Create  [4] CreateFailed  [5] OnCreate  [6] OnUpdate
//         [7] OnUpdateKernelPaused  [8] OnDestroy  [9] OnChildDying  [10] OnChildDied  [11] OnActivate  [12] OnDeactivate
#ifndef TKERNELTASK_H
#define TKERNELTASK_H
#include "TKernelObject.h"
#include "TNodeTree.h"
#include "TRef.h"
#include "TRefCounted.h"

namespace Toshi {

class TKernelInterface;
class TScheduler;

class __declspec(dllexport) TTask : public TObject, public TRefCounted, public TNodeTree<TTask>::TNode
{
public:
    TTask();
    virtual ~TTask();
    virtual TClass& GetClass() const;
    virtual bool Create();
    virtual bool CreateFailed();

    void Activate(bool activate);
    void DestroyTask();
    unsigned int GetFlags() const;
    bool IsDying() const;
    bool IsActive() const;
    bool IsCreated() const;
    TScheduler* GetScheduler();
    TKernelInterface* GetKernel();

    static TClass m_sClass;

protected:
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);
    virtual bool OnUpdateKernelPaused();
    virtual void OnDestroy();
    virtual bool OnChildDying(const TTask* child);
    virtual void OnChildDied(const TClass& childClass, const TTask* child);
    virtual void OnActivate();
    virtual void OnDeactivate();

private:
    friend class TScheduler;

    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    // +0x04 the reference count, +0x08 the links of the scheduler's task tree
    unsigned int m_uFlags;                  // +0x1C (1 created, 2 active, 4 dying)
    TRef<TScheduler> m_pScheduler;          // +0x20 (counted reference: the scheduler's count is at +0x04)
};

} // namespace Toshi
#endif
