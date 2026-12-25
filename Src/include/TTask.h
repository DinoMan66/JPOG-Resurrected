// Toshi::TTask (TKernelInterface.dll) as the game sees it: a unit of work owned by a TScheduler. Every member
// is imported (the kernel's own declaration is Src\TKernelInterface\TKernelTask.h).
// vtable: [0] GetClass  [1] Delete  [2] destructor  [3] Create  [4] CreateFailed  [5] OnCreate  [6] OnUpdate
//         [7] OnUpdateKernelPaused  [8] OnDestroy  [9] OnChildDying  [10] OnChildDied  [11] OnActivate  [12] OnDeactivate
#ifndef TTASK_H
#define TTASK_H
#include "TManagedPtr.h"
#include "TNodeTree.h"
#include "TObject.h"

namespace Toshi {

class TKernelInterface;
class TScheduler;

class TOSHI_API TTask : public TObject, public TRefCountBase, public TNodeTree<TTask>::TNode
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
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

    // the flags (1 created, 2 active, 4 dying) and a counted scheduler reference; the scheduler's tree links are the base class
    unsigned char m_data[8];                // +0x1C
};

} // namespace Toshi
#endif
