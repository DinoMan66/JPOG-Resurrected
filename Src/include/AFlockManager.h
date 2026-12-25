// AFlockManager (SimJP.exe): keeps the flocks of dinosaurs.
#ifndef AFLOCKMANAGER_H
#define AFLOCKMANAGER_H
#include "TObject.h"
#include "TNodeList.h"

using Toshi::TClass;
using Toshi::TObject;

class AFlock;
class ASaveData;

class AFlockManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFlockManager)

public:
    AFlockManager();
    ~AFlockManager();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    AFlock* CreateFlock();
    bool JoinFlock(AFlock* flock, unsigned int uid);
    bool GetRenderDebugData();
    void SetRenderDebugData(bool render);
    bool Create();
    void Update(float deltaTime);
    void RenderDebugData();

private:
    /* 0x04 */ Toshi::TNodeList<AFlock> m_oFlocks;
    /* 0x14 */ bool m_bRenderDebugData;

public:
    bool LeaveFlock(AFlock* flock, unsigned int uid);

public:
    bool DestroyFlock(AFlock* flock);

public:
    bool MergeFlocks(AFlock* flock, AFlock* other);
};

#endif
